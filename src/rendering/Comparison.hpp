#ifndef COMPARISON_HPP
#define COMPARISON_HPP

#include "../math/MathUtils.hpp"

enum class Comparison : char {
	Equal,
    Less,
    Greater,
    LessEqual,
    GreaterEqual,
	NotEqual,
    Always,
    Never
};

inline bool compare(const float a, const float b, const Comparison c) {
    switch (c) {
        case Comparison::Equal: return a == b;
        case Comparison::Less: return a < b;
        case Comparison::Greater: return a > b;
        case Comparison::LessEqual: return a <= b;
        case Comparison::GreaterEqual: return a >= b;
        case Comparison::NotEqual: return a != b;
        case Comparison::Always: return true;
        case Comparison::Never: return false;
        default: return false;
    }
}

inline bool compareClose(const float a,
	const float b,
    const Comparison c,
    const float absoluteTolerance = 1e-9,
    const float relativeTolerance = 1e-9) {
    switch (c) {
        case Comparison::Equal: return isClose(a, b, absoluteTolerance, relativeTolerance);
        case Comparison::Less: return !greaterOrClose(a, b, absoluteTolerance, relativeTolerance);
        case Comparison::Greater: return !lessOrClose(a, b, absoluteTolerance, relativeTolerance);
        case Comparison::LessEqual: return lessOrClose(a, b, absoluteTolerance, relativeTolerance);
        case Comparison::GreaterEqual: return greaterOrClose(a, b, absoluteTolerance, relativeTolerance);
        case Comparison::NotEqual: return !isClose(a, b, absoluteTolerance, relativeTolerance);
        case Comparison::Always: return true;
        case Comparison::Never: return false;
        default: return false;
    }
}


#endif