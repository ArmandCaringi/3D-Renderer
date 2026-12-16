#ifndef TRIANGLE_HPP
#define TRIANGLE_HPP

#include <cassert>

#include "../misc/Logging.hpp"

template <typename T>
struct Triangle {
    T a;
    T b;
    T c;

    Triangle(const T &A, const T &B, const T &C)
        : a(A), b(B), c(C) {}

    bool operator==(const Triangle<T> &other) const {
        return a == other.a
        	&& b == other.b
            && c == other.c;
    }

    T vertex(const unsigned char id) const {
        switch (id) {
            case (0): return a;
            case (1): return b;
            case (2): return c;
            default:
                Logging::fatal(false, "Triangle bad vertex");
                assert(false);
                return T();
        }
    }
};

#endif
