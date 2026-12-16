#ifndef MESH_FACTORY_HPP
#define MESH_FACTORY_HPP

#include <cmath>
#include <vector>

#include "Mesh.hpp"

inline Mesh makeQuad(const float scale = 1.0f, const Vec4 &color = Vec4(1.0f, 1.0f, 1.0f, 1.0f)) {
    Mesh quad({}, {});
    quad.vertices = {
        VertexIn(Vec3(-scale, 0.0f, -scale), Vec3(0.0f, 1.0f, 0.0f), Vec2(0.0f, 0.0f), color),
        VertexIn(Vec3(-scale, 0.0f, scale), Vec3(0.0f, 1.0f, 0.0f), Vec2(0.0f, 1.0f), color),
        VertexIn(Vec3(scale, 0.0f, scale), Vec3(0.0f, 1.0f, 0.0f), Vec2(1.0f, 1.0f), color),
        VertexIn(Vec3(scale, 0.0f, -scale), Vec3(0.0f, 1.0f, 0.0f), Vec2(1.0f, 0.0f), color)
    };
    quad.triangles = {
        Triangle<std::size_t>(0, 1, 2),
        Triangle<std::size_t>(0, 2, 3)
    };
    quad.radius = scale * std::sqrt(2.0f);
    return quad;
}

inline Mesh makeCube(const float scale = 1.0f, const Vec4 &color = Vec4(1.0f, 1.0f, 1.0f, 1.0f)) {
    Mesh cube({}, {});
    cube.vertices.reserve(24);
    cube.triangles.reserve(12);

    const float s = scale * 0.5f;

    const Vec2 uv0(0.0f, 0.0f);
    const Vec2 uv1(0.0f, 1.0f);
    const Vec2 uv2(1.0f, 1.0f);
    const Vec2 uv3(1.0f, 0.0f);

    Vec3 nFront(0.0f, 0.0f, 1.0f);
    cube.vertices.emplace_back(Vec3(-s, -s,  s), nFront, uv0, color);
    cube.vertices.emplace_back(Vec3(-s,  s,  s), nFront, uv1, color);
    cube.vertices.emplace_back(Vec3( s,  s,  s), nFront, uv2, color);
    cube.vertices.emplace_back(Vec3( s, -s,  s), nFront, uv3, color);

    Vec3 nBack(0.0f, 0.0f, -1.0f);
    cube.vertices.emplace_back(Vec3( s, -s, -s), nBack, uv0, color);
    cube.vertices.emplace_back(Vec3( s,  s, -s), nBack, uv1, color);
    cube.vertices.emplace_back(Vec3(-s,  s, -s), nBack, uv2, color);
    cube.vertices.emplace_back(Vec3(-s, -s, -s), nBack, uv3, color);
    Vec3 nTop(0.0f, 1.0f, 0.0f);
    cube.vertices.emplace_back(Vec3(-s,  s,  s), nTop, uv0, color);
    cube.vertices.emplace_back(Vec3(-s,  s, -s), nTop, uv1, color);
    cube.vertices.emplace_back(Vec3( s,  s, -s), nTop, uv2, color);
    cube.vertices.emplace_back(Vec3( s,  s,  s), nTop, uv3, color);

    Vec3 nBottom(0.0f, -1.0f, 0.0f);
    cube.vertices.emplace_back(Vec3(-s, -s, -s), nBottom, uv0, color);
    cube.vertices.emplace_back(Vec3(-s, -s,  s), nBottom, uv1, color);
    cube.vertices.emplace_back(Vec3( s, -s,  s), nBottom, uv2, color);
    cube.vertices.emplace_back(Vec3( s, -s, -s), nBottom, uv3, color);

    Vec3 nRight(1.0f, 0.0f, 0.0f);
    cube.vertices.emplace_back(Vec3( s, -s,  s), nRight, uv0, color);
    cube.vertices.emplace_back(Vec3( s,  s,  s), nRight, uv1, color);
    cube.vertices.emplace_back(Vec3( s,  s, -s), nRight, uv2, color);
    cube.vertices.emplace_back(Vec3( s, -s, -s), nRight, uv3, color);

    Vec3 nLeft(-1.0f, 0.0f, 0.0f);
    cube.vertices.emplace_back(Vec3(-s, -s, -s), nLeft, uv0, color);
    cube.vertices.emplace_back(Vec3(-s,  s, -s), nLeft, uv1, color);
    cube.vertices.emplace_back(Vec3(-s,  s,  s), nLeft, uv2, color);
    cube.vertices.emplace_back(Vec3(-s, -s,  s), nLeft, uv3, color);

    for (std::size_t face = 0; face < 6; ++face) {
        std::size_t base = face * 4;
        cube.triangles.emplace_back(base + 2, base + 1, base);
        cube.triangles.emplace_back(base + 3, base + 2, base);
    }

    cube.radius = scale * std::sqrt(3.0f) * 0.5f;

    return cube;
}

#endif
