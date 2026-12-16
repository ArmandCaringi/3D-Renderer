#ifndef CAMERA_HPP
#define CAMERA_HPP

#include "Transform.hpp"
#include "../math/Mat4.hpp"

using ProjectionFunction = Mat4 (*)(const float, const float, const float, const float, const float, const float);

struct Camera {
    Transform transform;
    float left;
    float right;
    float bottom;
    float top;
    float near;
    float far;
    ProjectionFunction projectionFunction;
    Mat4 projection;

    Camera(
        const Transform &tr = Transform(),
        float l = -0.1f,
        float r = 0.1f,
        float b = -0.1f,
        float t = 0.1f,
        float n = 0.1f,
        float f = 100.0f,
        ProjectionFunction pF = Mat4::perspectiveReversedZ
    )
        : transform(tr), left(l), right(r), bottom(b), top(t), near(n), far(f), projectionFunction(pF), projection(pF(l, r, b, t, n, f)) {}

    void recalculate() {
        projection = projectionFunction(left, right, bottom, top, near, far);
    }

    Mat4 view() const {
        return transform.model().inverse();
    }

    Mat4 viewProjection() const {
        return projection * view();
    }
};

#endif