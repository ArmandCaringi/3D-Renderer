#ifndef MATERIAL_HPP
#define MATERIAL_HPP

#include "Depth.hpp"
#include "VertexShader.hpp"
#include "FragmentShader.hpp"
#include "Cull.hpp"

struct Material {
    VertexShader vertexShader;
    FragmentShader fragmentShader;
    DepthState depthState;
    CullMode cullMode;
    unsigned char provokingId;

    Material(
        const VertexShader &vS,
        const FragmentShader &fS,
        const CullMode cM = CullMode::Back,
        const DepthState &dS = DepthState(),
        const unsigned char pI = 0
    ) :
        vertexShader(vS),
        fragmentShader(fS),
        depthState(dS),
        cullMode(cM),
        provokingId(pI)
    {}
};

#endif
