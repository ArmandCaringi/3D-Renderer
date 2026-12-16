#ifndef VEC4_HPP
#define VEC4_HPP

#include <cmath>
#include <algorithm>

#include "../misc/Logging.hpp"
#include "MathUtils.hpp"
#include "Vec3.hpp"
#include "Vec2.hpp"

struct Vec4;

inline bool isClose(const Vec4 &a, const Vec4 &b, const float absoluteTolerance=1e-9, const float relativeTolerance=1e-9);

struct Vec4 {
	float x, y, z, w;

	Vec4(const float xValue=0, const float yValue=0, const float zValue=0, const float wValue=0) : x(xValue), y(yValue), z(zValue), w(wValue) {}
	Vec4(const Vec2 &first, const Vec2 &second) : x(first.x), y(first.y), z(second.x), w(second.y) {}
	Vec4(const Vec2 &vector, const float zValue, const float wValue) : x(vector.x), y(vector.y), z(zValue), w(wValue) {}
	Vec4(const float xValue, const Vec2 &vector, const float wValue) : x(xValue), y(vector.x), z(vector.y), w(wValue) {}
	Vec4(const float xValue, const float yValue, const Vec2 &vector) : x(xValue), y(yValue), z(vector.x), w(vector.y) {}
	Vec4(const Vec3 &vector, const float wValue) : x(vector.x), y(vector.y), z(vector.z), w(wValue) {}
	Vec4(const float xValue, const Vec3 &vector) : x(xValue), y(vector.x), z(vector.y), w(vector.z) {}

	static Vec4 xAxis() {return Vec4(1.0f);}
	static Vec4 yAxis() {return Vec4(0.0f, 1.0f);}
	static Vec4 zAxis() {return Vec4(0.0f, 0.0f, 1.0f);}
	static Vec4 wAxis() {return Vec4(0.0f, 0.0f, 0.0f, 1.0f);}

	static Vec4 ones() {return Vec4(1.0f, 1.0f, 1.0f, 1.0f);}
	static Vec4 all(const float value) {return Vec4(value, value, value, value);}

	static Vec4 setX(const float xValue) {return Vec4(xValue);}
	static Vec4 setY(const float yValue) {return Vec4(0.0, yValue);}
	static Vec4 setZ(const float zValue) {return Vec4(0.0, 0.0, zValue);}
	static Vec4 setW(const float wValue) {return Vec4(0.0, 0.0, 0.0, wValue);}

	Vec4 operator+(const Vec4 &other) const {
		return Vec4(x + other.x, y + other.y, z + other.z, w + other.w);
	}

	Vec4 operator-(const Vec4 &other) const {
		return Vec4(x - other.x, y - other.y, z - other.z, w - other.w);
	}

	Vec4 operator-() const {
		return Vec4(-x, -y, -z, -w);
	}

	Vec4 operator*(const float scalar) const {
		return Vec4(x * scalar, y * scalar, z * scalar, w * scalar);
	}

	Vec4 operator*(const Vec4 other) const {
		return Vec4(x * other.x, y * other.y, z * other.z, w * other.w);
	}

	Vec4 operator/(const float scalar) const {
		if (scalar == 0.0f) {
			Logging::error(false, "Vec4 divide by zero");
		}
		float inv = 1.0 / scalar;
		return Vec4(x * inv, y * inv, z * inv, w * inv);
	}

	Vec4 &operator+=(const Vec4 &other) {
		*this = *this + other;
		return *this;
	}

	Vec4 &operator-=(const Vec4 &other) {
		*this = *this - other;
		return *this;
	}

	friend std::ostream& operator<<(std::ostream& os, const Vec4& v) {
        return os << "(" << v.x << ", " << v.y << ", " << v.z << ", " << v.w << ")";
    }

	float dot(const Vec4 &other) const {
		return std::fma(x, other.x, std::fma(y, other.y, std::fma(z, other.z, w*other.w)));
	}

	float lengthSquared() const {
		return dot(*this);
	}

	float length() const {
		return std::sqrt(lengthSquared());
	}

	Vec4 normalized() const {
		float len = length();
		if (len == 0.0f) {
			Logging::error(false, "Vec4 normalize zero");
		}
		float inv = 1.0 / len;
		return Vec4(x * inv, y * inv, z * inv, w * inv);
	}

	bool approximatelyEqual(const Vec4 &other, const float absoluteTolerance=1e-9, const float relativeTolerance=1e-9) const {
		return isClose(*this, other, absoluteTolerance, relativeTolerance);
	}

	bool operator==(const Vec4 &other) const {
		return x==other.x && y==other.y && z==other.z && w==other.w;
	}

	Vec3 xyz() const {
		return Vec3(x, y, z);
	}

	float max() const {
		return std::max({x, y, z, w});
	}
};

inline Vec4 operator*(const float scalar, const Vec4 &vector) {
	return Vec4(vector.x * scalar, vector.y * scalar, vector.z * scalar, vector.w * scalar);
}

inline bool isClose(const Vec4 &a, const Vec4 &b, const float absoluteTolerance, const float relativeTolerance) {
	return isClose(a.x, b.x, absoluteTolerance, relativeTolerance)
			&& isClose(a.y, b.y, absoluteTolerance, relativeTolerance)
			&& isClose(a.z, b.z, absoluteTolerance, relativeTolerance)
			&& isClose(a.w, b.w, absoluteTolerance, relativeTolerance);
}

inline Vec4 lerp(const Vec4 &a, const Vec4 &b, const float t) {
	return Vec4(
		lerp(a.x, b.x, t),
		lerp(a.y, b.y, t),
		lerp(a.z, b.z, t),
		lerp(a.w, b.w, t)
	);
}

inline Vec4 barycentricInterp(
    const Vec4 a, const Vec4 b, const Vec4 c,
    const float alpha, const float beta, const float gamma
) {
    return Vec4(
		barycentricInterp(a.x, b.x, c.x, alpha, beta, gamma),
		barycentricInterp(a.y, b.y, c.y, alpha, beta, gamma),
		barycentricInterp(a.z, b.z, c.z, alpha, beta, gamma),
		barycentricInterp(a.w, b.w, c.w, alpha, beta, gamma)
	);
}

#endif
