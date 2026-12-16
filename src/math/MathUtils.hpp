#ifndef MATH_UTILS_HPP
#define MATH_UTILS_HPP

#include <cmath>
#include <cstdint>

inline bool isClose(float a, float b, float absoluteTolerance = 1e-9, float relativeTolerance = 1e-9) {
    if (a == b) {
		return true;
	}

	if (std::isnan(a) || std::isnan(b)) {
		return false;
	}

	float absA = std::abs(a);
	float absB = std::abs(b);
	float maxVal = (absA > absB) ? absA : absB;

	return std::abs(a - b) <= ((absoluteTolerance > relativeTolerance * maxVal) ? absoluteTolerance : relativeTolerance * maxVal);
}

inline bool greaterOrClose(float a, float b, float absoluteTolerance = 1e-9, float relativeTolerance = 1e-9) {
	return a > b || isClose(a, b);
}

inline bool lessOrClose(float a, float b, float absoluteTolerance = 1e-9, float relativeTolerance = 1e-9) {
	return a < b || isClose(a, b);
}

template <typename T>
inline T lerp(const T &a, const T &b, const float t) {
    return std::fma(t, b, (1.0f - t) * a);
}


inline std::uint8_t lerp(const std::uint8_t a, const std::uint8_t b, const float t) {
    const std::int32_t t_fixed = static_cast<std::int32_t>(t * 256.0f);

    return static_cast<std::uint8_t>(a + (((b - a) * t_fixed) >> 8));
}

template <typename T>
inline T barycentricInterp(
    const T a, const T b, const T c,
    const float alpha, const float beta, const float gamma
) {
    return std::fma(alpha, a, std::fma(beta, b, gamma * c));
}


inline float mod1(const float x) {
	return x - std::floor(x);
}

inline float wrap(const float value, const float size) {
    float v_div_s = value / size;
    float truncated = (float)(int)(v_div_s);
    if (v_div_s < 0.0f && v_div_s != truncated) {
        truncated -= 1.0f;
    }
    float remainder = value - (truncated * size);
    return remainder;
}


float fastLog2(float val) {
    int* px = (int*)&val;
    int x = *px;
    return (x - 1065353216) * 1.1920928955078125e-7f;
}

float random() {
    return static_cast<float>(std::rand()) / RAND_MAX;
}

float randomAngle() {
    return 2 * std::numbers::pi_v<float> * random();
}

static inline float randomNormal() {
	float u1 = 0.0f;
	float u2 = 0.0f;

	while (u1 == 0) u1 = random(); 
	u2 = random();
	
	return std::sqrt(-2.0 * std::log(u1)) * std::cos(2.0 * std::numbers::pi_v<float> * u2);
}

#endif
