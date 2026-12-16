#ifndef INTERPOLATION_TYPE_HPP
#define INTERPOLATION_TYPE_HPP

#include "../math/MathUtils.hpp"

enum class InterpolationType : char {
	Perspective,
    NoPerspective,
    Flat
};

template<typename T>
T interpolate(const T &a, const T &b, const T &provoking, const float t, const InterpolationType interpolationType) {
	switch (interpolationType) {
        case (InterpolationType::Perspective):
        	return lerp(a, b, t);
        case (InterpolationType::NoPerspective):
        	return lerp(a, b, t);
        case (InterpolationType::Flat):
        	return provoking;
        default:
            return lerp(a, b, t);
    }
}

template <typename T>
inline T interpolate(
    const T &a,
	const T &b,
    const T &c,
    const T &provoking,
    const float alpha,
    const float beta,
    const float gamma,
    const InterpolationType t
) {
	switch (t) {
        case (InterpolationType::Perspective):
        	return barycentricInterp(a, b, c, alpha, beta, gamma);
        case (InterpolationType::NoPerspective):
        	return lerp(a, b, c, alpha, beta, gamma);
        case (InterpolationType::Flat):
        	return provoking;
    }
}       

#endif