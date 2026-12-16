// By now, you should have read example0 and should understand the basics, so this file will only
// have comments for lines that weren't explained in the last one.

#include "AllHeaders.hpp"

int main() {
    constexpr float playerSpeed = 1.0f;
    
    Camera camera;
    Mat4 view = camera.view();
    
    Mesh bananaMesh = importObj("assets/models/banana.obj", true);
    // this function imports a .obj file as a mesh; the `true` boolean determines whether to flip the mesh's
    // handedness when converting between coordinate systems
    RenderObject bananaRender(
        bananaMesh,
        Material(
            StandardVertexShader::shader(),
            LitTextureShader::shader() // this is a built-in fragment shader that textures and lights your object,
                // just like LitColorShader
        ),
        Transform(
            Vec3(0.0f, 0.0f, 1.0f), // Position XYZ
            Quaternion(),           // Rotation
            Vec3::all(2.0f)         // Scale XYZ
        )
    );
    
    StandardVertexShader::NamedUniforms bananaVertexUniforms = StandardVertexShader::constructUniforms(bananaRender, camera, &view);
    StandardVertexShader::setUniforms(bananaRender, bananaVertexUniforms);
    
    Texture2D bananaTexture = importTextureFromPpm("assets/textures/banana.ppm"); // import a PPM image as a 2D texture
    
    LitTextureShader::NamedUniforms bananaFragmentUniforms;
    bananaFragmentUniforms.ambientLight = Vec3::all(0.3f);
    bananaFragmentUniforms.lightColor = Vec3::ones();
    bananaFragmentUniforms.lightDirection = -Vec3::yAxis();
    bananaFragmentUniforms.lightIntensity = 0.7f;
    bananaFragmentUniforms.texture = &bananaTexture; // the uniforms store pointers to textures, not the textures themselves;
        // the texture must remain in memory while in use or the program may crash
    LitTextureShader::setUniforms(bananaRender, bananaFragmentUniforms);

    int width = 1000;
    int height = 1000;
    Window window(width, height, "Example 1");
    Scene scene(width, height);
    
    scene.addObject(bananaRender);
    
    const bool* keystate = Window::keystate(); // store a pointer to the keystate to check which keys are currently held down
    while (window.isOpen()) {
        const float deltaTime = scene.deltaTime();
        window.pollEvents(); // if not polling events on your own, this must be called

        Vec3 movement;

        using SC = Window::Scancode;
        if (keystate[SC::W]) {
            movement += camera.transform.forward();
        }
        if (keystate[SC::S]) {
            movement -= camera.transform.forward();
        }
        if (keystate[SC::D]) {
            movement += camera.transform.right();
        }
        if (keystate[SC::A]) {
            movement -= camera.transform.right();
        }
        if (keystate[SC::SPACE]) {
            movement += camera.transform.up();
        }
        if (keystate[SC::LSHIFT]) {
            movement -= camera.transform.up();
        }
        if (movement != Vec3()) {
            movement = movement.normalized();
            camera.transform.position += deltaTime * playerSpeed * movement;
            view = camera.view(); // our reused view variable has to be recalculated when the camera moves
        }

        bananaRender.transform.rotation.multiplyLeft(Quaternion::fromAxisAngle(Vec3::ones().normalized(), 2.0f * deltaTime));
            // this rotates the banana around the axis defined by (1, 1, 1) at 2 rad/sec
        bananaVertexUniforms = StandardVertexShader::constructUniforms(bananaRender, camera, &view);
        StandardVertexShader::setUniforms(bananaRender, bananaVertexUniforms);
        
        scene.frameBuffer.clearColor();
        scene.frameBuffer.clearDepth();
        scene.render(camera);
        window.present(scene.frameBuffer);
    }
    
    
    return 0;
}
