#ifndef SCENE_HPP
#define SCENE_HPP

#include <algorithm>
#include <array>
#include <cmath>
#include <set>
#include <vector>
#include <chrono>
#include <optional>
#include <deque>
#include <memory>

#include "../geometry/Triangle.hpp"

#include "Camera.hpp"
#include "Clipping.hpp"
#include "FrameBuffer.hpp"
#include "Rasterizer.hpp"
#include "ThreadPool.hpp"
#include "RenderObject.hpp"
#include "Vertex.hpp"
#include "Viewport.hpp"

#include "../misc/Logging.hpp"

struct alignas(64) SceneBuildBuffer {
    std::vector<Triangle<RasterVertex> > rasterTriangles;
    std::vector<RenderObject*> renderObjects;
    std::vector<VertexOut> transformedVertices;
    std::vector<ClipCode> transformedClipCodes;

    void clearFrame() {
        rasterTriangles.clear();
        renderObjects.clear();
        transformedVertices.clear();
        transformedClipCodes.clear();
    }
};

struct Scene {
    static constexpr std::size_t workerCount = 12;

    FrameBuffer frameBuffer;
    std::set<RenderObject*> drawCalls;
    std::vector<Triangle<RasterVertex> > rasterTriangles;
    std::vector<RenderObject*> renderObjects;
    std::vector<std::vector<int> > bins;
    std::vector<int> ySlices;
    std::array<SceneBuildBuffer, workerCount> buildBuffers;
    ThreadPool workers;
    std::chrono::steady_clock::time_point frameStart = std::chrono::steady_clock::now();
    float frameDeltaTime = 0.0f;

    explicit Scene(int width, int height)
        : frameBuffer(width, height), workers(workerCount) {
        bins.resize(workerCount);
        ySlices.resize(workerCount);
    }

    void addObject(
        RenderObject &object
    ) {
        drawCalls.insert(&object);
    }

    void removeObject(
        RenderObject &object
    ) {
        drawCalls.erase(&object);
    }

    inline float deltaTime() const {
        return frameDeltaTime;
    }

    void render(
        Camera camera
    ) {
        const auto now = std::chrono::steady_clock::now();
        frameDeltaTime = std::chrono::duration<float>(now - frameStart).count();
        frameStart = now;

        rasterTriangles.clear();
        renderObjects.clear();

        workers.run(workerCount, [&](const std::size_t workerIndex) {
            SceneBuildBuffer &buffer = buildBuffers[workerIndex];
            buffer.clearFrame();

            const std::size_t begin =
                drawCalls.size() * workerIndex / workerCount;

            const std::size_t end =
                drawCalls.size() * (workerIndex + 1) / workerCount;

            auto beginIt = drawCalls.begin();
            std::advance(beginIt, begin);

            auto endIt = drawCalls.begin();
            std::advance(endIt, end);

            for (auto it = beginIt; it != endIt; ++it) {
                const RenderObject &object = **it;

                if (sphereOutsideViewFrustum(
                    (camera.view() * Vec4(object.transform.position, 1.0f)).xyz(),
                    object.mesh.radius * std::max({
                        std::abs(object.transform.scale.x),
                        std::abs(object.transform.scale.y),
                        std::abs(object.transform.scale.z)
                    }),
                    camera.near,
                    camera.far,
                    (camera.right - camera.left) * 0.5f,
                    (camera.top - camera.bottom) * 0.5f
                )) {
                    continue;
                }

                buffer.transformedVertices.clear();

                if (object.mesh.vertices.size() > 1000000) {
                    Logging::warn("LARGE MESH SIZE: ", object.mesh.vertices.size(), " object: ", &object);
                }
                buffer.transformedVertices.reserve(object.mesh.vertices.size());
                buffer.transformedClipCodes.clear();
                buffer.transformedClipCodes.reserve(object.mesh.vertices.size());

                for (const VertexIn &vertex : object.mesh.vertices) {
                    const VertexOut transformed =
                        object.material.vertexShader.dispatch(
                            vertex,
                            object.vertexUniforms
                        );

                    buffer.transformedVertices.push_back(transformed);
                    buffer.transformedClipCodes.push_back(
                        clipCode(transformed.clipPosition)
                    );
                }

                for (std::size_t j = 0; j < object.mesh.triangles.size(); j++) {
                    const Triangle<std::size_t> &indices =
                        object.mesh.triangles[j];

                    const Triangle<VertexOut> vertexTriangle(
                        buffer.transformedVertices[indices.a],
                        buffer.transformedVertices[indices.b],
                        buffer.transformedVertices[indices.c]
                    );

                    const ClipCode codeA =
                        buffer.transformedClipCodes[indices.a];

                    const ClipCode codeB =
                        buffer.transformedClipCodes[indices.b];

                    const ClipCode codeC =
                        buffer.transformedClipCodes[indices.c];

                    if ((codeA | codeB | codeC) == 0) {
                        buffer.rasterTriangles.push_back(
                            Triangle<RasterVertex>(
                                clipToViewport(vertexTriangle.a),
                                clipToViewport(vertexTriangle.b),
                                clipToViewport(vertexTriangle.c)
                            )
                        );

                        buffer.renderObjects.push_back(*it);
                    } else if ((codeA & codeB & codeC) != 0) {
                        continue;
                    } else {
                        const auto clipped = clipTriangleFrustum(
                            vertexTriangle,
                            object.material.provokingId,
                            object.material.fragmentShader.interpolationTypes
                        );

                        for (const Triangle<VertexOut> &clippedTriangle : clipped) {
                            buffer.rasterTriangles.push_back(
                                Triangle<RasterVertex>(
                                    clipToViewport(clippedTriangle.a),
                                    clipToViewport(clippedTriangle.b),
                                    clipToViewport(clippedTriangle.c)
                                )
                            );

                            buffer.renderObjects.push_back(*it);
                        }
                    }
                }
            }
        });

        for (const SceneBuildBuffer &buffer : buildBuffers) {
            rasterTriangles.insert(
                rasterTriangles.end(),
                buffer.rasterTriangles.begin(),
                buffer.rasterTriangles.end()
            );

            renderObjects.insert(
                renderObjects.end(),
                buffer.renderObjects.begin(),
                buffer.renderObjects.end()
            );
        }

        int w = frameBuffer.width() - 1;
        int h = frameBuffer.height();

        ySlices.clear();
        ySlices.resize(workerCount);

        for (std::size_t i = 0; i < workerCount; i++) {
            ySlices[i] =
                static_cast<int>(h * (i + 1) / workerCount);
        }

        for (std::size_t i = 0; i < workerCount; i++) {
            bins[i].clear();
        }

        for (int i = 0; i < rasterTriangles.size(); i++) {
            auto viewBox = getBoundingBox(rasterTriangles[i]);

            auto pixelBox =
                viewBoundsToPixel(
                    viewBox,
                    frameBuffer.width(),
                    frameBuffer.height()
                );

            for (std::size_t section = 0; section < workerCount; section++) {
                int sectionMinY =
                    section == 0 ? 0 : ySlices[section - 1];

                int sectionMaxY =
                    ySlices[section] - 1;

                if (
                    pixelBox.maxY < sectionMinY ||
                    pixelBox.minY > sectionMaxY
                ) {
                    continue;
                }

                bins[section].push_back(i);
            }
        }

        auto drawAllObjectsToSection = [&](
            const std::size_t section
        ) -> void {
            for (size_t i = 0; i < bins[section].size(); i++) {
                const auto triId = bins[section][i];
                RenderObject *object = renderObjects[triId];

                rasterizeTriangle(
                    rasterTriangles[triId],
                    object->material.fragmentShader,
                    object->fragmentUniforms,
                    triId,
                    frameBuffer,
                    object->material.cullMode,
                    object->material.depthState,
                    BoundingBox<int>(
                        0,
                        section == 0 ? 0 : ySlices[section - 1],
                        w,
                        ySlices[section] - 1
                    )
                );
            }
        };

        workers.run(workerCount, drawAllObjectsToSection);
    }
};

#endif