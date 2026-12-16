
#ifndef QUATERNION_HPP
#define QUATERNION_HPP

#include <cmath>
#include <cstdlib>
#include <iostream>

#include "../misc/Logging.hpp"
#include "MathUtils.hpp"
#include "Vec3.hpp"
#include "Mat3.hpp"

struct Quaternion;

bool isClose(const Quaternion &a, const Quaternion &b, const float absoluteTolerance=1e-9, const float relativeTolerance=1e-9);

struct Quaternion {
	float w, x, y, z;

	Quaternion(const float scalar=1.0f, const float imaginaryX=0.0f, const float imaginaryY=0.0f, const float imaginaryZ=0.0f) : w(scalar), x(imaginaryX), y(imaginaryY), z(imaginaryZ) {}

	Quaternion(const float scalar, const Vec3 &imaginaryPart) : w(scalar), x(imaginaryPart.x), y(imaginaryPart.y), z(imaginaryPart.z) {}

	Vec3 imaginary() const {
		return Vec3(x, y, z);
	}

	float lengthSquared() const {
		return std::fma(w, w, std::fma(x, x, std::fma(y, y, z * z)));
	}

	float length() const {
		return std::sqrt(lengthSquared());
	}

	Quaternion normalized() const {
		float lenSq = lengthSquared();
		if (lenSq == 0.0f) {
			Logging::error(false, "Quaternion normalize error: length is zero");
			return Quaternion::identity();
		}
		float invLen = 1.0f / std::sqrt(lenSq);
		return Quaternion(w * invLen, x * invLen, y * invLen, z * invLen);
	}

	Quaternion conjugated() const {
		return Quaternion(w, -x, -y, -z);
	}

	Quaternion inverse() const {
		float lenSq = lengthSquared();
		if (lenSq == 0.0f) {
			Logging::error(false, "Quaternion inverse error: length is zero");
			return Quaternion::zero();
		}
		float invLenSq = 1.0f / lenSq;
		return Quaternion(w * invLenSq, -x * invLenSq, -y * invLenSq, -z * invLenSq);
	}

	Vec3 rotate(const Vec3 &vector) const {
		Vec3 qVec(x, y, z);
		Vec3 t = vector.cross(qVec) * 2.0f;
		return vector + (t * w) - qVec.cross(t);
	}

	Quaternion operator*(const Quaternion &other) const {
		return Quaternion(
			std::fma(w, other.w, -std::fma(x, other.x, std::fma(y, other.y, z * other.z))),
			std::fma(w, other.x,  std::fma(x, other.w, std::fma(y, other.z, -z * other.y))),
			std::fma(w, other.y,  std::fma(-x, other.z, std::fma(y, other.w, z * other.x))),
			std::fma(w, other.z,  std::fma(x, other.y, -std::fma(y, other.x, -z * other.w)))
		);
	}

	Quaternion operator+(const Quaternion &other) const {
		return Quaternion(w + other.w, x + other.x, y + other.y, z + other.z);
	}

	Quaternion operator-() const {
		return Quaternion(-w, -x, -y, -z);
	}

	Quaternion operator-(const Quaternion &other) const {
		return Quaternion(w - other.w, x - other.x, y - other.y, z - other.z);
	}

	Quaternion operator*(const float scalar) const {
		return Quaternion(w * scalar, x * scalar, y * scalar, z * scalar);
	}

	Quaternion &operator*=(const Quaternion &other) {
		*this = *this * other;
		return *this;
	}

	Quaternion &multiplyLeft(const Quaternion &other) {
		*this = other * *this;
		return *this;
	}

	Quaternion operator/(const float scalar) const {
		if (scalar == 0.0f) {
			Logging::error(false, "Quaternion divide by zero");
		}
		return *this * (1.0f / scalar);
	}

	bool operator==(const Quaternion &other) const {
		return w == other.w && x == other.x && y == other.y && z == other.z;
	}

	bool approximatelyEqual(const Quaternion &other, const float absoluteTolerance=1e-9, const float relativeTolerance=1e-9) const {
		return isClose(*this, other, absoluteTolerance, relativeTolerance);
	}

	Mat3 toMat3() const {
		float xx2 = 2.0f * x * x;
		float yy2 = 2.0f * y * y;
		float zz2 = 2.0f * z * z;

		return Mat3(
			Vec3(1.0f - yy2 - zz2, 2.0f * (x * y + w * z), 2.0f * (x * z - w * y)),
			Vec3(2.0f * (x * y - w * z), 1.0f - xx2 - zz2, 2.0f * (y * z + w * x)),
			Vec3(2.0f * (x * z + w * y), 2.0f * (y * z - w * x), 1.0f - xx2 - yy2)
		);
	}

	static Quaternion identity() {
		return Quaternion(1.0f, 0.0f, 0.0f, 0.0f);
	}

	static Quaternion zero() {
		return Quaternion(0.0f, 0.0f, 0.0f, 0.0f);
	}

	static Quaternion fromAxisAngle(const Vec3 &axis, const float angle) {
		if (axis.lengthSquared() == 0.0f) {
			Logging::warn(false, "Quaternion rotation axis is zero");
			return Quaternion::identity();
		}

		Vec3 n = axis.normalized();
		float halfAngle = angle * 0.5f;
		float s = std::sin(halfAngle);
		float c = std::cos(halfAngle);

		return Quaternion(c, n.x * s, n.y * s, n.z * s);
	}

	static Quaternion fromMat3(const Mat3 &m) {
		float tr = m.row0.x + m.row1.y + m.row2.z;

		if (tr > 0.0f) {
			float S = std::sqrt(tr + 1.0f) * 2.0f;
			float invS = 1.0f / S;
			return Quaternion(
				0.25f * S,
				(m.row1.z - m.row2.y) * invS,
				(m.row2.x - m.row0.z) * invS,
				(m.row0.y - m.row1.x) * invS
			);
		} else if (m.row0.x > m.row1.y && m.row0.x > m.row2.z) {
			float S = std::sqrt(1.0f + m.row0.x - m.row1.y - m.row2.z) * 2.0f;
			float invS = 1.0f / S;
			return Quaternion(
				(m.row1.z - m.row2.y) * invS,
				0.25f * S,
				(m.row0.y + m.row1.x) * invS,
				(m.row0.z + m.row2.x) * invS
			);
		} else if (m.row1.y > m.row2.z) {
			float S = std::sqrt(1.0f + m.row1.y - m.row0.x - m.row2.z) * 2.0f;
			float invS = 1.0f / S;
			return Quaternion(
				(m.row2.x - m.row0.z) * invS,
				(m.row0.y + m.row1.x) * invS,
				0.25f * S,
				(m.row1.z + m.row2.y) * invS
			);
		} else {
			float S = std::sqrt(1.0f + m.row2.z - m.row0.x - m.row1.y) * 2.0f;
			float invS = 1.0f / S;
			return Quaternion(
				(m.row0.y - m.row1.x) * invS,
				(m.row0.z + m.row2.x) * invS,
				(m.row1.z + m.row2.y) * invS,
				0.25f * S
			);
		}
	}

	static Quaternion fromXYZ(const float rotX, const float rotY, const float rotZ) {
		float cx = std::cos(rotX * 0.5f);
		float sx = std::sin(rotX * 0.5f);
		float cy = std::cos(rotY * 0.5f);
		float sy = std::sin(rotY * 0.5f);
		float cz = std::cos(rotZ * 0.5f);
		float sz = std::sin(rotZ * 0.5f);

		float cc = cx * cy;
		float sc = sx * cy;
		float cs = cx * sy;
		float ss = sx * sy;

		return Quaternion(
			std::fma(cc, cz, ss * sz),
			std::fma(sc, cz, -cs * sz),
			std::fma(cs, cz, sc * sz),
			std::fma(cc, sz, -ss * cz)
		);
	}

	static Quaternion fromXYZ(const Vec3 &angles) {
		return Quaternion::fromXYZ(angles.x, angles.y, angles.z);
	}

	static Quaternion fromLookAt(const Vec3 &eye, const Vec3 &target, const Vec3 &up=Vec3(0.0f, 1.0f, 0.0f)) {
		Vec3 forward = eye - target;
		float forwardLengthSquared = forward.lengthSquared();
		if (forwardLengthSquared == 0.0f) {
			Logging::warn(false, "Quaternion degenerate look-at");
			return Quaternion::identity();
		}

		forward = forward / std::sqrt(forwardLengthSquared);

		Vec3 referenceUp = up;
		if (referenceUp.lengthSquared() == 0.0f) {
			Logging::warn(false, "Quaternion degenerate look-at up vector");
			referenceUp = (std::abs(forward.y) < 0.999f)
				? Vec3::yAxis()
				: Vec3::zAxis();
		} else {
			referenceUp = referenceUp.normalized();
		}

		Vec3 right = referenceUp.cross(forward);
		if (right.lengthSquared() == 0.0f) {
			Logging::warn(false, "Quaternion degenerate look-at up vector");
			referenceUp = (std::abs(forward.y) < 0.999f)
				? Vec3::yAxis()
				: Vec3::zAxis();
			right = referenceUp.cross(forward);
		}
		right = right.normalized();

		Vec3 correctedUp = forward.cross(right).normalized();
		Mat3 basis(
			Vec3(right.x, correctedUp.x, forward.x),
			Vec3(right.y, correctedUp.y, forward.y),
			Vec3(right.z, correctedUp.z, forward.z)
		);

		return Quaternion::fromMat3(basis);
	}

	static Quaternion lookAt(const Vec3 &eye, const Vec3 &target, const Vec3 &up=Vec3(0.0f, 1.0f, 0.0f)) {
		return Quaternion::fromLookAt(eye, target, up);
	}


    static Quaternion fromYawPitchRoll(const float yaw, const float pitch, const float roll = 0.0f) {
        float cy = std::cos(yaw * 0.5f);
        float sy = -std::sin(yaw * 0.5f);
        float cp = std::cos(pitch * 0.5f);
        float sp = std::sin(pitch * 0.5f);
        float cr = std::cos(roll * 0.5f);
        float sr = std::sin(roll * 0.5f);

        return Quaternion(
            cy * cp * cr - sy * sp * sr,
            cy * sp * cr - sy * cp * sr,
            sy * cp * cr + cy * sp * sr,
            cy * cp * sr + sy * sp * cr
        );
    }

};

inline Quaternion operator*(const float scalar, const Quaternion &quaternion) {
	return quaternion * scalar;
}

inline bool isClose(const Quaternion &a, const Quaternion &b, const float absoluteTolerance, const float relativeTolerance) {
	return isClose(a.w, b.w, absoluteTolerance, relativeTolerance)
			&& isClose(a.x, b.x, absoluteTolerance, relativeTolerance)
			&& isClose(a.y, b.y, absoluteTolerance, relativeTolerance)
			&& isClose(a.z, b.z, absoluteTolerance, relativeTolerance);
}

#endif
