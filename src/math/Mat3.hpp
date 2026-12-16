#ifndef MAT3_HPP
#define MAT3_HPP


#include <cmath>
#include <cstdlib>
#include <iostream>

#include "../misc/Logging.hpp"
#include "Vec3.hpp"

struct Mat3;

bool isClose(const Mat3 &a, const Mat3 &b, const float absoluteTolerance=1e-9, const float relativeTolerance=1e-9);

struct Mat3 {
	Vec3 row0, row1, row2;

	Mat3(const Vec3 &firstRow=Vec3(), const Vec3 &secondRow=Vec3(), const Vec3 &thirdRow=Vec3()) : row0(firstRow), row1(secondRow), row2(thirdRow) {}

	Vec3 column(const size_t &index) const {
		switch (index) {
			case 0:
				return Vec3(row0.x, row1.x, row2.x);
			case 1:
				return Vec3(row0.y, row1.y, row2.y);
			case 2:
				return Vec3(row0.z, row1.z, row2.z);
			default:
				Logging::fatal(false, "Mat3 bad col index");
				std::exit(EXIT_FAILURE);
		}
	}

	Vec3 row(const size_t &index) const {
		switch (index) {
			case 0:
				return row0;
			case 1:
				return row1;
			case 2:
				return row2;
			default:
				Logging::fatal(false, "Mat3 bad row index");
				std::exit(EXIT_FAILURE);
		}
	}

	Mat3 transposed() const {
		return Mat3(
			Vec3(row0.x, row1.x, row2.x),
			Vec3(row0.y, row1.y, row2.y),
			Vec3(row0.z, row1.z, row2.z)
		);
	}

	Vec3 operator*(const Vec3 &vector) const {
		return Vec3(row0.dot(vector), row1.dot(vector), row2.dot(vector));
	}

	Mat3 operator*(const Mat3 &other) const {
		Vec3 col0(other.row0.x, other.row1.x, other.row2.x);
		Vec3 col1(other.row0.y, other.row1.y, other.row2.y);
		Vec3 col2(other.row0.z, other.row1.z, other.row2.z);
		return Mat3(
			Vec3(row0.dot(col0), row0.dot(col1), row0.dot(col2)),
			Vec3(row1.dot(col0), row1.dot(col1), row1.dot(col2)),
			Vec3(row2.dot(col0), row2.dot(col1), row2.dot(col2))
		);
	}

	Mat3 operator+(const Mat3 &other) const {
		return Mat3(row0 + other.row0, row1 + other.row1, row2 + other.row2);
	}

	Mat3 operator-() const {
		return Mat3(-row0, -row1, -row2);
	}

	Mat3 operator-(const Mat3 &other) const {
		return Mat3(row0 - other.row0, row1 - other.row1, row2 - other.row2);
	}

	Mat3 operator*(const float scalar) const {
		return Mat3(row0*scalar, row1*scalar, row2*scalar);
	}

	Mat3 &operator*=(const Mat3 &other) {
		*this = *this * other;
		return *this;
	}

	Mat3 &multiplyLeft(const Mat3 &other) {
		*this = other * *this;
		return *this;
	}

	Mat3 operator/(const float scalar) const {
		if (scalar == 0.0f) {
			Logging::error(false, "Mat3 divide by zero");
		}
		return *this * (1.0 / scalar);
	}

	bool operator==(const Mat3 &other) const {
		return row0==other.row0 && row1==other.row1 && row2==other.row2;
	}

	bool approximatelyEqual(const Mat3 &other, const float absoluteTolerance=1e-9, const float relativeTolerance=1e-9) const {
		return isClose(*this, other, absoluteTolerance, relativeTolerance);
	}

	static Mat3 identity() {
		return Mat3(Vec3(1,0,0), Vec3(0,1,0), Vec3(0,0,1));
	}

	static Mat3 zero() {
		return Mat3();
	}

	static Mat3 scale(const float sx, const float sy, const float sz) {
		return Mat3(
			Vec3(sx, 0, 0), 
			Vec3(0, sy, 0), 
			Vec3(0, 0, sz)
		);
	}

	static Mat3 scale(const Vec3 &s) {
		return Mat3::scale(s.x, s.y, s.z);
	}

	static Mat3 rotationX(const float angle) {
		float sine = std::sin(angle);
		float cosine = std::cos(angle);
		return Mat3(
			Vec3(1, 0, 0), 
			Vec3(0, cosine, -sine), 
			Vec3(0, sine, cosine)
		);
	}

	static Mat3 rotationY(const float angle) {
		float sine = std::sin(angle);
		float cosine = std::cos(angle);
		return Mat3(
			Vec3(cosine, 0, sine), 
			Vec3(0, 1, 0), 
			Vec3(-sine, 0, cosine)
		);
	}

	static Mat3 rotationZ(const float angle) {
		float sine = std::sin(angle);
		float cosine = std::cos(angle);
		return Mat3(
			Vec3(cosine, -sine, 0), 
			Vec3(sine, cosine, 0), 
			Vec3(0, 0, 1)
		);
	}

	static Mat3 rotation(const float rotX, const float rotY, const float rotZ) {
		return Mat3::rotationZ(rotZ) * Mat3::rotationY(rotY) * Mat3::rotationX(rotX);
	}

	static Mat3 rotation(const Vec3 &r) {
		return Mat3::rotation(r.x, r.y, r.z);
	}

	static Mat3 rotateAxisAngle(const Vec3 &axis, const float angle) {
		if (axis.lengthSquared() == 0.0f) {
			Logging::warn(false, "Mat3 rotation axis is zero");
		}
		Vec3 n = axis.normalized(); 
		float x = n.x;
		float y = n.y;
		float z = n.z;
		
		float c = cosf(angle);
		float s = sinf(angle);
		float t = 1.0f - c;

		float tx = t * x;
		float ty = t * y;
		float tz = t * z;
		float sx = s * x;
		float sy = s * y;
		float sz = s * z;

		return Mat3(
			Vec3(std::fma(tx, x, c), std::fma(tx, y, sz), std::fma(tx, z, -sy)),
			Vec3(std::fma(tx, y, -sz), std::fma(ty, y, c), std::fma(ty, z, sx)),
			Vec3(std::fma(tx, z, sy), std::fma(ty, z, -sx), std::fma(tz, z, c))
		);
	}

	static Mat3 rotateYawPitchRoll(const float yaw, const float pitch, const float roll = 0.0f) {
		return rotationZ(roll) * rotationY(yaw) * rotationX(-pitch);
	}

	static Mat3 rotateLookAt(const Vec3 &eye, const Vec3 &target, const Vec3 &up=Vec3(0.0f, 1.0f, 0.0f)) {
		if ((eye - target).lengthSquared() == 0.0f || up.cross(eye - target).lengthSquared() == 0.0f) {
			Logging::warn(false, "Mat3 degenerate look-at");
		}
		Vec3 f = (eye - target).normalized();
		Vec3 r = up.cross(f).normalized();
		Vec3 n = f.cross(r);

		return Mat3(
			r, n, f
		).transposed();
	}

	float determinant() const {
		float c00 = std::fma(row1.y, row2.z, -row1.z * row2.y);
		float c01 = std::fma(row1.z, row2.x, -row1.x * row2.z);
		float c02 = std::fma(row1.x, row2.y, -row1.y * row2.x);

		return std::fma(row0.x, c00, std::fma(row0.y, c01, row0.z * c02));
	}

	Mat3 inverse() const {
		float c00 = std::fma(row1.y, row2.z, -row1.z * row2.y);
		float c01 = std::fma(row1.z, row2.x, -row1.x * row2.z);
		float c02 = std::fma(row1.x, row2.y, -row1.y * row2.x);

		float det = std::fma(row0.x, c00, std::fma(row0.y, c01, row0.z * c02));
		if (det == 0.0f) {
			Logging::error(false, "Mat3 inverse is singular");
			return Mat3::zero();
		}
		float invDet = 1.0f / det;

		float c10 = std::fma(row0.z, row2.y, -row0.y * row2.z);
		float c11 = std::fma(row0.x, row2.z, -row0.z * row2.x);
		float c12 = std::fma(row0.y, row2.x, -row0.x * row2.y);

		float c20 = std::fma(row0.y, row1.z, -row0.z * row1.y);
		float c21 = std::fma(row0.z, row1.x, -row0.x * row1.z);

		return Mat3(
			Vec3(c00 * invDet, c10 * invDet, c20 * invDet),
			Vec3(c01 * invDet, c11 * invDet, c21 * invDet),
			Vec3(c02 * invDet, c12 * invDet, (std::fma(row0.x, row1.y, -row0.y * row1.x)) * invDet)
		);
	}

};

inline Mat3 operator*(const float scalar, const Mat3 &matrix) {
	return matrix * scalar;
}

inline bool isClose(const Mat3 &a, const Mat3 &b, const float absoluteTolerance, const float relativeTolerance) {
	return isClose(a.row0, b.row0, absoluteTolerance, relativeTolerance)
			&& isClose(a.row1, b.row1, absoluteTolerance, relativeTolerance)
			&& isClose(a.row2, b.row2, absoluteTolerance, relativeTolerance);
}




#endif