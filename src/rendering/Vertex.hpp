#ifndef VERTEX_HPP
#define VERTEX_HPP

#include "../math/Vec2.hpp"
#include "../math/Vec3.hpp"
#include "../math/Vec4.hpp"
#include "InterpolationType.hpp"

struct VertexIn {
    Vec3 position;
    Vec3 normal;
    Vec2 texCoord;
    Vec4 color;

    VertexIn(
        const Vec3 &vertexPosition,
        const Vec3 &vertexNormal,
        const Vec2 &vertexTexCoord,
        const Vec4 &vertexColor
    ) :
    	position(vertexPosition),
		normal(vertexNormal),
        texCoord(vertexTexCoord),
        color(vertexColor)
    {}

    bool operator==(const VertexIn &other) const {
		return position == other.position
            && normal == other.normal
            && texCoord == other.texCoord
            && color == other.color;
    }

};

inline VertexIn lerp(const VertexIn &a, const VertexIn &b, const float t) {
    return VertexIn(
		lerp(a.position, b.position, t),
        lerp(a.normal, b.normal, t),
        lerp(a.texCoord, b.texCoord, t),
        lerp(a.color, b.color, t)
    );
}

struct VertexOut {
    Vec4 clipPosition;
    Vec3 worldPosition;
    Vec3 normal;
    Vec2 texCoord;
    Vec4 color;

    VertexOut(
        const Vec4 &clip = Vec4(),
        const Vec3 &world = Vec3(),
        const Vec3 &vertexNormal = Vec3(),
        const Vec2 &vertexTexCoord = Vec2(),
        const Vec4 &vertexColor = Vec4()
    ) :
    	clipPosition(clip),
        worldPosition(world),
		normal(vertexNormal),
        texCoord(vertexTexCoord),
        color(vertexColor)
    {}

    bool operator==(const VertexOut &other) const {
		return clipPosition == other.clipPosition
        	&& worldPosition == other.worldPosition
            && normal == other.normal
            && texCoord == other.texCoord
            && color == other.color;
    }
};

inline VertexOut lerp(const VertexOut &a, const VertexOut &b, const float t) {
    return VertexOut(
		lerp(a.clipPosition, b.clipPosition, t),
        lerp(a.worldPosition, b.worldPosition, t),
        lerp(a.normal, b.normal, t),
        lerp(a.texCoord, b.texCoord, t),
        lerp(a.color, b.color, t)
    );
}

struct VertexInterpolationTypes {
    InterpolationType worldPosition;
    InterpolationType normal;
    InterpolationType texCoord;
    InterpolationType color;

    VertexInterpolationTypes(
        const InterpolationType worldPositionInterpolation=InterpolationType::Perspective,
        const InterpolationType normalInterpolation=InterpolationType::Perspective,
        const InterpolationType texCoordInterpolation=InterpolationType::Perspective,
        const InterpolationType colorInterpolation=InterpolationType::Perspective
    ) :
        worldPosition(worldPositionInterpolation),
		normal(normalInterpolation),
        texCoord(texCoordInterpolation),
        color(colorInterpolation)
    {}
};

inline VertexOut interpolate(const VertexOut &a, const VertexOut &b, const VertexOut &provoking, const float t, const VertexInterpolationTypes &config) {
	Vec4 clipPosition = lerp(a.clipPosition, b.clipPosition, t);
	Vec3 worldPosition = interpolate(
        a.worldPosition,
        b.worldPosition,
        provoking.worldPosition,
        t,
		config.worldPosition
	);
	Vec3 normal = interpolate(
        a.normal,
        b.normal,
        provoking.normal,
        t,
		config.normal
	);
	Vec2 texCoord = interpolate(
        a.texCoord,
        b.texCoord,
        provoking.texCoord,
        t,
		config.texCoord
	);
	Vec4 color = interpolate(
        a.color,
        b.color,
        provoking.color,
        t,
		config.color
	);

    return VertexOut(clipPosition, worldPosition, normal, texCoord, color);
}

struct RasterVertex {
	Vec3 viewPosition;
	float clipW;
	Vec3 worldPosition;
	Vec3 normal;
	Vec2 texCoord;
	Vec4 color;

	RasterVertex(
        const Vec3 &view=Vec3(),
        const float &clipWeight=0.0f,
        const Vec3 &world=Vec3(),
        const Vec3 &vertexNormal=Vec3(),
        const Vec2 &vertexTexCoord=Vec2(),
        const Vec4 &vertexColor=Vec4()
    ) :
    	viewPosition(view),
        clipW(clipWeight),
        worldPosition(world),
		normal(vertexNormal),
        texCoord(vertexTexCoord),
        color(vertexColor)
    {}
};

#endif