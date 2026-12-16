#ifndef MESH_HPP
#define MESH_HPP

#include <vector>

#include "Vertex.hpp"
#include "../geometry/Triangle.hpp"

struct Mesh {
    std::vector<VertexIn> vertices;
    std::vector<Triangle<std::size_t> > triangles;
    float radius = 0.0f;

    void recalculateBounds() {
        for (auto vertex : vertices) {
            radius = std::max(radius, vertex.position.length());
        }
    }

    Mesh(
        const std::vector<VertexIn> &v,
        const std::vector<Triangle<std::size_t>> &t
    ) : vertices(v), triangles(t) {
        recalculateBounds();
    }

};

#endif