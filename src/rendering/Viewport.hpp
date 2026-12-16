#ifndef VIEWPORT_HPP
#define VIEWPORT_HPP



#include "Vertex.hpp"

inline RasterVertex clipToViewport(const VertexOut &vertex) {
    return RasterVertex(
        Vec3(
            0.5 * (vertex.clipPosition.x/vertex.clipPosition.w + 1.0),
            0.5 * (1.0 - vertex.clipPosition.y/vertex.clipPosition.w),
			vertex.clipPosition.z/vertex.clipPosition.w
        ),
        vertex.clipPosition.w,
        vertex.worldPosition,
        vertex.normal,
        vertex.texCoord,
        vertex.color
    );
}

#endif