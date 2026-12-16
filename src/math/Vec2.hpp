#ifndef VEC2_HPP
#define VEC2_HPP

#include <cmath>
#include <algorithm>

#include "../misc/Logging.hpp"
#include "MathUtils.hpp"

struct Vec2;

bool isClose(const Vec2 &a, const Vec2 &b, const float absoluteTolerance=1e-9, const float relativeTolerance=1e-9);

struct Vec2 {
	float x, y;

	Vec2(const float xValue=0, const float yValue=0) : x(xValue), y(yValue) {}

	static Vec2 xAxis() {return Vec2(1.0f);}
	static Vec2 yAxis() {return Vec2(0.0f, 1.0f);}

	static Vec2 ones() {return Vec2(1.0f, 1.0f);}
	static Vec2 all(const float value) {return Vec2(value, value);}

	static Vec2 setX(const float xValue) {return Vec2(xValue);}
	static Vec2 setY(const float yValue) {return Vec2(0.0, yValue);}

	Vec2 operator+(const Vec2 &other) const {
		return Vec2(x + other.x, y + other.y);
	}

	Vec2 operator-(const Vec2 &other) const {
		return Vec2(x - other.x, y - other.y);
	}

	Vec2 operator-() const {
		return Vec2(-x, -y);
	}

	Vec2 operator*(const float scalar) const {
		return Vec2(x * scalar, y * scalar);
	}

	Vec2 operator*(const Vec2 other) const {
		return Vec2(x * other.x, y * other.y);
	}

	Vec2 operator/(const float scalar) const {
		if (scalar == 0.0f) {
			Logging::error(false, "Vec2 divide by zero");
		}
		return *this * (1.0/scalar);
	}

	Vec2 &operator+=(const Vec2 &other) {
		*this = *this + other;
		return *this;
	}

	Vec2 &operator-=(const Vec2 &other) {
		*this = *this - other;
		return *this;
	}

    friend std::ostream& operator<<(std::ostream& os, const Vec2& v) {
        return os << "(" << v.x << ", " << v.y << ")";
    }

	float dot(const Vec2 &other) const {
		return std::fma(x, other.x, y*other.y);
	}

	float cross(const Vec2 &other) const {
		return std::fma(x, other.y, -y*other.x);
	}

	float lengthSquared() const {
		return dot(*this);
	}

	float length() const {
		return std::sqrt(lengthSquared());
	}

	Vec2 normalized() const {
		return *this / length();
	}

	bool approximatelyEqual(const Vec2 &other, const float absoluteTolerance=1e-9, const float relativeTolerance=1e-9) const {
		return isClose(*this, other, absoluteTolerance, relativeTolerance);
	}

	bool operator==(const Vec2 &other) const {
		return x==other.x && y==other.y;
	}

	float max() const {
		return std::max(x, y);
	}
};

inline Vec2 operator*(const float scalar, const Vec2 &vector) {
	return vector * scalar;
}

inline bool isClose(const Vec2 &a, const Vec2 &b, const float absoluteTolerance, const float relativeTolerance) {
	return isClose(a.x, b.x, absoluteTolerance, relativeTolerance)
		&& isClose(a.y, b.y, absoluteTolerance, relativeTolerance);
}

inline Vec2 lerp(const Vec2 &a, const Vec2 &b, const float t) {
	return Vec2(
		lerp(a.x, b.x, t),
		lerp(a.y, b.y, t)
	);
}

inline Vec2 barycentricInterp(
    const Vec2 a, const Vec2 b, const Vec2 c,
    const float alpha, const float beta, const float gamma
) {
    return Vec2(
		barycentricInterp(a.x, b.x, c.x, alpha, beta, gamma),
		barycentricInterp(a.y, b.y, c.y, alpha, beta, gamma)
	);
}

#endif
