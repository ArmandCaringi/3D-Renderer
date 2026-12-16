#ifndef RGBA8_HPP
#define RGBA8_HPP

#include <cstdint>

#include "../math/Vec4.hpp"

struct Rgba8 {
    std::uint8_t r;
    std::uint8_t g;
    std::uint8_t b;
    std::uint8_t a;

    Rgba8() : r(0), g(0), b(0), a(0) {}

    Rgba8(
        const std::uint8_t red,
        const std::uint8_t green,
        const std::uint8_t blue,
        const std::uint8_t alpha
    ) : r(red), g(green), b(blue), a(alpha) {}

    Rgba8(
        const Vec4 &v
    ) : r(static_cast<uint8_t>(std::roundf(v.x * 255.0))), g(static_cast<uint8_t>(std::roundf(v.y * 255.0))), b(static_cast<uint8_t>(std::roundf(v.z * 255.0))), a(static_cast<uint8_t>(std::roundf(v.w * 255.0))) {}

    Vec4 toVector() const {
        return Vec4(
            r / 255.0, g / 255.0, b / 255.0, a / 255.0
        );
    }

    inline Rgba8 operator+(const Rgba8 &other) const {
        return Rgba8(
            r + other.r,
            g + other.g,
            b + other.b,
            a + other.a
        );
    }

    inline Rgba8 operator-(const Rgba8 &other) const {
        return Rgba8(
            r - other.r,
            g - other.g,
            b - other.b,
            a - other.a
        );
    }

    inline Rgba8 operator*(const float other) const {
        return Rgba8(
            r * other,
            g * other,
            b * other,
            a * other
        );
    }

};

inline Rgba8 operator*(const float a, const Rgba8 color) {
    return Rgba8(
        color.r * a,
        color.g * a,
        color.b * a,
        color.a * a
    );
}

inline Rgba8 lerp(const Rgba8 &a, const Rgba8 &b, const float t) {
    return Rgba8(
        lerp(a.r, b.r, t),
        lerp(a.g, b.g, t),
        lerp(a.b, b.b, t),
        lerp(a.a, b.a, t)
    );
}

#endif
