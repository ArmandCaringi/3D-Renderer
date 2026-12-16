#ifndef TRANSFORM_HPP
#define TRANSFORM_HPP

#include "../math/Quaternion.hpp"
#include "../math/Mat4.hpp"

struct Transform {
    Vec3 position;
    Quaternion rotation;
    Vec3 scale;

    Transform(
        const Vec3 &p = Vec3(),
        const Quaternion &q = Quaternion(),
        const Vec3 &s = Vec3(1, 1, 1)
    ) : position(p), rotation(q), scale(s) {}

    Transform(
        const Vec3 &p,
        const Vec3 &axis,
        const float angle,
        const Vec3 &s = Vec3(1, 1, 1)
    ) : position(p), rotation(Quaternion::fromAxisAngle(axis, angle)), scale(s) {}

    Mat4 model() const {
        return Mat4::model(position, rotation, scale);
    }

    Vec3 forward() const {
        return rotation.rotate(Vec3::zAxis());
    }

    Vec3 right() const {
        return rotation.rotate(Vec3::xAxis());
    }

    Vec3 up() const {
        return rotation.rotate(Vec3::yAxis());
    }
};



#endif