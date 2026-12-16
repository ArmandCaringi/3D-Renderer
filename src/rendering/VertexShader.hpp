#ifndef VERTEX_SHADER_HPP
#define VERTEX_SHADER_HPP

#include "Vertex.hpp"
#include "ShaderUniforms.hpp"

using VertexFunction = VertexOut (*)(const VertexIn&, const ShaderUniforms&);

struct VertexShader {
    VertexFunction function;

    VertexShader(const VertexFunction &f) : function(f) {}

	VertexOut dispatch(const VertexIn &vertex, const ShaderUniforms &uniforms) const {
        return function(vertex, uniforms);
    }
};

#endif
