
#ifndef RENDER_OBJECT_HPP
#define RENDER_OBJECT_HPP

#include "Mesh.hpp"
#include "Material.hpp"
#include "Transform.hpp"
#include "Camera.hpp"

struct RenderObject;

struct StandardVertexShader { // this is a built-in shader, but you get it without including BuiltInShaders because it is so common
    struct NamedUniforms {
        Mat4 model;
        Mat4 normalMatrix;
        Mat4 modelViewProjection;
    };

    static ShaderUniforms makeUniformsGeneric(const NamedUniforms &u) {
        ShaderUniforms uniforms;

        uniforms.mat4Uniforms = {&u.model,
                                 &u.normalMatrix,
                                 &u.modelViewProjection};

        return uniforms;
    }

    static void setUniforms(RenderObject &object, const NamedUniforms &uniforms);

    static NamedUniforms constructUniforms(RenderObject &object, const Camera &camera, const Mat4 *viewIn = nullptr);

    static VertexOut function(const VertexIn &vertex, const ShaderUniforms &uniforms) {
        const Mat4 &model = *uniforms.mat4Uniforms[0];
        const Mat4 &normalMatrix = *uniforms.mat4Uniforms[1];
        const Mat4 &modelViewProjection = *uniforms.mat4Uniforms[2];

        const Vec4 localPosition(
            vertex.position.x,
            vertex.position.y,
            vertex.position.z,
            1.0
        );
        const Vec4 localNormal(
            vertex.normal.x,
            vertex.normal.y,
            vertex.normal.z,
            0.0
        );
        const Vec4 worldPosition4 =
            model * localPosition;
        const Vec4 worldNormal4 =
            normalMatrix * localNormal;
        const Vec4 clipPosition =
            modelViewProjection * localPosition;
        return VertexOut(
            clipPosition,
            Vec3(
                worldPosition4.x,
                worldPosition4.y,
                worldPosition4.z
            ),
            Vec3(
                worldNormal4.x,
                worldNormal4.y,
                worldNormal4.z
            ).normalized(),
            vertex.texCoord,
            vertex.color
        );
    }

    static VertexShader shader() {
        return VertexShader(function);
    }
};

using SVS = StandardVertexShader;

struct UnlitColorShader { // this is a built-in shader, but you get it without including BuiltInShaders because it is default
    struct NamedUniforms {
        bool overrideColor = false;
        Vec4 colorOverride = Vec4(1.0f, 1.0f, 1.0f, 1.0f);
    };

    static ShaderUniforms makeUniformsGeneric(const NamedUniforms &u) {
        ShaderUniforms uniforms;

        uniforms.boolUniforms = {u.overrideColor};
        uniforms.vec4Uniforms = {&u.colorOverride};

        return uniforms;
    }

    static void setUniforms(RenderObject &object, const NamedUniforms &uniforms);

    static FragmentOutput function(FragmentInput &input) {
        const bool overrideColor  = input.uniforms.boolUniforms[0];
        const Vec4 &colorOverride = *input.uniforms.vec4Uniforms[0];

        const Vec4 &color = overrideColor ? colorOverride : input.fragmentData.color;
        return FragmentOutput(
            Rgba8(color),
            input.fragCoord.z
        );
    }

    static FragmentShader shader() {
        return FragmentShader(
            function,
            InterpolationType::Perspective,
            false,
            false,
            false,
            false,
            true
        );
    }
};

struct RenderObject {
    Mesh mesh;
    Material material;
    Transform transform;
    ShaderUniforms vertexUniforms;
    ShaderUniforms fragmentUniforms;

    RenderObject(
        const Mesh &msh = Mesh({}, {}),
        const Material &mat = Material(
            SVS::shader(),
            UnlitColorShader::shader()
        ),
        const Transform &t = Transform(),
        const ShaderUniforms &vU = ShaderUniforms(),
        const ShaderUniforms &fU = ShaderUniforms()
    ) : mesh(msh), material(mat), transform(t), vertexUniforms(vU), fragmentUniforms(fU) {}
};

inline void StandardVertexShader::setUniforms(
    RenderObject &object,
    const NamedUniforms &uniforms
) {
    object.vertexUniforms = makeUniformsGeneric(uniforms);
}

inline StandardVertexShader::NamedUniforms
StandardVertexShader::constructUniforms(
    RenderObject &object,
    const Camera &camera,
    const Mat4 *viewIn
) {
    const Mat4 &view = viewIn == nullptr ? camera.view() : *viewIn;

    NamedUniforms uniforms;
    uniforms.model = object.transform.model();
    uniforms.normalMatrix = uniforms.model.inverse().transposed();
    uniforms.modelViewProjection = camera.projection * view * uniforms.model;

    return uniforms;
}

inline void UnlitColorShader::setUniforms(
    RenderObject &object,
    const NamedUniforms &uniforms
) {
    object.fragmentUniforms = makeUniformsGeneric(uniforms);
}

inline float signedBoundingDistance(const RenderObject &a, const RenderObject &b) {
    return (a.transform.position - b.transform.position).length() - a.mesh.radius * a.transform.scale.max() - b.mesh.radius * b.transform.scale.max();
}

inline bool approximateCollision(const RenderObject &a, const RenderObject &b) {
    return lessOrClose((a.transform.position - b.transform.position).length(), a.mesh.radius * a.transform.scale.max() + b.mesh.radius * b.transform.scale.max());
}

#endif
