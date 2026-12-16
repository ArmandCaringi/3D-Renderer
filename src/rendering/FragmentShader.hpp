#ifndef FRAGMENT_SHADER_HPP
#define FRAGMENT_SHADER_HPP

#include <cstddef>

#include "../math/Vec2.hpp"
#include "../math/Vec3.hpp"
#include "../math/Vec4.hpp"

#include "../rendering/Vertex.hpp"

#include "ShaderUniforms.hpp"

#include "Rgba8.hpp"

struct FragmentData {
    Vec3 worldPosition;
    Vec3 normal;
    Vec2 texCoord;
    Vec4 color;
    Vec4 texCoordDerivative;
};

struct FragmentInput {
    Vec4           fragCoord;
    bool           frontFacing;
    std::size_t    primitiveId;
    FragmentData   fragmentData;
    const ShaderUniforms &uniforms;

    FragmentInput (
        Vec4 fragmentCoordinate,
        bool isFrontFacing,
        const std::size_t primitive,
        const FragmentData fragment,
        const ShaderUniforms &shaderUniforms
    ) : fragCoord(fragmentCoordinate),
        frontFacing(isFrontFacing),
        primitiveId(primitive),
        fragmentData(fragment),
        uniforms(shaderUniforms) {}
};

struct FragmentOutput {
    Rgba8 color;
    float depth;
    
    FragmentOutput(const Rgba8 &fragmentColor, const float fragmentDepth)
        : color(fragmentColor), depth(fragmentDepth) {}
};

using FragmentFunction = FragmentOutput (*)(FragmentInput&);

struct FragmentShader {
    FragmentFunction function;
    VertexInterpolationTypes interpolationTypes;
    bool modifiesDepth;
    bool usesWorldPosition;
    bool usesNormal;
    bool usesTexCoord;
    bool usesColor;
    bool usesDerivatives;

    FragmentShader(
        const FragmentFunction &func,
        const VertexInterpolationTypes &types = VertexInterpolationTypes(),
        const bool mD = false,
        const bool uW = false,
        const bool uN = false,
        const bool uT = false,
        const bool uC = false,
        const bool uD = false
    )
        : function(func), interpolationTypes(types), modifiesDepth(mD), usesWorldPosition(uW), usesNormal(uN), usesTexCoord(uT), usesColor(uC), usesDerivatives(uD) {}

    FragmentOutput dispatch(FragmentInput input) const {
        return function(input);
    }
};


#endif
