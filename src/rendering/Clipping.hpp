#ifndef CLIPPING_HPP
#define CLIPPING_HPP

#include "../math/MathUtils.hpp"
#include "Vertex.hpp"
#include "../geometry/Hyperplane4.hpp"
#include "../geometry/Triangle.hpp"

#include <optional>
#include <limits>
#include <vector>
#include <array>
#include <cstdint>

struct SegmentHyperplaneIntersection {
    std::optional<VertexOut> vertex;
    float t;
    float sideA;
};

inline SegmentHyperplaneIntersection intersectSegmentHyperplane(
    const VertexOut &a,
    const VertexOut &b,
    const VertexOut &provoking,
    const Hyperplane4 &plane,
    const VertexInterpolationTypes &config
) {
    const float sideA = plane.side(a.clipPosition);

    const float denominator = plane.normal.dot(
        a.clipPosition - b.clipPosition
    );

    if (denominator == 0) {
        return {
            std::nullopt,
            std::numeric_limits<float>::quiet_NaN(),
            sideA
        };
    }

    const float t = sideA / denominator;

    return {
        interpolate(a, b, provoking, t, config),
        t,
        sideA
    };
}

struct ClippedSegment {
	std::optional<VertexOut> a;
    std::optional<VertexOut> b;
    float t;
    float sideA;
};

inline ClippedSegment clipSegmentHalfspace(
    const VertexOut &a,
    const VertexOut &b,
    const VertexOut &provoking,
    const Hyperplane4 &plane,
    const VertexInterpolationTypes &config
) {
    const auto [intersection, t, sideA] =
        intersectSegmentHyperplane(a, b, provoking, plane, config);

    const float sideB = plane.side(b.clipPosition);

    if (!intersection.has_value()) {
    	if (
        	greaterOrClose(sideA, 0.0)
        	&& greaterOrClose(sideB, 0.0)
    	) {
        	return {a, b, 1.0, sideA};
    	}

    	return {
        	std::nullopt,
        	std::nullopt,
        	std::numeric_limits<float>::quiet_NaN(),
        	sideA
    	};
}

    if (greaterOrClose(sideA, 0)) {
        if (greaterOrClose(sideB, 0)) {
            return {a, b, 1.0, sideA};
        }

        return {a, intersection, t, sideA};
    }

    if (greaterOrClose(sideB, 0)) {
        if (isClose(t, 0.0)) {
            return {a, b, 1.0, sideA};
        }

        if (t > 0.0 && lessOrClose(t, 1.0)) {
            return {intersection, b, t, sideA};
        }
    }

    return {std::nullopt, std::nullopt, t, sideA};
}

struct ClippedTriangle {
    std::optional<Triangle<VertexOut> > tri0, tri1;
};

inline ClippedTriangle clipTriangleHalfspace(
    const Triangle<VertexOut> &triangle,
    const Hyperplane4 &plane,
    const VertexOut &provoking,
    const VertexInterpolationTypes &config = VertexInterpolationTypes()
) {
	auto [v0, v1, t0, sideA] = clipSegmentHalfspace(triangle.a, triangle.b, provoking, plane, config);
    auto [v2, v3, t1, sideB] = clipSegmentHalfspace(triangle.b, triangle.c, provoking, plane, config);
    auto [v4, v5, t2, sideC] = clipSegmentHalfspace(triangle.c, triangle.a, provoking, plane, config);
    if (v0 == std::nullopt) {
        if (v2 == std::nullopt) {
            return {std::nullopt, std::nullopt};
        }
        return {Triangle<VertexOut>(*v2, *v3, *v5), std::nullopt};
    }
    if (v2 == std::nullopt) {
        if (v4 == std::nullopt) {
            return {std::nullopt, std::nullopt};
        }
        return {Triangle<VertexOut>(*v0, *v1, *v4), std::nullopt};
    }
    if (v4 == std::nullopt) {
        return {Triangle<VertexOut>(*v0, *v1, *v3), std::nullopt};
    }
    VertexOut c = (v1 == v2 ? *v3 : *v2);
	VertexOut d = (v5 == v0 ? *v4 : *v5);
	std::optional<Triangle<VertexOut>> tri1 = std::nullopt;

	if (!(isClose(c.clipPosition, d.clipPosition))) {
	    tri1 = Triangle<VertexOut>(c, d, *v0);
	}

	return {
    	Triangle<VertexOut>(*v0, *v1, c),
    	tri1
	};
}

constexpr float guardBand = 1.0;

using ClipCode = std::uint8_t;

constexpr ClipCode clipLeft   = 1 << 0;
constexpr ClipCode clipRight  = 1 << 1;
constexpr ClipCode clipBottom = 1 << 2;
constexpr ClipCode clipTop    = 1 << 3;
constexpr ClipCode clipFar    = 1 << 4;
constexpr ClipCode clipNear   = 1 << 5;

inline ClipCode clipCode(const Vec4 &p) {
    ClipCode code = 0;

    if (p.x < -p.w * guardBand) code |= clipLeft;
    if (p.x >  p.w * guardBand) code |= clipRight;
    if (p.y < -p.w * guardBand) code |= clipBottom;
    if (p.y >  p.w * guardBand) code |= clipTop;
    if (p.z < 0.0f)             code |= clipFar;
    if (p.z > p.w)              code |= clipNear;

    return code;
}

const std::array<Hyperplane4, 6> frustumPlanes = {
	Hyperplane4(Vec4( 1,  0,  0, guardBand), 0),
	Hyperplane4(Vec4(-1,  0,  0, guardBand), 0),
	Hyperplane4(Vec4( 0,  1,  0, guardBand), 0),
	Hyperplane4(Vec4( 0, -1,  0, guardBand), 0),
	Hyperplane4(Vec4( 0,  0,  1, 0), 0),
	Hyperplane4(Vec4( 0,  0, -1, 1), 0)
};

inline bool sphereOutsideViewFrustum(
    const Vec3 &center,
    const float radius,
    const float nearZ,
    const float farZ,
    const float halfWidthNear,
    const float halfHeightNear
) {
    const float z = center.z;

    if (z + radius < nearZ) return true;
    if (z - radius > farZ) return true;

    const float slopeX = halfWidthNear / nearZ;
    const float slopeY = halfHeightNear / nearZ;

    const float invLenX = 1.0f / std::sqrt(slopeX * slopeX + 1.0f);
    const float invLenY = 1.0f / std::sqrt(slopeY * slopeY + 1.0f);

    if (( center.x + slopeX * center.z) * invLenX < -radius) return true;
    if ((-center.x + slopeX * center.z) * invLenX < -radius) return true;
    if (( center.y + slopeY * center.z) * invLenY < -radius) return true;
    if ((-center.y + slopeY * center.z) * invLenY < -radius) return true;

    return false;
}

inline bool insideClip(const Vec4 &p) {
    return
        p.x >= -p.w * guardBand && p.x <= p.w * guardBand &&
        p.y >= -p.w * guardBand && p.y <= p.w * guardBand &&
        p.z >= 0.0f              && p.z <= p.w;
}

inline bool outsideClipPlane(
    const Vec4 &a,
    const Vec4 &b,
    const Vec4 &c
) {
    return
        (a.x < -a.w * guardBand && b.x < -b.w * guardBand && c.x < -c.w * guardBand) ||
        (a.x >  a.w * guardBand && b.x >  b.w * guardBand && c.x >  c.w * guardBand) ||
        (a.y < -a.w * guardBand && b.y < -b.w * guardBand && c.y < -c.w * guardBand) ||
        (a.y >  a.w * guardBand && b.y >  b.w * guardBand && c.y >  c.w * guardBand) ||
        (a.z < 0.0f && b.z < 0.0f && c.z < 0.0f) ||
        (a.z > a.w && b.z > b.w && c.z > c.w);
}

inline std::vector<Triangle<VertexOut> > clipTriangleFrustum(
    const Triangle<VertexOut> &triangle,
    const unsigned char provokingId,
    const VertexInterpolationTypes &config
    ) {

    const VertexOut provoking = triangle.vertex(provokingId);
	std::vector<Triangle<VertexOut> > current;
    std::vector<Triangle<VertexOut> > next;
    current.reserve(7);
    next.reserve(7);
    current.push_back(triangle);
	for (const Hyperplane4 &plane : frustumPlanes) {
        next.clear();
        for (const Triangle<VertexOut> &currentTriangle : current) {
			ClippedTriangle clippedTriangle = clipTriangleHalfspace(currentTriangle, plane, provoking, config);
            if (clippedTriangle.tri0.has_value()) {
                next.push_back(*clippedTriangle.tri0);
                if (clippedTriangle.tri1.has_value()) {
                    next.push_back(*clippedTriangle.tri1);
                }
            }
        }
        current.swap(next);
				if (current.empty()) {
    			break;
				}
    }
	return current;
}

#endif
