#ifndef HYPERPLANE4_HPP
#define HYPERPLANE4_HPP

#include "../math/Vec4.hpp"

struct Hyperplane4 {
	Vec4 normal;
	float c;

    Hyperplane4(const Vec4 &norm, const float C) : normal(norm), c(C) {}

    float side(const Vec4 &p) const {
        return normal.dot(p) - c;
    }
};

#endif