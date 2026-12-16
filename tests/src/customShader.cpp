#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <numbers>

#include "../../src/rendering/MeshFactory.hpp"
#include "../../src/rendering/ShaderUniforms.hpp"
#include "../../src/rendering/RenderObject.hpp"
#include "../../src/rendering/BuiltInShaders.hpp"
#include "../../src/rendering/Scene.hpp"
#include "../../src/platform/Window.hpp"

// This test exists to show the engine's capacity to create highly-specific custom shaders

static std::uint32_t hash(std::uint32_t x) {
    x ^= x >> 16;
    x *= 0x7feb352du;
    x ^= x >> 15;
    x *= 0x846ca68bu;
    x ^= x >> 16;
    return x;
}

static float gradientDot(
    const std::size_t side,
    const int ix,
    const int iy,
    const float x,
    const float y
) {
    const std::uint32_t seed =
        static_cast<std::uint32_t>(side) * 0x9e3779b9u
        ^ static_cast<std::uint32_t>(ix) * 0x85ebca6bu
        ^ static_cast<std::uint32_t>(iy) * 0xc2b2ae35u;

    const std::uint32_t direction = hash(seed) & 7u;
    constexpr float diagonal = 0.70710678f;

    float gx;
    float gy;

    switch (direction) {
        case 0: gx =  1.0f; gy =  0.0f; break;
        case 1: gx = -1.0f; gy =  0.0f; break;
        case 2: gx =  0.0f; gy =  1.0f; break;
        case 3: gx =  0.0f; gy = -1.0f; break;
        case 4: gx =  diagonal; gy =  diagonal; break;
        case 5: gx = -diagonal; gy =  diagonal; break;
        case 6: gx =  diagonal; gy = -diagonal; break;
        default: gx = -diagonal; gy = -diagonal; break;
    }

    return gx * (x - static_cast<float>(ix))
         + gy * (y - static_cast<float>(iy));
}

static float fade(const float t) {
    return t * t * t * (t * (t * 6.0f - 15.0f) + 10.0f);
}

static float perlinNoise(
    const std::size_t side,
    const float u,
    const float v,
    const int cellsPerAxis = 8
) {
    const float x = u * cellsPerAxis;
    const float y = v * cellsPerAxis;

    const int x0 = static_cast<int>(std::floor(x));
    const int y0 = static_cast<int>(std::floor(y));
    const int x1 = x0 + 1;
    const int y1 = y0 + 1;

    const float n00 = gradientDot(side, x0, y0, x, y);
    const float n10 = gradientDot(side, x1, y0, x, y);
    const float n01 = gradientDot(side, x0, y1, x, y);
    const float n11 = gradientDot(side, x1, y1, x, y);

    const float tx = fade(x - x0);
    const float ty = fade(y - y0);

    const float lower = lerp(n00, n10, tx);
    const float upper = lerp(n01, n11, tx);
    const float noise = lerp(lower, upper, ty);

    return std::clamp(0.5f + noise * 0.70710678f, 0.0f, 1.0f);
}

struct OrigamiShader {
    struct NamedUniforms {
        std::array<Vec4, 6> colors = {
            Vec4(0.043137, 0.368627, 0.458824, 1.0f),
            Vec4(0.192157, 0.105882, 0.219608, 1.0f),
            Vec4(0.415686, 0.568627, 0.611765, 1.0f),
            Vec4(0.811765, 0.439216, 0.482353, 1.0f),
            Vec4(0.086275, 0.101961, 0.200000, 1.0f),
            Vec4(0.474510, 0.349020, 0.490196, 1.0f)
        };
        Mat4 model;
        float bumpStrength = 0.08f;
        float bumpFrequency = 80.0f;
    };

    static ShaderUniforms makeUniformsGeneric(const NamedUniforms &u) {
        ShaderUniforms uniforms;
        for (const Vec4 &color : u.colors) {
            uniforms.vec4Uniforms.push_back(&color);
        }
        uniforms.mat4Uniforms.push_back(&u.model);
        uniforms.floatUniforms = {
            u.bumpStrength,
            u.bumpFrequency
        };
        return uniforms;
    }

    static void setUniforms(RenderObject &object, const NamedUniforms &uniforms) {
        object.fragmentUniforms = makeUniformsGeneric(uniforms);
    }

    static FragmentOutput function(FragmentInput &input) { // The function depends on makeCube ordering the faces in a particular way
        const Vec3 worldNormal = input.fragmentData.normal;
        const Mat4 &model = *input.uniforms.mat4Uniforms[0];
        const std::vector<const Vec4 *> &colors = input.uniforms.vec4Uniforms;
        const float bumpStrength = input.uniforms.floatUniforms[0];
        const int bumpFrequency = std::max(
            1,
            static_cast<int>(input.uniforms.floatUniforms[1])
        );

        const Vec3 objectNormal =
            (model.transposed() * Vec4(worldNormal, 0.0f)).xyz().normalized();

        std::size_t side;
        if (std::abs(objectNormal.x) >= std::abs(objectNormal.y) &&
            std::abs(objectNormal.x) >= std::abs(objectNormal.z)) {
            side = objectNormal.x >= 0.0f ? 4 : 5; // +X / -X
        } else if (std::abs(objectNormal.y) >= std::abs(objectNormal.z)) {
            side = objectNormal.y >= 0.0f ? 2 : 3; // +Y / -Y
        } else {
            side = objectNormal.z >= 0.0f ? 0 : 1; // +Z / -Z
        }

        Vec4 thisColor = Vec4(input.fragmentData.texCoord, static_cast<float>(side)/6.0f, 1.0f);

        Vec4 bottomColor;
        Vec4 middleColor;
        Vec4 topColor;

        bool swap = false;

        float u = input.fragmentData.texCoord.x;
        float v = input.fragmentData.texCoord.y;

        switch (side) {
            case (0):
                middleColor = *colors[0];
                bottomColor = *colors[1];
                topColor = *colors[2];
                break;
            case (1):
                middleColor = *colors[3];
                bottomColor = *colors[1];
                topColor = *colors[2];
                break;
            case (2):
                middleColor = *colors[1];
                bottomColor = *colors[5];
                topColor = *colors[4];
                swap = true;
                break;
            case (3):
                middleColor = *colors[2];
                bottomColor = *colors[5];
                topColor = *colors[4];
                swap = true;
                break;
            case (4):
                middleColor = *colors[5];
                bottomColor = *colors[3];
                topColor = *colors[0];
                swap = true;
                break;
            case (5):
                middleColor = *colors[4];
                bottomColor = *colors[0];
                topColor = *colors[3];
                swap = true;
                break;
            default:
                Logging::warn("Origami shader reaching default case");
                middleColor = bottomColor = Vec4(1.0f, 1.0f, 1.0f, 1.0f);
                bottomColor = Vec4(1.0f, 1.0f, 1.0f, 1.0f);
                topColor = bottomColor = Vec4(1.0f, 1.0f, 1.0f, 1.0f);
                break;
        }

        if (swap) std::swap(u, v);

        const float shadowWidth = 0.02f;
        const float shadowStrength = 0.2f;
        constexpr float inverseSqrt2 = 0.70710678f;

        const auto shadowFactor = [shadowWidth, shadowStrength](float distance) { // a shadow faking depth of layers
            const float t = std::clamp(distance / shadowWidth, 0.0f, 1.0f);
            const float fade = t * t * (3.0f - 2.0f * t);
            return 1.0f - shadowStrength * (1.0f - fade);
        };

        if (!swap) {
            u = 1.0f - u;
        }

        if (u < v) {
            if (u + v < 1.0f) {
                thisColor = middleColor
                    * shadowFactor((v - u) * inverseSqrt2);
            } else {
                thisColor = bottomColor
                    * shadowFactor((u + v - 1.0f) * inverseSqrt2);
            }
        } else if (u + v > 1.0f) {
            thisColor = middleColor
                * shadowFactor((u - v) * inverseSqrt2);
        } else {
            thisColor = topColor
                * shadowFactor((1.0f - u - v) * inverseSqrt2);
        }

        Vec3 tangent;
        Vec3 bitangent;
        switch (side) {
            case 0:
                tangent = Vec3(-1.0f, 0.0f, 0.0f);
                bitangent = Vec3(0.0f, 1.0f, 0.0f);
                break;
            case 1:
                tangent = Vec3(1.0f, 0.0f, 0.0f);
                bitangent = Vec3(0.0f, 1.0f, 0.0f);
                break;
            case 2:
                tangent = Vec3(0.0f, 0.0f, -1.0f);
                bitangent = Vec3(1.0f, 0.0f, 0.0f);
                break;
            case 3:
                tangent = Vec3(0.0f, 0.0f, 1.0f);
                bitangent = Vec3(1.0f, 0.0f, 0.0f);
                break;
            case 4:
                tangent = Vec3(0.0f, 1.0f, 0.0f);
                bitangent = Vec3(0.0f, 0.0f, -1.0f);
                break;
            default:
                tangent = Vec3(0.0f, 1.0f, 0.0f);
                bitangent = Vec3(0.0f, 0.0f, 1.0f);
                break;
        }

        const float sampleStep = 0.5f / bumpFrequency;
        const float bumpU =
            (perlinNoise(side, u + sampleStep, v, bumpFrequency)
            - perlinNoise(side, u - sampleStep, v, bumpFrequency))
            / (2.0f * sampleStep * bumpFrequency);
        const float bumpV =
            (perlinNoise(side, u, v + sampleStep, bumpFrequency)
            - perlinNoise(side, u, v - sampleStep, bumpFrequency))
            / (2.0f * sampleStep * bumpFrequency);

        const Vec3 bumpedObjectNormal =
            (objectNormal - bumpStrength * (bumpU * tangent + bumpV * bitangent))
            .normalized();
        const Vec3 bumpedNormal =
            (model.inverse().transposed() * Vec4(bumpedObjectNormal, 0.0f))
            .xyz()
            .normalized();

        float ambient = 3.0f;
        thisColor = thisColor * std::max(0.0f, bumpedNormal.dot(Vec3::yAxis()) + ambient) / (1.0f + ambient); // lighting

        return FragmentOutput(
            Rgba8(Vec4(thisColor.xyz(), 1.0f)),
            input.fragCoord.z
        );
    }

    static FragmentShader shader() {
        return FragmentShader(
            function,
            InterpolationType::Perspective,
            false, // modifiesDepth
            false, // usesWorldPosition
            true,  // usesNormal
            true, // usesTexCoord
            false, // usesColor
            false  // usesDerivatives
        );
    }
};

int main() {
    Logging::enableLogging();
    // Make cube
    const float cubeSize = 3.0f;
    const float cubeScaleMin = 0.96f; // this is in the range 0 - 1;
    const float clickShrink = 0.05f;
    const float cubeGrowRate = 0.5f;
    float cubeScale = 1.0f;
    Mesh cubeMesh = makeCube(cubeSize);
    RenderObject cubeRenderObj(
        cubeMesh,
        Material(
            StandardVertexShader::shader(),
            OrigamiShader::shader()
        ),
        Vec3(0.0f, 0.0f, 1.5f * cubeSize)
    );

    StandardVertexShader::NamedUniforms cubevertexUniforms;

    OrigamiShader::NamedUniforms origamiUniforms;
    OrigamiShader::setUniforms(cubeRenderObj, origamiUniforms);

    const int width = 1800;
    const int height = 1800;
    Scene scene(width, height);
    Window window(width, height, "Custom Shader");
    scene.addObject(cubeRenderObj);

    Camera camera;

    Vec3 rotateAxis = Vec3::yAxis();
    float rotateAmount = 0.0f;

    window.setWindowRelativeMouseMode(true);

    while (window.isOpen()) {
        const float deltaTime = scene.deltaTime();

        Window::Event event;
        while (Window::PollEvent(&event)) {
            if (event.type == Window::EventType::QUIT) window.close();
            else if (event.type == Window::EventType::KEY_DOWN) {
                if (event.key.key == Window::Key::ESCAPE) window.close(); 
                if (event.key.key == Window::Key::TAB) window.setWindowRelativeMouseMode(!window.getWindowRelativeMouseMode()); // toggle mouse lock
            }
            
            if (event.type == Window::EventType::MOUSE_MOTION && window.getWindowRelativeMouseMode()) {
                float dx = event.motion.xrel;
                float dy = event.motion.yrel;

                rotateAxis = Vec3(dy, dx, 0).normalized();
                float length = Vec2(dx, dy).length();
                if (length < 1.8f) {
                    rotateAmount = 0;
                }
                else rotateAmount = Vec2(dx, dy).length() * 200.0f / static_cast<float>(std::max(width, height));
            }

            if (event.type == Window::EventType::MOUSE_BUTTON_DOWN && window.getWindowRelativeMouseMode()) {
                cubeScale = fmax(cubeScale - clickShrink, cubeScaleMin);
            }
        }

        // grow cube back to full size after time
        cubeScale = fmin(1.0f, cubeScale + cubeGrowRate * deltaTime);
        cubeRenderObj.transform.scale = cubeScale * Vec3::ones();


        Mat4 view = camera.view();

        cubeRenderObj.transform.rotation = cubeRenderObj.transform.rotation * Quaternion::fromAxisAngle(rotateAxis, rotateAmount * deltaTime);

        
        cubevertexUniforms = StandardVertexShader::constructUniforms(cubeRenderObj, camera, &view);
        StandardVertexShader::setUniforms(cubeRenderObj, cubevertexUniforms);

        origamiUniforms.model = cubeRenderObj.transform.model();
        OrigamiShader::setUniforms(cubeRenderObj, origamiUniforms);

        scene.frameBuffer.drawSky(
            camera,
            Vec4(0.4f * Vec3::ones(), 1.0f),
            Vec4(0.6f * Vec3::ones(), 1.0f)
        );
        scene.frameBuffer.clearDepth();
        scene.render(camera);
        window.present(scene.frameBuffer);
    }

}