#ifndef BUILT_IN_SHADERS_HPP
#define BUILT_IN_SHADERS_HPP

#include <algorithm>
#include <cmath>
#include <optional>

#include "../math/Vec3.hpp"
#include "../math/Vec4.hpp"

#include "FragmentShader.hpp"
#include "Rgba8.hpp"
#include "Texture2D.hpp"
#include "Vertex.hpp"
#include "VertexShader.hpp"
#include "RenderObject.hpp"
#include "Camera.hpp"
#include "Mipmap.hpp"

static inline float calculateDirectionalDiffuse(
    const Vec3 &normal,
    const Vec3 &lightDirection,
    const float lightIntensity
) {
    return lightIntensity * std::max(
        0.0f,
        -lightDirection.normalized().dot(normal.normalized())
    );
}

struct LitColorShader {
    struct NamedUniforms {
        bool  overrideColor = false;
        float lightIntensity = 1.0f;
        Vec3  ambientLight = Vec3(0.2f, 0.2f, 0.2f);
        Vec3  lightDirection = Vec3(0.0f, -1.0f, 0.0f);
        Vec3  lightColor = Vec3(1.0f, 1.0f, 1.0f);
        Vec4  colorOverride = Vec4(1.0f, 1.0f, 1.0f, 1.0f);
    };

    static ShaderUniforms makeUniformsGeneric(const NamedUniforms &u) {
        ShaderUniforms uniforms;

        uniforms.boolUniforms  = { u.overrideColor};
        uniforms.floatUniforms = { u.lightIntensity};
        uniforms.vec3Uniforms  = {&u.ambientLight,
                                  &u.lightDirection,
                                  &u.lightColor};
        uniforms.vec4Uniforms  = {&u.colorOverride};

        return uniforms;
    }

    static void setUniforms(RenderObject &object, const NamedUniforms &uniforms) {
        object.fragmentUniforms = makeUniformsGeneric(uniforms);
    }

    static FragmentOutput function(FragmentInput &input) {
        const bool  overrideColor   =  input.uniforms.boolUniforms [0];
        const float lightIntensity  =  input.uniforms.floatUniforms[0];
        const Vec3  &ambientLight   = *input.uniforms.vec3Uniforms [0];
        const Vec3  &lightDirection = *input.uniforms.vec3Uniforms [1];
        const Vec3  &lightColor     = *input.uniforms.vec3Uniforms [2];
        const Vec4  &colorOverride  = *input.uniforms.vec4Uniforms [0];
        float diffuse = calculateDirectionalDiffuse(
            input.fragmentData.normal,
            lightDirection,
            lightIntensity
        );
        Vec3 lighting =
            ambientLight +
            diffuse * lightColor;
        const Vec4 &color = overrideColor ? colorOverride : input.fragmentData.color;
        return FragmentOutput(
            Rgba8(
                Vec4(
                    color.x * std::clamp(lighting.x, 0.0f, 1.0f),
                    color.y * std::clamp(lighting.y, 0.0f, 1.0f),
                    color.z * std::clamp(lighting.z, 0.0f, 1.0f),
                    color.w
                )
            ),
            input.fragCoord.z
        );
    }

    static FragmentShader shader() {
        return FragmentShader(
            function,
            InterpolationType::Perspective,
            false,
            false,
            true,
            false,
            true
        );
    }

};

struct UnlitTextureShader {
    struct NamedUniforms {
        float scaleX = 1.0f;
        float scaleY = 1.0f;
        const Texture2D *texture = nullptr;
    };

    static ShaderUniforms makeUniformsGeneric(const NamedUniforms &u) {
        ShaderUniforms uniforms;

        uniforms.floatUniforms = {u.scaleX, u.scaleY};
        uniforms.texture2DUniforms = {u.texture};

        return uniforms;
    }

    static void setUniforms(RenderObject &object, const NamedUniforms &uniforms) {
        object.fragmentUniforms = makeUniformsGeneric(uniforms);
    }

    static FragmentOutput function(FragmentInput &input) {
        const float scaleX       = input.uniforms.floatUniforms[0];
        const float scaleY       = input.uniforms.floatUniforms[1];
        const Texture2D &texture = *input.uniforms.texture2DUniforms[0];

        return FragmentOutput(
            Rgba8(texture.sampleBilinear(mod1(input.fragmentData.texCoord.x * scaleX), mod1(input.fragmentData.texCoord.y * scaleY))),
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
            true,
            false
        );
    }
};

struct LitTextureShader {
    struct NamedUniforms {
        float lightIntensity = 1.0f;
        float scaleX = 1.0f;
        float scaleY = 1.0f;
        Vec3 ambientLight = Vec3(0.2f, 0.2f, 0.2f);
        Vec3 lightDirection = Vec3(0.0f, -1.0f, 0.0f);
        Vec3 lightColor = Vec3(1.0f, 1.0f, 1.0f);
        const Texture2D *texture = nullptr;
    };

    static ShaderUniforms makeUniformsGeneric(const NamedUniforms &u) {
        ShaderUniforms uniforms;

        uniforms.floatUniforms     = { u.lightIntensity,
                                       u.scaleX,
                                       u.scaleY};
        uniforms.vec3Uniforms      = {&u.ambientLight,
                                      &u.lightDirection,
                                      &u.lightColor};
        uniforms.texture2DUniforms = { u.texture};

        return uniforms;
    }

    static void setUniforms(RenderObject &object, const NamedUniforms &uniforms) {
        object.fragmentUniforms = makeUniformsGeneric(uniforms);
    }

    static FragmentOutput function(FragmentInput &input) {
        const float     lightIntensity =  input.uniforms.floatUniforms    [0];
        const float     scaleX         =  input.uniforms.floatUniforms    [1];
        const float     scaleY         =  input.uniforms.floatUniforms    [2];
        const Vec3      ambientLight   = *input.uniforms.vec3Uniforms     [0];
        const Vec3      lightDirection = *input.uniforms.vec3Uniforms     [1];
        const Vec3      lightColor     = *input.uniforms.vec3Uniforms     [2];
        const Texture2D &texture       = *input.uniforms.texture2DUniforms[0];
        float diffuse = calculateDirectionalDiffuse(
            input.fragmentData.normal,
            lightDirection,
            lightIntensity
        );
        Vec3 lighting =
            ambientLight +
            diffuse * lightColor;
        Vec4 tex =
            texture.sampleRaw(input.fragmentData.texCoord.x * scaleX, input.fragmentData.texCoord.y * scaleY).toVector();
        Vec4 final(
            tex.x * std::clamp(lighting.x, 0.0f, 1.0f),
            tex.y * std::clamp(lighting.y, 0.0f, 1.0f),
            tex.z * std::clamp(lighting.z, 0.0f, 1.0f),
            tex.w
        );
        return FragmentOutput(
            Rgba8(final),
            input.fragCoord.z
        );
    }

    static FragmentShader shader() {
        return FragmentShader(
            function,
            InterpolationType::Perspective,
            false,
            false,
            true,
            true,
            false
        );
    }
};

struct BlinnPhongColorShader {
    struct NamedUniforms {
        bool  overrideColor = false;
        float lightIntensity = 1.0f;
        float shininess = 32.0f;
        float specularStrength = 1.0f;
        Vec3 lightPosition = Vec3(0.0f, 3.0f, 2.0f);
        Vec3 lightColor = Vec3(1.0f, 1.0f, 1.0f);
        Vec3 ambientColor = Vec3(0.2f, 0.2f, 0.2f);
        Vec3 specColor = Vec3(1.0f, 1.0f, 1.0f);
        Vec3 cameraPosition;
        Vec4 colorOverride = Vec4(1.0f, 1.0f, 1.0f, 1.0f);
    };

    static ShaderUniforms makeUniformsGeneric(const NamedUniforms &u) {
        ShaderUniforms uniforms;

        uniforms.boolUniforms  = { u.overrideColor};
        uniforms.floatUniforms = { u.lightIntensity,
                                  u.shininess,
                                  u.specularStrength};
        uniforms.vec3Uniforms  = {&u.lightPosition,
                                  &u.lightColor,
                                  &u.ambientColor,
                                  &u.specColor,
                                  &u.cameraPosition};
        uniforms.vec4Uniforms  = {&u.colorOverride};

        return uniforms;
    }

    static void setUniforms(RenderObject &object, const NamedUniforms &uniforms) {
        object.fragmentUniforms = makeUniformsGeneric(uniforms);
    }

    static FragmentOutput function(FragmentInput &input) {
        const bool  overrideColor    =  input.uniforms.boolUniforms [0];
        const float lightIntensity   =  input.uniforms.floatUniforms[0];
        const float shininess        =  input.uniforms.floatUniforms[1];
        const float specularStrength =  input.uniforms.floatUniforms[2];
        const Vec3 lightPosition     = *input.uniforms.vec3Uniforms [0];
        const Vec3 lightColor        = *input.uniforms.vec3Uniforms [1];
        const Vec3 ambientColor      = *input.uniforms.vec3Uniforms [2];
        const Vec3 specColor         = *input.uniforms.vec3Uniforms [3];
        const Vec3 cameraPosition    = *input.uniforms.vec3Uniforms [4];
        const Vec4 &colorOverride    = *input.uniforms.vec4Uniforms[0];

        Vec3 normal = input.fragmentData.normal.normalized();
        Vec3 lightDir = lightPosition - input.fragmentData.worldPosition;
        float distanceSquared = lightDir.lengthSquared();
        float distance = std::sqrt(distanceSquared);
        lightDir = lightDir / distance;
        float diffuseIntensity =
            std::clamp(normal.dot(lightDir), 0.0f, 1.0f);
        Vec3 diffuse =
            diffuseIntensity *
            lightColor *
            lightIntensity /
            distanceSquared;
        Vec3 viewDir =
            (cameraPosition - input.fragmentData.worldPosition).normalized();
        Vec3 halfwayDir =
            (lightDir + viewDir).normalized();
        float specularIntensity =
            diffuseIntensity > 0.0f
                ? std::pow(
                    std::clamp(normal.dot(halfwayDir), 0.0f, 1.0f),
                    shininess
                )
                : 0.0f;
        Vec3 specular =
            specularIntensity *
            specColor *
            lightColor *
            lightIntensity *
            specularStrength /
            distanceSquared;
        Vec3 lighting =
            ambientColor + diffuse + specular;
        const Vec4 &color = overrideColor ? colorOverride : input.fragmentData.color;
        Vec4 final(
            std::clamp(color.x * lighting.x, 0.0f, 1.0f),
            std::clamp(color.y * lighting.y, 0.0f, 1.0f),
            std::clamp(color.z * lighting.z, 0.0f, 1.0f),
            color.w
        );
        return FragmentOutput(
            Rgba8(final),
            input.fragCoord.z
        );
    }

    static FragmentShader shader() {
        return FragmentShader(
            function,
            InterpolationType::Perspective,
            false,
            true,
            true,
            false,
            true
        );
    }
};

static inline float calculateMipLevel(
    const Vec4 &texCoordDerivative,
    const float scaleX,
    const float scaleY,
    const Texture2D &texture
) {
    const float dudx = texCoordDerivative.x * scaleX;
    const float dvdx = texCoordDerivative.y * scaleY;
    const float dudy = texCoordDerivative.z * scaleX;
    const float dvdy = texCoordDerivative.w * scaleY;
    const float width = static_cast<float>(texture.width());
    const float height = static_cast<float>(texture.height());

    const float footprint = std::max(
        std::hypot(dudx * width, dvdx * height),
        std::hypot(dudy * width, dvdy * height)
    );

    return footprint > 1.0f ? std::log2(footprint) : 0.0f;
}



struct UnlitMipmapShader {
    struct NamedUniforms {
        float scaleX = 1.0f;
        float scaleY = 1.0f;
        const Mipmap *mipmap = nullptr;
    };
    
    static ShaderUniforms makeUniformsGeneric(const NamedUniforms &u) {
        ShaderUniforms uniforms;
        
        uniforms.floatUniforms = {u.scaleX, u.scaleY};
        
        uniforms.texture2DUniforms.reserve(u.mipmap->levels.size());
        for (int i = 0; i < u.mipmap->levels.size(); i++) {
            uniforms.texture2DUniforms.push_back(&u.mipmap->levels[i]);
        }
        
        return uniforms;
    }
    
    static void setUniforms(RenderObject &object, const NamedUniforms &uniforms) {
        object.fragmentUniforms = makeUniformsGeneric(uniforms);
    }
    
    static FragmentOutput function(FragmentInput &input) {
        const float scaleX       = input.uniforms.floatUniforms[0];
        const float scaleY       = input.uniforms.floatUniforms[1];
        const Texture2D &texture = *input.uniforms.texture2DUniforms[0];
        
        float mipLevel = calculateMipLevel(
            input.fragmentData.texCoordDerivative,
            scaleX,
            scaleY,
            texture
        );
        
        float mipLevelClamped = std::clamp(
            mipLevel,
            0.0f,
            static_cast<float>(input.uniforms.texture2DUniforms.size() - 1)
        );
        
        std::size_t level0 = static_cast<std::size_t>(std::floor(mipLevelClamped));
        std::size_t level1 = std::min(
            level0 + 1,
            input.uniforms.texture2DUniforms.size() - 1
        );
        
        float t = mipLevelClamped - static_cast<float>(level0);
        
        Vec4 color0 = input.uniforms.texture2DUniforms[level0]->sampleBilinear(
            mod1(input.fragmentData.texCoord.x * scaleX),
            mod1(input.fragmentData.texCoord.y * scaleY)
        ).toVector();
        
        if (level0 == level1) {
            return FragmentOutput(
                Rgba8(color0),
                input.fragCoord.z
            );
        }
        
        Vec4 color1 = input.uniforms.texture2DUniforms[level1]->sampleBilinear(
            mod1(input.fragmentData.texCoord.x * scaleX),
            mod1(input.fragmentData.texCoord.y * scaleY)
        ).toVector();
        
        return FragmentOutput(
            Rgba8(lerp(color0, color1, t)),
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
            true,
            false,
            true
        );
    }
};


struct LitMipmapShader {
    struct NamedUniforms {
        float lightIntensity = 1.0f;
        float scaleX = 1.0f;
        float scaleY = 1.0f;
        Vec3 ambientLight = Vec3(0.2f, 0.2f, 0.2f);
        Vec3 lightDirection = Vec3(0.0f, -1.0f, 0.0f);
        Vec3 lightColor = Vec3(1.0f, 1.0f, 1.0f);
        const Mipmap *mipmap = nullptr;
    };

    static ShaderUniforms makeUniformsGeneric(const NamedUniforms &u) {
        ShaderUniforms uniforms;

        uniforms.floatUniforms = {
            u.lightIntensity, u.scaleX, u.scaleY
        };
        uniforms.vec3Uniforms = {
            &u.ambientLight, &u.lightDirection, &u.lightColor
        };

        uniforms.texture2DUniforms.reserve(u.mipmap->levels.size());
        for (std::size_t i = 0; i < u.mipmap->levels.size(); i++) {
            uniforms.texture2DUniforms.push_back(&u.mipmap->levels[i]);
        }

        return uniforms;
    }

    static void setUniforms(RenderObject &object, const NamedUniforms &uniforms) {
        object.fragmentUniforms = makeUniformsGeneric(uniforms);
    }

    static FragmentOutput function(FragmentInput &input) {
        const float lightIntensity = input.uniforms.floatUniforms[0];
        const float scaleX = input.uniforms.floatUniforms[1];
        const float scaleY = input.uniforms.floatUniforms[2];

        const Vec3 &ambientLight = *input.uniforms.vec3Uniforms[0];
        const Vec3 &lightDirection = *input.uniforms.vec3Uniforms[1];
        const Vec3 &lightColor = *input.uniforms.vec3Uniforms[2];

        const Texture2D &texture = *input.uniforms.texture2DUniforms[0];

        float diffuse = calculateDirectionalDiffuse(
            input.fragmentData.normal,
            lightDirection,
            lightIntensity
        );

        Vec3 lighting = ambientLight + diffuse * lightColor;

        float mipLevel = calculateMipLevel(
            input.fragmentData.texCoordDerivative,
            scaleX,
            scaleY,
            texture
        );

        const std::size_t lastLevel =
            input.uniforms.texture2DUniforms.size() - 1;

        float mipLevelClamped = std::clamp(
            mipLevel,
            0.0f,
            static_cast<float>(lastLevel)
        );

        std::size_t level0 =
            static_cast<std::size_t>(std::floor(mipLevelClamped));

        std::size_t level1 = std::min(level0 + 1, lastLevel);

        float t = mipLevelClamped - static_cast<float>(level0);

        float u = mod1(input.fragmentData.texCoord.x * scaleX);
        float v = mod1(input.fragmentData.texCoord.y * scaleY);

        Vec4 color0 = input.uniforms.texture2DUniforms[level0]
            ->sampleBilinear(u, v).toVector();

        Vec4 color = color0;

        if (level0 != level1) {
            Vec4 color1 = input.uniforms.texture2DUniforms[level1]
                ->sampleBilinear(u, v).toVector();

            color = lerp(color0, color1, t);
        }

        Vec4 final(
            color.x * std::clamp(lighting.x, 0.0f, 1.0f),
            color.y * std::clamp(lighting.y, 0.0f, 1.0f),
            color.z * std::clamp(lighting.z, 0.0f, 1.0f),
            color.w
        );

        return FragmentOutput(
            Rgba8(final),
            input.fragCoord.z
        );
    }

    static FragmentShader shader() {
        return FragmentShader(
            function,
            InterpolationType::Perspective,
            false,
            false,
            true,
            true,
            false,
            true
        );
    }
};

#endif