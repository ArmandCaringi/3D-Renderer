#ifndef SHADER_UNIFORMS_HPP
#define SHADER_UNIFORMS_HPP

#include <vector>

#include "../math/Vec3.hpp"
#include "../math/Vec4.hpp"
#include "../math/Mat4.hpp"
#include "Texture2D.hpp"
#include "Transform.hpp"

struct ShaderUniforms {
    std::vector<bool >            boolUniforms;
    std::vector<float>            floatUniforms;
    std::vector<const Vec3*>      vec3Uniforms;
    std::vector<const Vec4*>      vec4Uniforms;
    std::vector<const Transform*> transformUniforms;
    std::vector<const Mat4*>      mat4Uniforms;
    std::vector<const Mat3*>      mat3Uniforms;
    std::vector<const Texture2D*> texture2DUniforms;
};

#endif