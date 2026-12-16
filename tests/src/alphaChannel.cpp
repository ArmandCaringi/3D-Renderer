#include "../../src/rendering/MeshFactory.hpp"
#include "../../src/rendering/BuiltInShaders.hpp"
#include "../../src/rendering/Scene.hpp"
#include "../../src/platform/Window.hpp"
#include "../../src/io/ImportOBJ.hpp"

#include <numbers>

// This test exists to show the alpha channel capacity

struct GlassyShader {
    struct NamedUniforms {
        Vec3 lightPosition;
        Vec3 cameraPosition;
        float threshold;
    };

    static ShaderUniforms makeUniformsGeneric(const NamedUniforms &u) {
        ShaderUniforms uniforms;
        uniforms.vec3Uniforms.push_back(&u.lightPosition);
        uniforms.vec3Uniforms.push_back(&u.cameraPosition);
        uniforms.floatUniforms.push_back(u.threshold);
        return uniforms;
    }

    static void setUniforms(RenderObject &object, const NamedUniforms &uniforms) {
        object.fragmentUniforms = makeUniformsGeneric(uniforms);
    }

    static FragmentOutput function(FragmentInput &input) {
        const Vec3 lightPosition = *input.uniforms.vec3Uniforms[0];
        const Vec3 cameraPosition = *input.uniforms.vec3Uniforms[1];
        const float threshold = input.uniforms.floatUniforms[0];
        const Vec3 normal = input.fragmentData.normal;
        const Vec2 uv = input.fragmentData.texCoord;
        const Vec3 position = input.fragmentData.worldPosition;

        Vec4 outColor(1.0f, 1.0f, 1.0f, 0.0f);

        const Vec3 n = normal.normalized();
        const Vec3 incident = (position - cameraPosition).normalized();
        const Vec3 toLight = (lightPosition - position).normalized();
        const Vec3 reflected = incident.reflect(n).normalized();

        const float alignment = std::clamp(reflected.dot(toLight), 0.0f, 1.0f);
        const float highlight = std::clamp(
            (alignment - threshold) / (1.0f - threshold),
            0.0f,
            1.0f
        );
        outColor.w = lerp(0.1f, 1.0f, highlight);

        return FragmentOutput(
            Rgba8(outColor),
            input.fragCoord.z
        );
    }

    static FragmentShader shader() {
        return FragmentShader(
            function,
            InterpolationType::Perspective,
            false, // modifiesDepth
            true, // usesWorldPosition
            true,  // usesNormal
            true, // usesTexCoord
            false, // usesColor
            false  // usesDerivatives
        );
    }
};

int main() {
    constexpr int width = 1024;
    constexpr int height = 1024;

    Scene scene(width, height);
    Window window(width, height, "Test alpha");

    Camera camera;
    const Mat4 view = camera.view();

    Mesh cube = makeCube(1.0f, Vec4(1.0f, 0.0f, 0.0f, 1.0f)); // The cube is intended to show how the alpha channel only contains nodes from in front of the closest opaque object
    RenderObject cubeRender(
        cube,
        Material(
            StandardVertexShader::shader(),
            LitColorShader::shader()
        ),
        Transform(
            Vec3(0.0f, 0.0f, 2.0f),
            Quaternion::fromXYZ(0.25f * std::numbers::pi_v<float>, 0.0f, 0.0f)
        )
    );

    StandardVertexShader::NamedUniforms cubeVertUniforms;
    cubeVertUniforms = StandardVertexShader::constructUniforms(cubeRender, camera, &view);
    StandardVertexShader::setUniforms(cubeRender, cubeVertUniforms);

    LitColorShader::NamedUniforms cubeFragUniforms;
    cubeFragUniforms.overrideColor = false;
    cubeFragUniforms.ambientLight = 0.2f * Vec3::ones();
    cubeFragUniforms.lightColor = Vec3::ones();
    cubeFragUniforms.lightDirection = -Vec3::yAxis();
    cubeFragUniforms.lightIntensity = 0.6f;
    LitColorShader::setUniforms(cubeRender, cubeFragUniforms);

    scene.addObject(cubeRender);
    
    Mesh mesh = importObj("assets/models/suzanne.obj", true);
    RenderObject glassRender(
        mesh,
        Material(
            StandardVertexShader::shader(),
            GlassyShader::shader(),
            CullMode::None
        ),
        Transform(
            Vec3(0.0f, 0.0f, 2.0f)
        )
    );
    StandardVertexShader::setUniforms(glassRender, StandardVertexShader::constructUniforms(glassRender, camera));
    GlassyShader::NamedUniforms glassUniforms;
    glassUniforms.lightPosition = glassRender.transform.position + 10.0f * Vec3::yAxis();
    glassUniforms.threshold = 0.5f;
    GlassyShader::setUniforms(glassRender, glassUniforms);
    
    scene.addObject(glassRender);
    
    StandardVertexShader::NamedUniforms vertUniforms;

    while (window.isOpen()) {
        const float deltaTime = scene.deltaTime();
        window.pollEvents();

        const Mat4 view = camera.view();

        glassUniforms.cameraPosition = camera.transform.position;
        GlassyShader::setUniforms(glassRender, glassUniforms);

        glassRender.transform.rotation = glassRender.transform.rotation * Quaternion::fromAxisAngle(Vec3::xAxis(), deltaTime);
        vertUniforms = StandardVertexShader::constructUniforms(glassRender, camera, &view);
        StandardVertexShader::setUniforms(glassRender, vertUniforms);

        scene.frameBuffer.clearAlpha();
        scene.frameBuffer.clearDepth();
        scene.frameBuffer.clearColor();

        scene.render(camera);
        window.present(scene.frameBuffer);
    }
}