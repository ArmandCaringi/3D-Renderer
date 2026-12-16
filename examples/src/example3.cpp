#include "AllHeaders.hpp"


// For each shader (in the order they are defined), read its implementation and its example usage in main()

struct UVShader { // define shaders as classes
    static FragmentOutput function(FragmentInput &input) { // define the main shader function
        const Vec2 uv = input.fragmentData.texCoord; // get the UV coordinates from the input

        Vec4 color(uv.x, uv.y, 0.5f, 1.0f); // output the uv as the color
            // uv coordinates usually range from 0 to 1, so u controls red and v controls green

        return FragmentOutput( // return the color and the pixel's depth
            Rgba8(color),
            input.fragCoord.z
        );
    }

    static FragmentShader shader() {
        return FragmentShader(
            function,
            InterpolationType::Perspective, // specify how vertex data should be interpolated across each triangle
            false, // modifiesDepth; true if the shader changes the pixel's depth
            false, // usesWorldPosition; true if the shader needs the fragment's world position
            false, // usesNormal; true if the shader needs the interpolated surface normal
            true,  // usesTexCoord; true if the shader needs interpolated uv coordinates
            false, // usesColor; true if the shader needs interpolated vertex colors
            false  // usesDerivatives; true if the shader needs screen-space derivatives
        );
            // these flags tell the rasterizer which fragment attributes the shader needs
    }
};

struct LitShader {
    static FragmentOutput function(FragmentInput &input) {
        const Vec3 normal = input.fragmentData.normal;
            // normals are interpolated across the triangle and are not necessarily unit length

        constexpr float minLight = 0.2f;

        const float diffuse = std::clamp(normal.normalized().dot(Vec3::yAxis()), minLight, 1.0f);
            // use the normal's direction to determine brightness; the y-axis acts as the light direction
            // clamp the result to keep the surface from becoming completely dark

        Vec4 color = Vec4(Vec3::all(diffuse), 1.0f);

        return FragmentOutput(
            Rgba8(color),
            input.fragCoord.z
        );
    }

    static FragmentShader shader() {
        return FragmentShader(
            function,
            InterpolationType::Perspective,
            false,  // modifiesDepth
            false,  // usesWorldPosition
            true,   // usesNormal
            true,   // usesTexCoord
            false,  // usesColor
            false   // usesDerivatives
        );
    }
};

struct UniformedShader {
    struct NamedUniforms {
        Vec3  ambientLight = Vec3(0.2f, 0.2f, 0.2f);
        Vec3  lightDirection = Vec3(0.0f, -1.0f, 0.0f);
        Vec3  lightColor = Vec3(1.0f, 1.0f, 1.0f);
        float lightIntensity = 1.0f;
    };
        // named uniforms make shader parameters easier to work with than accessing them by index

    static ShaderUniforms makeUniformsGeneric(const NamedUniforms &u) {
        ShaderUniforms uniforms;

        uniforms.vec3Uniforms  = {&u.ambientLight, // store pointers to the vectors--not stored by value
                                  &u.lightDirection,
                                  &u.lightColor};

        uniforms.floatUniforms = { u.lightIntensity};

        return uniforms;
    }
        // convert the named uniforms into the generic format expected by the shader
        // the vectors are stored as pointers, so the original NamedUniforms must remain alive while in use

    static void setUniforms(RenderObject &object, const NamedUniforms &uniforms) {
        object.fragmentUniforms = makeUniformsGeneric(uniforms);
    }
        // assign the uniforms to the render object; this can be called again whenever they change

    static FragmentOutput function(FragmentInput &input) {
        const Vec3  &ambientLight   = *input.uniforms.vec3Uniforms [0];
        const Vec3  &lightDirection = *input.uniforms.vec3Uniforms [1];
        const Vec3  &lightColor     = *input.uniforms.vec3Uniforms [2];
        const float &lightIntensity =  input.uniforms.floatUniforms[0];
            // retrieve uniforms by their index in the generic uniform arrays

        float diffuse =
            lightIntensity *
            std::max(
                0.0f,
                -lightDirection.dot(input.fragmentData.normal.normalized())
            );
                // normalize the interpolated normal before taking the dot product
                // the negative sign makes a downward-pointing lightDirection illuminate upward-facing surfaces

        Vec3 lighting =
            ambientLight +
            diffuse * lightColor;
                // ambient light illuminates every surface; diffuse lighting depends on its orientation

        const Vec4 &color = input.fragmentData.color;
            // use the interpolated vertex color as the base color of the surface

        return FragmentOutput(
            Rgba8(
                Vec4(
                    std::clamp(color.x * lighting.x, 0.0f, 1.0f),
                    std::clamp(color.y * lighting.y, 0.0f, 1.0f),
                    std::clamp(color.z * lighting.z, 0.0f, 1.0f),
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
            false, // modifiesDepth
            false, // usesWorldPosition
            true,  // usesNormal
            false, // usesTexCoord
            true,  // usesColor
            false  // usesDerivatives
        );
    }

};

struct TexturedShader {
    struct NamedUniforms {
        Texture2D *texture = nullptr;
        float scaleX = 1.0f;
        float scaleY = 1.0f;
    };

    static ShaderUniforms makeUniformsGeneric(const NamedUniforms &u) {
        ShaderUniforms uniforms;

        uniforms.texture2DUniforms = {u.texture};
        uniforms.floatUniforms = {u.scaleX, u.scaleY};

        return uniforms;
    }

    static void setUniforms(RenderObject &object, const NamedUniforms &u) {
        object.fragmentUniforms = makeUniformsGeneric(u);
    }

    static FragmentOutput function(FragmentInput &input) {
        const Texture2D &texture = *input.uniforms.texture2DUniforms[0];
        const float scaleX = input.uniforms.floatUniforms[0];
        const float scaleY = input.uniforms.floatUniforms[1];
        
        const Vec2 uv = input.fragmentData.texCoord;
        
        return FragmentOutput(
            texture.sampleBilinear(uv.x * scaleX, uv.y * scaleY),
            input.fragmentData.worldPosition.z
        );
    }

    static FragmentShader shader() {
        return FragmentShader(
            function,
            InterpolationType::Perspective,
            false, // modifiesDepth
            false, // usesWorldPosition
            false, // usesNormal
            true,  // usesTexCoord
            false, // usesColor
            false  // usesDerivatives
        );
    }
};

int main() {
    Camera camera;
    camera.transform.position.z = -2.0f;
    Mat4 view = camera.view();

    int width = 1028;
    int height = 1028;
    Scene scene(width, height);

    // ---- Make UV Cube ----
        constexpr float uvRotSpeed = 1.0f;

        Mesh cubeMesh = makeCube();
        Material uvMaterial(
            SVS::shader(),
            UVShader::shader()
        );
            // a material combines the vertex shader and fragment shader used to render an object

        RenderObject uvCubeRender(
            cubeMesh,
            uvMaterial
        );

        uvCubeRender.transform.position = Vec3(-1.0f, 1.0f, 1.0f);
        uvCubeRender.transform.rotation = Quaternion::fromAxisAngle(Vec3(1,1,1), 1.0f);
        SVS::NamedUniforms uvVertexUniforms = SVS::constructUniforms(uvCubeRender, camera, &view);
        SVS::setUniforms(uvCubeRender, uvVertexUniforms);

        scene.addObject(uvCubeRender);

    // ---- Make Lit Cube ----
        constexpr float litRotSpeed = 0.5f;

        Material litMaterial(
            SVS::shader(),
            LitShader::shader()
        );
            // this shader uses surface normals to calculate brightness instead of sampling a texture or using a fixed color

        RenderObject litCubeRender(
            cubeMesh,
            litMaterial
        );

        litCubeRender.transform.position = Vec3(1.0f, -1.0f, 1.0f);
        litCubeRender.transform.rotation = Quaternion::fromAxisAngle(Vec3(-1,1,1), 1.0f);
        SVS::NamedUniforms litVertexUniforms = SVS::constructUniforms(litCubeRender, camera, &view);
        SVS::setUniforms(litCubeRender, litVertexUniforms);

        scene.addObject(litCubeRender);

    // ---- Make Uniformed Cube ----
        constexpr float uniformedRotSpeed = 1.5f;

        Mesh suzanneMesh = importObj("assets/models/suzanne.obj", true, Vec4(0.1f, 0.1f, 0.1f, 1.0f));

        Material uniformedMaterial(
            SVS::shader(),
            UniformedShader::shader()
        );
            // this shader demonstrates how to pass configurable lighting parameters into a custom shader

        RenderObject uniformedRender(
            suzanneMesh,
            uniformedMaterial
        );

        UniformedShader::NamedUniforms uniformedFragmentUniforms;
        uniformedFragmentUniforms.ambientLight = Vec3::setX(0.7f);
        uniformedFragmentUniforms.lightColor = Vec3(1.0f, 0.0f, 0.0f);
        uniformedFragmentUniforms.lightDirection = -Vec3::yAxis();
        uniformedFragmentUniforms.lightIntensity = 3.0f;
        UniformedShader::setUniforms(uniformedRender, uniformedFragmentUniforms);
            // keep uniformedFragmentUniforms alive because the shader's vector uniforms point to its members

        uniformedRender.transform.position = Vec3(1.0f, 1.0f, 1.0f);
        uniformedRender.transform.scale = Vec3::all(0.8f);
        uniformedRender.transform.rotation = Quaternion::fromAxisAngle(Vec3(0,1,1), 1.0f);
        SVS::NamedUniforms uniformedVertexUniforms = SVS::constructUniforms(uniformedRender, camera, &view);
        SVS::setUniforms(uniformedRender, uniformedVertexUniforms);

        scene.addObject(uniformedRender);

    // ---- Make Textured Cube ----
        constexpr float texturedRotSpeed = 0.8f;
        Texture2D texture = importTextureFromPpm("assets/textures/grass.ppm");

        Material texturedMaterial(
            SVS::shader(),
            TexturedShader::shader()
        );

        RenderObject texturedRender(
            cubeMesh,
            texturedMaterial
        );

        TexturedShader::NamedUniforms texturedFragmentUniforms;
        texturedFragmentUniforms.texture = &texture;
        texturedFragmentUniforms.scaleX = 0.2f;
        texturedFragmentUniforms.scaleY = 0.2f;
        TexturedShader::setUniforms(texturedRender, texturedFragmentUniforms);

        texturedRender.transform.position = Vec3(-1.0f, -1.0f, 1.0f);
        texturedRender.transform.rotation = Quaternion::fromAxisAngle(Vec3(-1,1,-1), 1.0f);
        SVS::NamedUniforms texturedVertexUniforms = SVS::constructUniforms(texturedRender, camera, &view);
        SVS::setUniforms(texturedRender, texturedVertexUniforms);

        scene.addObject(texturedRender);


    Window window(width, height, "Example 3");

    while (window.isOpen()) {
        const float deltaTime = scene.deltaTime();
        
        Window::Event event;

        while (Window::PollEvent(&event)) {
            if (event.type == Window::EventType::KEY_DOWN && event.key.key == Window::Key::ESCAPE || event.type == Window::EventType::QUIT) window.close();
            if (event.type == Window::EventType::KEY_DOWN && event.key.key == Window::Key::F11) window.setWindowFullscreen(!window.getWindowFullscreen());
            if (event.type == Window::EventType::WINDOW_RESIZED) {
                width = event.window.data1;
                height = event.window.data2;
                resize(camera, window, scene, width, height);
                view = camera.view();
            }
        }

        // ---- Rotate UV Cube ----
            uvCubeRender.transform.rotation.multiplyLeft(Quaternion::fromAxisAngle(Vec3::yAxis(), uvRotSpeed * deltaTime));
            uvVertexUniforms = SVS::constructUniforms(uvCubeRender, camera, &view);
            SVS::setUniforms(uvCubeRender, uvVertexUniforms);

        // ---- Rotate Lit Cube ----
            litCubeRender.transform.rotation.multiplyLeft(Quaternion::fromAxisAngle(Vec3::xAxis(), litRotSpeed * deltaTime));
            litVertexUniforms = SVS::constructUniforms(litCubeRender, camera, &view);
            SVS::setUniforms(litCubeRender, litVertexUniforms);

        // ---- Rotate Light Around Uniformed Cube ----
            uniformedFragmentUniforms.lightDirection = Mat3::rotationZ(uniformedRotSpeed * deltaTime) * uniformedFragmentUniforms.lightDirection;
            UniformedShader::setUniforms(uniformedRender, uniformedFragmentUniforms);
                // update the light direction each frame to make the lighting move around the object

            uniformedVertexUniforms = SVS::constructUniforms(uniformedRender, camera, &view);
                // we recalculate this because it is possblefor the view to have changed if we resized the window
            SVS::setUniforms(uniformedRender, uniformedVertexUniforms);
        
        // ---- Rotate Textured Cube ----
            texturedRender.transform.rotation.multiplyLeft(Quaternion::fromAxisAngle(Vec3::zAxis(), texturedRotSpeed * deltaTime));
            texturedVertexUniforms = SVS::constructUniforms(texturedRender, camera, &view);
            SVS::setUniforms(texturedRender, texturedVertexUniforms);

        scene.frameBuffer.clearDepth();
        scene.frameBuffer.clearColor();
        scene.render(camera);
        window.present(scene.frameBuffer);
    }

    return 0;
}