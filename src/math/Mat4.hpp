#ifndef MAT4_HPP
#define MAT4_HPP

#include <cmath>
#include <cstdlib>
#include <iostream>

#include "../misc/Logging.hpp"
#include "MathUtils.hpp"
#include "Mat3.hpp"
#include "Quaternion.hpp"
#include "Vec4.hpp"

struct Mat4;

bool isClose(const Mat4 &a, const Mat4 &b, const float absoluteTolerance=1e-9, const float relativeTolerance=1e-9);

struct Mat4 {
	Vec4 row0, row1, row2, row3;

	Mat4(const Vec4 &firstRow=Vec4(), const Vec4 &secondRow=Vec4(), const Vec4 &thirdRow=Vec4(), const Vec4 &fourthRow=Vec4()) : row0(firstRow), row1(secondRow), row2(thirdRow), row3(fourthRow) {}
	Mat4(const Mat3 &other) : row0(Vec4(other.row0, 0.0f)), row1(Vec4(other.row1, 0.0f)), row2(Vec4(other.row2, 0.0f)), row3(Vec4(0.0f, 0.0f, 0.0f, 1.0f)) {}

	Vec4 column(const size_t &index) const {
		switch (index) {
			case 0:
				return Vec4(row0.x, row1.x, row2.x, row3.x);
			case 1:
				return Vec4(row0.y, row1.y, row2.y, row3.y);
			case 2:
				return Vec4(row0.z, row1.z, row2.z, row3.z);
			case 3:
				return Vec4(row0.w, row1.w, row2.w, row3.w);
			default:
				Logging::fatal(false, "Mat4 bad col index");
				std::exit(EXIT_FAILURE);
		}
	}

	Vec4 row(const size_t &index) const {
		switch (index) {
			case 0:
				return row0;
			case 1:
				return row1;
			case 2:
				return row2;
			case 3:
				return row3;
			default:
				Logging::fatal(false, "Mat4 bad row index");
				std::exit(EXIT_FAILURE);
		}
	}

	Mat4 transposed() const {
		return Mat4(
			Vec4(row0.x, row1.x, row2.x, row3.x),
			Vec4(row0.y, row1.y, row2.y, row3.y),
			Vec4(row0.z, row1.z, row2.z, row3.z),
			Vec4(row0.w, row1.w, row2.w, row3.w)
		);
	}

	Vec4 operator*(const Vec4 &vector) const {
		return Vec4(row0.dot(vector), row1.dot(vector), row2.dot(vector), row3.dot(vector));
	}

	Mat4 operator*(const Mat4 &other) const {
		Vec4 col0(other.row0.x, other.row1.x, other.row2.x, other.row3.x);
		Vec4 col1(other.row0.y, other.row1.y, other.row2.y, other.row3.y);
		Vec4 col2(other.row0.z, other.row1.z, other.row2.z, other.row3.z);
		Vec4 col3(other.row0.w, other.row1.w, other.row2.w, other.row3.w);

		return Mat4(
			Vec4(row0.dot(col0), row0.dot(col1), row0.dot(col2), row0.dot(col3)),
			Vec4(row1.dot(col0), row1.dot(col1), row1.dot(col2), row1.dot(col3)),
			Vec4(row2.dot(col0), row2.dot(col1), row2.dot(col2), row2.dot(col3)),
			Vec4(row3.dot(col0), row3.dot(col1), row3.dot(col2), row3.dot(col3))
		);
	}

	Mat4 operator+(const Mat4 &other) const {
		return Mat4(row0 + other.row0, row1 + other.row1, row2 + other.row2, row3 + other.row3);
	}

	Mat4 operator-() const {
		return Mat4(-row0, -row1, -row2, -row3);
	}

	Mat4 operator-(const Mat4 &other) const {
		return Mat4(row0 - other.row0, row1 - other.row1, row2 - other.row2, row3 - other.row3);
	}

	Mat4 operator*(const float scalar) const {
		return Mat4(row0*scalar, row1*scalar, row2*scalar, row3*scalar);
	}

	Mat4 &operator*=(const Mat4 &other) {
		*this = *this * other;
		return *this;
	}

	Mat4 &multiplyLeft(const Mat4 &other) {
		*this = other * *this;
		return *this;
	}

	Mat4 operator/(const float scalar) const {
		if (scalar == 0.0f) {
			Logging::error(false, "Mat4 divide by zero");
		}
		return *this * (1.0 / scalar);
	}

	bool operator==(const Mat4 &other) const {
		return row0==other.row0 && row1==other.row1 && row2==other.row2 && row3==other.row3;
	}

	bool approximatelyEqual(const Mat4 &other, const float absoluteTolerance=1e-9, const float relativeTolerance=1e-9) const {
		return isClose(*this, other, absoluteTolerance, relativeTolerance);
	}

	static Mat4 identity() {
		return Mat4(Vec4(1,0,0,0), Vec4(0,1,0,0), Vec4(0,0,1,0), Vec4(0,0,0,1));
	}

	static Mat4 zero() {
		return Mat4();
	}

	static Mat4 translation(const float tx, const float ty, const float tz) {
		return Mat4(
			Vec4(1, 0, 0, tx), 
			Vec4(0, 1, 0, ty), 
			Vec4(0, 0, 1, tz), 
			Vec4(0, 0, 0, 1)
		);
	}

	static Mat4 translation(const Vec3 &t) {
		return Mat4(
			Vec4(1, 0, 0, t.x), 
			Vec4(0, 1, 0, t.y), 
			Vec4(0, 0, 1, t.z), 
			Vec4(0, 0, 0, 1)
		);
	}

	static Mat4 scale(const float sx, const float sy, const float sz) {
		return Mat4(
			Vec4(sx, 0, 0, 0), 
			Vec4(0, sy, 0, 0), 
			Vec4(0, 0, sz, 0), 
			Vec4(0, 0, 0, 1)
		);
	}

	static Mat4 scale(const Vec3 &s) {
		return Mat4::scale(s.x, s.y, s.z);
	}

	static Mat4 model(const Vec3 &pos, const Mat3 &r, const Vec3 &s) {
		return Mat4::translation(pos) * Mat4(r * Mat3::scale(s));
	}

	static Mat4 model(const Vec3 &pos, const Quaternion &q, const Vec3 &s) {
		float xx = q.x * q.x;
		float yy = q.y * q.y;
		float zz = q.z * q.z;
		float xy = q.x * q.y;
		float xz = q.x * q.z;
		float yz = q.y * q.z;
		float wx = q.w * q.x;
		float wy = q.w * q.y;
		float wz = q.w * q.z;

		return Mat4(
			Vec4((1.0f - 2.0f * (yy + zz)) * s.x,        2.0f * (xy + wz)   * s.y,         2.0f * (xz - wy)  * s.z, pos.x),
			Vec4(        2.0f * (xy - wz)  * s.x, (1.0f - 2.0f * (xx + zz)) * s.y,         2.0f * (yz + wx)  * s.z, pos.y),
			Vec4(        2.0f * (xz + wy)  * s.x,        2.0f * (yz - wx)   * s.y, (1.0f - 2.0f * (xx + yy)) * s.z, pos.z),
			Vec4(                           0.0f,                            0.0f,                            0.0f,  1.0f)
		);
	}


	float determinant() const {
		float c0 = std::fma(row0.x, row1.y, -row0.y * row1.x);
		float c1 = std::fma(row0.x, row1.z, -row0.z * row1.x);
		float c2 = std::fma(row0.x, row1.w, -row0.w * row1.x);
		float c3 = std::fma(row0.y, row1.z, -row0.z * row1.y);
		float c4 = std::fma(row0.y, row1.w, -row0.w * row1.y);
		float c5 = std::fma(row0.z, row1.w, -row0.w * row1.z);

		float s0 = std::fma(row2.x, row3.y, -row2.y * row3.x);
		float s1 = std::fma(row2.x, row3.z, -row2.z * row3.x);
		float s2 = std::fma(row2.x, row3.w, -row2.w * row3.x);
		float s3 = std::fma(row2.y, row3.z, -row2.z * row3.y);
		float s4 = std::fma(row2.y, row3.w, -row2.w * row3.y);
		float s5 = std::fma(row2.z, row3.w, -row2.w * row3.z);

		return std::fma(c0, s5, std::fma(c2, s3, std::fma(c3, s2, std::fma(c5, s0, -std::fma(c4, s1, c1 * s4)))));
	}

	Mat4 inverse() const {
		float s0 = std::fma(row0.x, row1.y, -row0.y * row1.x);
		float s1 = std::fma(row0.x, row1.z, -row0.z * row1.x);
		float s2 = std::fma(row0.x, row1.w, -row0.w * row1.x);
		float s3 = std::fma(row0.y, row1.z, -row0.z * row1.y);
		float s4 = std::fma(row0.y, row1.w, -row0.w * row1.y);
		float s5 = std::fma(row0.z, row1.w, -row0.w * row1.z);

		float c0 = std::fma(row2.x, row3.y, -row2.y * row3.x);
		float c1 = std::fma(row2.x, row3.z, -row2.z * row3.x);
		float c2 = std::fma(row2.x, row3.w, -row2.w * row3.x);
		float c3 = std::fma(row2.y, row3.z, -row2.z * row3.y);
		float c4 = std::fma(row2.y, row3.w, -row2.w * row3.y);
		float c5 = std::fma(row2.z, row3.w, -row2.w * row3.z);

		float det = std::fma(s0, c5, std::fma(s2, c3, std::fma(s3, c2, std::fma(s5, c0, -std::fma(s1, c4, s4 * c1)))));
		if (det == 0.0) {
			Logging::error(false, "Mat4 inverse is singular");
			return Mat4::zero();
		}
		float invDet = 1.0 / det;

		return Mat4(
			Vec4(
				(std::fma(row1.y, c5, std::fma(row1.w, c3, -row1.z * c4))) * invDet,
				(std::fma(row0.z, c4, -(std::fma(row0.w, c3, row0.y * c5)))) * invDet,
				(std::fma(row3.y, s5, std::fma(row3.w, s3, -row3.z * s4))) * invDet,
				(std::fma(row2.z, s4, -(std::fma(row2.w, s3, row2.y * s5)))) * invDet
			),
			Vec4(
				(std::fma(row1.z, c2, -(std::fma(row1.w, c1, row1.x * c5)))) * invDet,
				(std::fma(row0.x, c5, std::fma(row0.w, c1, -row0.z * c2))) * invDet,
				(std::fma(row3.z, s2, -(std::fma(row3.w, s1, row3.x * s5)))) * invDet,
				(std::fma(row2.x, s5, std::fma(row2.w, s1, -row2.z * s2))) * invDet
			),
			Vec4(
				(std::fma(row1.x, c4, std::fma(row1.w, c0, -row1.y * c2))) * invDet,
				(std::fma(row0.y, c2, -(std::fma(row0.w, c0, row0.x * c4)))) * invDet,
				(std::fma(row3.x, s4, std::fma(row3.w, s0, -row3.y * s2))) * invDet,
				(std::fma(row2.y, s2, -(std::fma(row2.w, s0, row2.x * s4)))) * invDet
			),
			Vec4(
				(std::fma(row1.y, c1, -(std::fma(row1.z, c0, row1.x * c3)))) * invDet,
				(std::fma(row0.x, c3, std::fma(row0.z, c0, -row0.y * c1))) * invDet,
				(std::fma(row3.y, s2, -(std::fma(row3.z, s0, row3.x * s3)))) * invDet,
				(std::fma(row2.x, s3, std::fma(row2.z, s0, -row2.y * s1))) * invDet
			)
		);
	}

	static Mat4 lookAt(const Vec3 &eye, const Vec3 &target, const Vec3 &up=Vec3(0, 1, 0)) {
		if ((target - eye).lengthSquared() == 0.0f || up.cross(target - eye).lengthSquared() == 0.0f) {
			Logging::warn(false, "Mat4 degenerate look-at");
		}
		Vec3 f = (target - eye).normalized();
		Vec3 r = up.cross(f).normalized();
		Vec3 n = f.cross(r);

		Mat4 transMatT = Mat4(
			Vec4::setX(1.0),
			Vec4::setY(1.0),
			Vec4::setZ(1.0),
			Vec4(-eye, 1.0)
		);
		Mat4 rotMatT = Mat4(
			Vec4(r, 0.0),
			Vec4(n, 0.0),
			Vec4(f, 0.0),
			Vec4::setW(1.0)
		);

		return (transMatT * rotMatT).transposed();
	}

	static Mat4 perspective(const float l, const float r, const float b, const float t, const float n, const float f) {
		if (r == l || t == b || n == 0.0f || f == n) {
			Logging::error(false, "Mat4 invalid perspective bounds");
		}
		float overWidth = 1.0/(r-l);
		float overHeight = 1.0/(t-b);
		float overDepth = 1.0/(f-n);
		return Mat4(
			Vec4(2*n*overWidth, 0, -(r+l)*overWidth, 0),
			Vec4(0, 2*n*overHeight, -(t+b)*overHeight, 0),
			Vec4(0, 0, f*overDepth, -f*n*overDepth),
			Vec4(0, 0, 1, 0)
		);
	}

	static Mat4 perspective(const float l, const float r, const float b, const float t, const float n) {
		if (r == l || t == b || n == 0.0f) {
			Logging::error(false, "Mat4 invalid perspective bounds");
		}
		float overWidth = 1.0/(r-l);
		float overHeight = 1.0/(t-b);
		return Mat4(
			Vec4(2*n*overWidth, 0, -(r+l)*overWidth, 0),
			Vec4(0, 2*n*overHeight, -(t+b)*overHeight, 0),
			Vec4(0, 0, 1, -n),
			Vec4(0, 0, 1, 0)
		);
	}

	static Mat4 perspectiveReversedZ(const float l=-0.1f, const float r=0.1f, const float b=-0.1f, const float t=0.1f, const float n=0.1f, const float f=100.0f) {
		if (r == l || t == b || n == 0.0f || f == n) {
			Logging::error(false, "Mat4 invalid perspective bounds");
		}
		float overWidth = 1.0/(r-l);
		float overHeight = 1.0/(t-b);
		float overDepth = 1.0/(f-n);
		return Mat4(
			Vec4(2*n*overWidth, 0, -(r+l)*overWidth, 0),
			Vec4(0, 2*n*overHeight, -(t+b)*overHeight, 0),
			Vec4(0, 0, -n*overDepth, f*n*overDepth),
			Vec4(0, 0, 1, 0)
		);
	}

	static Mat4 perspectiveReversedZ(const float l, const float r, const float b, const float t, const float n) {
		if (r == l || t == b || n == 0.0f) {
			Logging::error(false, "Mat4 invalid perspective bounds");
		}
		float overWidth = 1.0/(r-l);
		float overHeight = 1.0/(t-b);
		return Mat4(
			Vec4(2*n*overWidth, 0, -(r+l)*overWidth, 0),
			Vec4(0, 2*n*overHeight, -(t+b)*overHeight, 0),
			Vec4(0, 0, 0, n),
			Vec4(0, 0, 1, 0)
		);
	}

	static Mat4 orthographic(const float l, const float r, const float b, const float t, const float n, const float f) {
		if (r == l || t == b || f == n) {
			Logging::error(false, "Mat4 invalid orthographic bounds");
		}
		float overWidth = 1.0/(r-l);
		float overHeight = 1.0/(t-b);
		float overDepth = 1.0/(f-n);
		return Mat4(
			Vec4(2*overWidth, 0, 0, -(r+l)*overWidth),
			Vec4(0, 2*overHeight, 0, -(t+b)*overHeight),
			Vec4(0, 0, overDepth, -n*overDepth),
			Vec4(0, 0, 0, 1)
		);
	}

	static Mat4 orthographicReversedZ(const float l, const float r, const float b, const float t, const float n, const float f) {
		if (r == l || t == b || f == n) {
			Logging::error(false, "Mat4 invalid orthographic bounds");
		}
		float overWidth = 1.0/(r-l);
		float overHeight = 1.0/(t-b);
		float overDepth = 1.0/(f-n);
		return Mat4(
			Vec4(2*overWidth, 0, 0, -(r+l)*overWidth),
			Vec4(0, 2*overHeight, 0, -(t+b)*overHeight),
			Vec4(0, 0, -overDepth, f*overDepth),
			Vec4(0, 0, 0, 1)
		);
	}

};

inline Mat4 operator*(const float scalar, const Mat4 &matrix) {
	return matrix * scalar;
}

inline bool isClose(const Mat4 &a, const Mat4 &b, const float absoluteTolerance, const float relativeTolerance) {
	return isClose(a.row0, b.row0, absoluteTolerance, relativeTolerance)
			&& isClose(a.row1, b.row1, absoluteTolerance, relativeTolerance)
			&& isClose(a.row2, b.row2, absoluteTolerance, relativeTolerance)
			&& isClose(a.row3, b.row3, absoluteTolerance, relativeTolerance);
}

#endif