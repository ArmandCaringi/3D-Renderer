#ifndef BOUNDING_BOX_HPP
#define BOUNDING_BOX_HPP

#include <cmath>
#include <algorithm>

#include "../geometry/Triangle.hpp"
#include "Vertex.hpp"

template <typename T>
struct BoundingBox {
    T minX;
    T minY;
    T maxX;
    T maxY;

    BoundingBox(const T MinX, const T MinY, const T MaxX, const T MaxY)
        : minX(MinX), minY(MinY), maxX(MaxX), maxY(MaxY) {}
};

inline BoundingBox<float> getBoundingBox(const Triangle<RasterVertex> &triangle) {
    return BoundingBox<float>(
        std::min({triangle.a.viewPosition.x, triangle.b.viewPosition.x, triangle.c.viewPosition.x}),
        std::min({triangle.a.viewPosition.y, triangle.b.viewPosition.y, triangle.c.viewPosition.y}),
        std::max({triangle.a.viewPosition.x, triangle.b.viewPosition.x, triangle.c.viewPosition.x}),
        std::max({triangle.a.viewPosition.y, triangle.b.viewPosition.y, triangle.c.viewPosition.y})
    );
}

inline BoundingBox<int> viewBoundsToPixel(const BoundingBox<float> &viewBounds, const int width, const int height) {
    const int minX = std::clamp(static_cast<int>(std::floor(viewBounds.minX * width)), 0, width - 1);
    const int minY = std::clamp(static_cast<int>(std::floor(viewBounds.minY * height)), 0, height - 1);
    const int maxX = std::clamp(static_cast<int>(std::ceil(viewBounds.maxX * width)) - 1, 0, width - 1);
    const int maxY = std::clamp(static_cast<int>(std::ceil(viewBounds.maxY * height)) - 1, 0, height - 1);

    return BoundingBox<int>(minX, minY, maxX, maxY);
}

template <typename T>
inline BoundingBox<T> getOverlap(const BoundingBox<T> &a, const BoundingBox<T> &b) {
    return BoundingBox<T>(
        std::max(a.minX, b.minX),
        std::max(a.minY, b.minY),
        std::min(a.maxX, b.maxX),
        std::min(a.maxY, b.maxY)
    );
}






#endif