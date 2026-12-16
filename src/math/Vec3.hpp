#ifndef VEC3_HPP
#define VEC3_HPP

#include <cmath>
#include <algorithm>

#include "../misc/Logging.hpp"
#include "MathUtils.hpp"
#include "Vec2.hpp"

struct Vec3;

bool isClose(const Vec3 &a, const Vec3 &b, const float absoluteTolerance=1e-9, const float relativeTolerance=1e-9);

struct Vec3 {
	float x, y, z;

	Vec3(const float xValue=0, const float yValue=0, const float zValue=0) : x(xValue), y(yValue), z(zValue) {}
	Vec3(const Vec2 &vector, const float zValue=0) : x(vector.x), y(vector.y), z(zValue) {}
	Vec3(const float xValue, const Vec2 &vector) : x(xValue), y(vector.x), z(vector.y) {}

	static Vec3 xAxis() {return Vec3(1.0f);}
	static Vec3 yAxis() {return Vec3(0.0f, 1.0f);}
	static Vec3 zAxis() {return Vec3(0.0f, 0.0f, 1.0f);}

	static Vec3 ones() {return Vec3(1.0f, 1.0f, 1.0f);}
	static Vec3 all(const float value) {return Vec3(value, value, value);}

	static Vec3 setX(const float xValue) {return Vec3(xValue);}
	static Vec3 setY(const float yValue) {return Vec3(0.0, yValue);}
	static Vec3 setZ(const float zValue) {return Vec3(0.0, 0.0, zValue);}

	Vec3 operator+(const Vec3 &other) const {
		return Vec3(x + other.x, y + other.y, z + other.z);
	}

	Vec3 operator-(const Vec3 &other) const {
		return Vec3(x - other.x, y - other.y, z - other.z);
	}

	Vec3 operator-() const {
		return Vec3(-x, -y, -z);
	}

	Vec3 operator*(const float scalar) const {
		return Vec3(x * scalar, y * scalar, z * scalar);
	}

	Vec3 operator*(const Vec3 other) const {
		return Vec3(x * other.x, y * other.y, z * other.z);
	}

	Vec3 operator/(const float scalar) const {
		if (scalar == 0.0f) {
			Logging::error(false, "Vec3 divide by zero");
		}
		return *this * (1.0/scalar);
	}

	Vec3 &operator+=(const Vec3 &other) {
		*this = *this + other;
		return *this;
	}

	Vec3 &operator-=(const Vec3 &other) {
		*this = *this - other;
		return *this;
	}

	inline friend Vec3 operator*(const float scalar, const Vec3 &vector) {
		return vector * scalar;
	}

	friend std::ostream& operator<<(std::ostream& os, const Vec3& v) {
        return os << "(" << v.x << ", " << v.y << ", " << v.z << ")";
    }

	float dot(const Vec3 &other) const {
		return std::fma(x, other.x, std::fma(y, other.y, z*other.z));
	}

	Vec3 cross(const Vec3 &other) const {
		return Vec3(std::fma(y, other.z, -z*other.y), std::fma(z, other.x, -x*other.z), std::fma(x, other.y, -y*other.x));
	}

	Vec3 reflect(const Vec3 &normal) const {
		return *this - 2 * dot(normal) * normal;
	}

	float lengthSquared() const {
		return dot(*this);
	}

	float length() const {
		return std::sqrt(lengthSquared());
	}

	Vec3 normalized() const {
		return *this / length();
	}

	bool approximatelyEqual(const Vec3 &other, const float absoluteTolerance=1e-9, const float relativeTolerance=1e-9) const {
		return isClose(*this, other, absoluteTolerance, relativeTolerance);
	}

	bool operator==(const Vec3 &other) const {
		return x==other.x && y==other.y && z==other.z;
	}

	float max() const {
		return std::max({x, y, z});
	}

	static inline Vec3 random3() {
		return Vec3(
			random(),
			random(),
			random()
		);
	}

	static inline Vec3 randomOnSphere() {
		Vec3 p(
			randomNormal(),
			randomNormal(),
			randomNormal()
		);

		if (p == Vec3()) return randomOnSphere();

		return p.normalized();
	}

	static inline Vec3 randomInSphere() {
		return randomOnSphere() * std::cbrt(random());
	}
};

inline bool isClose(const Vec3 &a, const Vec3 &b, const float absoluteTolerance, const float relativeTolerance) {
	return isClose(a.x, b.x, absoluteTolerance, relativeTolerance)
			&& isClose(a.y, b.y, absoluteTolerance, relativeTolerance)
			&& isClose(a.z, b.z, absoluteTolerance, relativeTolerance);
}

inline Vec3 lerp(const Vec3 &a, const Vec3 &b, const float t) {
	return Vec3(
		lerp(a.x, b.x, t),
		lerp(a.y, b.y, t),
		lerp(a.z, b.z, t)
	);
}

inline Vec3 barycentricInterp(
    const Vec3 a, const Vec3 b, const Vec3 c,
    const float alpha, const float beta, const float gamma
) {
    return Vec3(
		barycentricInterp(a.x, b.x, c.x, alpha, beta, gamma),
		barycentricInterp(a.y, b.y, c.y, alpha, beta, gamma),
		barycentricInterp(a.z, b.z, c.z, alpha, beta, gamma)
	);
}

#endif