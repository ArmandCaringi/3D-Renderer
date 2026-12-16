#ifndef RASTERIZER_HPP
#define RASTERIZER_HPP

#include <algorithm>
#include <cmath>
#include <cstddef>

#include "../geometry/Triangle.hpp"
#include "Vertex.hpp"

#include "../math/Vec2.hpp"

#include "Depth.hpp"
#include "FragmentShader.hpp"
#include "FrameBuffer.hpp"
#include "Cull.hpp"
#include "BoundingBox.hpp"

inline float doubleSignedArea(const Vec2 &a, const Vec2 &b, const Vec2 &c) {
    return (b.x - a.x)*(c.y - a.y) - (b.y - a.y)*(c.x - a.x);
}

inline float signedArea(const Vec2 &a, const Vec2 &b, const Vec2 &c) {
    return 0.5 * doubleSignedArea(a, b, c);
}

inline float doubleSignedArea(const Triangle<RasterVertex> &triangle) {
    return doubleSignedArea(
        Vec2(triangle.a.viewPosition.x, triangle.a.viewPosition.y),
        Vec2(triangle.b.viewPosition.x, triangle.b.viewPosition.y),
        Vec2(triangle.c.viewPosition.x, triangle.c.viewPosition.y)
    );
}

inline float signedArea(const Triangle<RasterVertex> &triangle) {
    return 0.5 * doubleSignedArea(triangle);
}


template <typename T>
inline T barycentricInterp( // For perspective-correct interpolation
    const T &a,
    const T &b,
    const T &c,
    const float alpha,
    const float beta,
    const float gamma,
    const float clipWA,
    const float clipWB,
    const float clipWC,
    const float reconstructedW,
    const InterpolationType interpolationType
) {
    switch (interpolationType) {
        case InterpolationType::Perspective:
            return reconstructedW * (alpha*a/clipWA + beta*b/clipWB + gamma*c/clipWC);

        case InterpolationType::NoPerspective:
            return alpha*a + beta*b + gamma*c;

        case InterpolationType::Flat:
            return a;

        default:
            return a;
    }
}

inline bool keepTopLeftEdge(const Vec2 &edgeStart, const Vec2 &edgeEnd) {
    if (edgeStart.y == edgeEnd.y && edgeStart.x <= edgeEnd.x) {
        return false;
    }

    if (edgeStart.y < edgeEnd.y) {
        return false;
    }

    return true;
}

inline bool passesEdgeTest(
    const float edgeValue,
    const float signedDoubleArea,
    const Vec2 &edgeStart,
    const Vec2 &edgeEnd
) {
    if (edgeValue * signedDoubleArea < 0.0) {
        return false;
    }

    if (edgeValue == 0.0 && !keepTopLeftEdge(edgeStart, edgeEnd)) {
        return false;
    }

    return true;
}

inline void rasterizeTriangle(
    const Triangle<RasterVertex> &triangle,
    const FragmentShader &fragmentShader,
    const ShaderUniforms &fragmentUniforms,
    const std::size_t primitiveId,
    FrameBuffer &frameBuffer,
    const CullMode cullMode,
    const DepthState &depthState,
    const BoundingBox<int> &drawBounds
) {
    const float signedDoubleArea = doubleSignedArea(triangle);

    if (signedDoubleArea == 0.0) { // Cull 0 area tris
        return;
    }

    if (signedDoubleArea < 0.0 && cullMode == CullMode::Back) {
        return;
    }

    if (signedDoubleArea > 0.0 && cullMode == CullMode::Front) {
        return;
    }

    const float inverseSignedDoubleArea = 1.0 / signedDoubleArea;

    const BoundingBox<float> viewBounds = getBoundingBox(triangle);
    const BoundingBox<int> pixelBounds = viewBoundsToPixel(viewBounds, frameBuffer.width(), frameBuffer.height());
    const BoundingBox<int> bounds = getOverlap(pixelBounds, drawBounds);

    const Vec2 aPosition(triangle.a.viewPosition.x, triangle.a.viewPosition.y);
    const Vec2 bPosition(triangle.b.viewPosition.x, triangle.b.viewPosition.y);
    const Vec2 cPosition(triangle.c.viewPosition.x, triangle.c.viewPosition.y);

    const float width = frameBuffer.width();
    const float height = frameBuffer.height();

    const float ax = aPosition.x * width;
    const float ay = aPosition.y * height;
    const float bx = bPosition.x * width;
    const float by = bPosition.y * height;
    const float cx = cPosition.x * width;
    const float cy = cPosition.y * height;

    const float xStepAlpha = by - cy;
    const float xStepBeta = cy - ay;
    const float xStepGamma = ay - by;

    const float yStepAlpha = cx - bx;
    const float yStepBeta = ax - cx;
    const float yStepGamma = bx - ax;

    const float startPx = bounds.minX + 0.5;
    const float startPy = bounds.minY + 0.5;

    float rowAlpha = (cx - bx) * (startPy - by) - (cy - by) * (startPx - bx);
    float rowBeta = (startPx - ax) * (cy - ay) - (startPy - ay) * (cx - ax);
    float rowGamma = (bx - ax) * (startPy - ay) - (by - ay) * (startPx - ax);

    const Vec2 bcEdgeStart = signedDoubleArea > 0.0 ? bPosition : cPosition;
    const Vec2 bcEdgeEnd = signedDoubleArea > 0.0 ? cPosition : bPosition;
    const Vec2 caEdgeStart = signedDoubleArea > 0.0 ? cPosition : aPosition;
    const Vec2 caEdgeEnd = signedDoubleArea > 0.0 ? aPosition : cPosition;
    const Vec2 abEdgeStart = signedDoubleArea > 0.0 ? aPosition : bPosition;
    const Vec2 abEdgeEnd = signedDoubleArea > 0.0 ? bPosition : aPosition;

    for (int screenY = bounds.minY; screenY <= bounds.maxY; screenY++) {
        float alphaEdgeValue = rowAlpha;
        float betaEdgeValue = rowBeta;
        float gammaEdgeValue = rowGamma;

        for (int screenX = bounds.minX; screenX <= bounds.maxX; screenX++) {
            const bool insideTriangle =
                passesEdgeTest(alphaEdgeValue, signedDoubleArea, bcEdgeStart, bcEdgeEnd)
                && passesEdgeTest(betaEdgeValue, signedDoubleArea, caEdgeStart, caEdgeEnd)
                && passesEdgeTest(gammaEdgeValue, signedDoubleArea, abEdgeStart, abEdgeEnd);

            if (insideTriangle) {
                const float alpha = alphaEdgeValue * inverseSignedDoubleArea;
                const float beta = betaEdgeValue * inverseSignedDoubleArea;
                const float gamma = gammaEdgeValue * inverseSignedDoubleArea;

                const float z =
                    alpha * triangle.a.viewPosition.z
                    + beta * triangle.b.viewPosition.z
                    + gamma * triangle.c.viewPosition.z;

                if (fragmentShader.modifiesDepth || compare(z, frameBuffer.getDepth(screenX, screenY), depthState.comparison)) {
                    const float overW =
                        alpha / triangle.a.clipW
                        + beta / triangle.b.clipW
                        + gamma / triangle.c.clipW;

                    const float w = 1.0 / overW;

                    const FragmentData fragData = {
                        fragmentShader.usesWorldPosition ? barycentricInterp(
                            triangle.a.worldPosition,
                            triangle.b.worldPosition,
                            triangle.c.worldPosition,
                            alpha,
                            beta,
                            gamma,
                            triangle.a.clipW,
                            triangle.b.clipW,
                            triangle.c.clipW,
                            w,
                            fragmentShader.interpolationTypes.worldPosition
                        ) : Vec3(),
                        fragmentShader.usesNormal ? barycentricInterp(
                            triangle.a.normal,
                            triangle.b.normal,
                            triangle.c.normal,
                            alpha,
                            beta,
                            gamma,
                            triangle.a.clipW,
                            triangle.b.clipW,
                            triangle.c.clipW,
                            w,
                            fragmentShader.interpolationTypes.normal
                        ) : Vec3(),
                        fragmentShader.usesTexCoord ? barycentricInterp(
                            triangle.a.texCoord,
                            triangle.b.texCoord,
                            triangle.c.texCoord,
                            alpha,
                            beta,
                            gamma,
                            triangle.a.clipW,
                            triangle.b.clipW,
                            triangle.c.clipW,
                            w,
                            fragmentShader.interpolationTypes.texCoord
                        ) : Vec2(),
                        fragmentShader.usesColor ? barycentricInterp(
                            triangle.a.color,
                            triangle.b.color,
                            triangle.c.color,
                            alpha,
                            beta,
                            gamma,
                            triangle.a.clipW,
                            triangle.b.clipW,
                            triangle.c.clipW,
                            w,
                            fragmentShader.interpolationTypes.color
                        ) : Vec4(),
                        fragmentShader.usesDerivatives ? Vec4(
                            (
                                barycentricInterp(
                                    triangle.a.texCoord,
                                    triangle.b.texCoord,
                                    triangle.c.texCoord,
                                    alpha + xStepAlpha * inverseSignedDoubleArea,
                                    beta + xStepBeta * inverseSignedDoubleArea,
                                    gamma + xStepGamma * inverseSignedDoubleArea,
                                    triangle.a.clipW,
                                    triangle.b.clipW,
                                    triangle.c.clipW,
                                    1.0f / (
                                        (alpha + xStepAlpha * inverseSignedDoubleArea) / triangle.a.clipW
                                        + (beta + xStepBeta * inverseSignedDoubleArea) / triangle.b.clipW
                                        + (gamma + xStepGamma * inverseSignedDoubleArea) / triangle.c.clipW
                                    ),
                                    fragmentShader.interpolationTypes.texCoord
                                ) - barycentricInterp(
                                    triangle.a.texCoord,
                                    triangle.b.texCoord,
                                    triangle.c.texCoord,
                                    alpha,
                                    beta,
                                    gamma,
                                    triangle.a.clipW,
                                    triangle.b.clipW,
                                    triangle.c.clipW,
                                    w,
                                    fragmentShader.interpolationTypes.texCoord
                                )
                            ).x,
                            (
                                barycentricInterp(
                                    triangle.a.texCoord,
                                    triangle.b.texCoord,
                                    triangle.c.texCoord,
                                    alpha + xStepAlpha * inverseSignedDoubleArea,
                                    beta + xStepBeta * inverseSignedDoubleArea,
                                    gamma + xStepGamma * inverseSignedDoubleArea,
                                    triangle.a.clipW,
                                    triangle.b.clipW,
                                    triangle.c.clipW,
                                    1.0f / (
                                        (alpha + xStepAlpha * inverseSignedDoubleArea) / triangle.a.clipW
                                        + (beta + xStepBeta * inverseSignedDoubleArea) / triangle.b.clipW
                                        + (gamma + xStepGamma * inverseSignedDoubleArea) / triangle.c.clipW
                                    ),
                                    fragmentShader.interpolationTypes.texCoord
                                ) - barycentricInterp(
                                    triangle.a.texCoord,
                                    triangle.b.texCoord,
                                    triangle.c.texCoord,
                                    alpha,
                                    beta,
                                    gamma,
                                    triangle.a.clipW,
                                    triangle.b.clipW,
                                    triangle.c.clipW,
                                    w,
                                    fragmentShader.interpolationTypes.texCoord
                                )
                            ).y,
                            (
                                barycentricInterp(
                                    triangle.a.texCoord,
                                    triangle.b.texCoord,
                                    triangle.c.texCoord,
                                    alpha + yStepAlpha * inverseSignedDoubleArea,
                                    beta + yStepBeta * inverseSignedDoubleArea,
                                    gamma + yStepGamma * inverseSignedDoubleArea,
                                    triangle.a.clipW,
                                    triangle.b.clipW,
                                    triangle.c.clipW,
                                    1.0f / (
                                        (alpha + yStepAlpha * inverseSignedDoubleArea) / triangle.a.clipW
                                        + (beta + yStepBeta * inverseSignedDoubleArea) / triangle.b.clipW
                                        + (gamma + yStepGamma * inverseSignedDoubleArea) / triangle.c.clipW
                                    ),
                                    fragmentShader.interpolationTypes.texCoord
                                ) - barycentricInterp(
                                    triangle.a.texCoord,
                                    triangle.b.texCoord,
                                    triangle.c.texCoord,
                                    alpha,
                                    beta,
                                    gamma,
                                    triangle.a.clipW,
                                    triangle.b.clipW,
                                    triangle.c.clipW,
                                    w,
                                    fragmentShader.interpolationTypes.texCoord
                                )
                            ).x,
                            (
                                barycentricInterp(
                                    triangle.a.texCoord,
                                    triangle.b.texCoord,
                                    triangle.c.texCoord,
                                    alpha + yStepAlpha * inverseSignedDoubleArea,
                                    beta + yStepBeta * inverseSignedDoubleArea,
                                    gamma + yStepGamma * inverseSignedDoubleArea,
                                    triangle.a.clipW,
                                    triangle.b.clipW,
                                    triangle.c.clipW,
                                    1.0f / (
                                        (alpha + yStepAlpha * inverseSignedDoubleArea) / triangle.a.clipW
                                        + (beta + yStepBeta * inverseSignedDoubleArea) / triangle.b.clipW
                                        + (gamma + yStepGamma * inverseSignedDoubleArea) / triangle.c.clipW
                                    ),
                                    fragmentShader.interpolationTypes.texCoord
                                ) - barycentricInterp(
                                    triangle.a.texCoord,
                                    triangle.b.texCoord,
                                    triangle.c.texCoord,
                                    alpha,
                                    beta,
                                    gamma,
                                    triangle.a.clipW,
                                    triangle.b.clipW,
                                    triangle.c.clipW,
                                    w,
                                    fragmentShader.interpolationTypes.texCoord
                                )
                            ).y
                        ) : Vec4()
                    };

                    const auto [color, depth] = fragmentShader.dispatch(
                        FragmentInput(
                            Vec4(
                                screenX + 0.5,
                                frameBuffer.height() - screenY - 0.5,
                                z,
                                overW
                            ),
                            signedDoubleArea > 0.0,
                            primitiveId,
                            fragData,
                            fragmentUniforms
                        )
                    );

                    if (!fragmentShader.modifiesDepth || compare(depth, frameBuffer.getDepth(screenX, screenY), depthState.comparison)) {
                        if (color.a == 0) {}
                        else if (color.a < 255) {
                            frameBuffer.ppll_.insert(screenX, screenY, depth, color, depthState.comparison);
                        }
                        else {
                            frameBuffer.setColor(screenX, screenY, color);

                            if (depthState.writeEnabled) {
                                frameBuffer.setDepth(screenX, screenY, depth);
                            }
                        }
                    }
                }
            }

            alphaEdgeValue += xStepAlpha;
            betaEdgeValue += xStepBeta;
            gammaEdgeValue += xStepGamma;
        }

        rowAlpha += yStepAlpha;
        rowBeta += yStepBeta;
        rowGamma += yStepGamma;
    }
}

inline void rasterizeLine(
    int x0,
    int y0,
    const int x1,
    const int y1,
    Rgba8 color,
    FrameBuffer &frameBuffer
) {
    int dx = abs(x1 - x0);
    int sx = x0 < x1 ? 1 : -1;
    int dy = -abs(y1 - y0);
    int sy = y0 < y1 ? 1 : -1;
    int error = dx + dy;
    
    while (true) {
        if (x0 >= 0 && x0 < frameBuffer.width() && y0 >= 0 && y0 < frameBuffer.height()) frameBuffer.setColor(x0, y0, color);
        int e2 = 2 * error;
        if (e2 >= dy) {
            if (x0 == x1) break;
            error = error + dy;
            x0 = x0 + sx;
        }
        if (e2 <= dx) {
            if (y0 == y1) break;
            error = error + dx;
            y0 = y0 + sy;
        }
    }
}

inline void rasterizeTriangleWireframe(
    const Triangle<RasterVertex> &triangle,
    Rgba8 color,
    FrameBuffer &frameBuffer
) {

    rasterizeLine(
        static_cast<int>(triangle.a.viewPosition.x * frameBuffer.width()),
        static_cast<int>(triangle.a.viewPosition.y * frameBuffer.height()),
        static_cast<int>(triangle.b.viewPosition.x * frameBuffer.width()),
        static_cast<int>(triangle.b.viewPosition.y * frameBuffer.height()),
        color,
        frameBuffer
    );

    rasterizeLine(
        static_cast<int>(triangle.b.viewPosition.x * frameBuffer.width()),
        static_cast<int>(triangle.b.viewPosition.y * frameBuffer.height()),
        static_cast<int>(triangle.c.viewPosition.x * frameBuffer.width()),
        static_cast<int>(triangle.c.viewPosition.y * frameBuffer.height()),
        color,
        frameBuffer
    );

    rasterizeLine(
        static_cast<int>(triangle.c.viewPosition.x * frameBuffer.width()),
        static_cast<int>(triangle.c.viewPosition.y * frameBuffer.height()),
        static_cast<int>(triangle.a.viewPosition.x * frameBuffer.width()),
        static_cast<int>(triangle.a.viewPosition.y * frameBuffer.height()),
        color,
        frameBuffer
    );

}

#endif
