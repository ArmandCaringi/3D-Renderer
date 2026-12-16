#include "../../src/rendering/Mesh.hpp"
#include "../../src/rendering/MeshFactory.hpp"
#include "../../src/rendering/Material.hpp"
#include "../../src/rendering/BuiltInShaders.hpp"
#include "../../src/rendering/RenderObject.hpp"
#include "../../src/rendering/Scene.hpp"
#include "../../src/platform/Window.hpp"

#define WIDTH 1000
#define HEIGHT 1000

#define CAM_SPEED 1.0f

int main() {
    Camera camera1;
    camera1.transform.position = Vec3(0.0f, 0.0f, -3.0f);
    Camera camera2;
    camera2.transform.position = Vec3(0.0f, 2.0f, -3.0f);

    bool camera = 0;

    Scene scene(WIDTH, HEIGHT);
    Window window(WIDTH, HEIGHT, "Multiple Cameras");

    Mesh cubeMesh = makeCube();

    RenderObject cube(
        cubeMesh,
        Material(
            SVS::shader(),
            LitColorShader::shader()
        )
    );

    SVS::NamedUniforms cubeVertexUniforms;

    LitColorShader::NamedUniforms cubeFragmentUniforms;
    cubeFragmentUniforms.ambientLight = Vec3::all(0.2f);
    cubeFragmentUniforms.colorOverride = Vec4(0.0f, 0.5f, 1.0f, 1.0f);
    cubeFragmentUniforms.lightColor = Vec3::ones();
    cubeFragmentUniforms.lightDirection = -Vec3::yAxis();
    cubeFragmentUniforms.lightIntensity = 1.0f;
    cubeFragmentUniforms.overrideColor = true;
    LitColorShader::setUniforms(cube, cubeFragmentUniforms);

    scene.addObject(cube);

    const bool* keystate = Window::keystate();

    while (window.isOpen()) {
        const float deltaTime = scene.deltaTime();

        Window::Event event;
        while (Window::PollEvent(&event)) {
            if (event.type == Window::EventType::QUIT) window.close();
            if (event.type == Window::EventType::KEY_DOWN) {
                if (event.key.key == Window::Key::ESCAPE) window.close();
                if (event.key.key == Window::Key::RETURN) camera = !camera;
            }
        }

        Camera &thisCamera = camera ? camera2 : camera1;

        using SC = Window::Scancode;
        if (keystate[SC::W]) thisCamera.transform.position += thisCamera.transform.forward() * CAM_SPEED * deltaTime;
        if (keystate[SC::S]) thisCamera.transform.position -= thisCamera.transform.forward() * CAM_SPEED * deltaTime;
        if (keystate[SC::D]) thisCamera.transform.position += thisCamera.transform.right() * CAM_SPEED * deltaTime;
        if (keystate[SC::A]) thisCamera.transform.position -= thisCamera.transform.right() * CAM_SPEED * deltaTime;
        if (keystate[SC::SPACE])  thisCamera.transform.position.y += CAM_SPEED * deltaTime;
        if (keystate[SC::LSHIFT]) thisCamera.transform.position.y -= CAM_SPEED * deltaTime;


        cubeVertexUniforms = SVS::constructUniforms(cube, thisCamera);
        SVS::setUniforms(cube, cubeVertexUniforms);

        scene.frameBuffer.clearColor();
        scene.frameBuffer.clearAlpha();
        scene.frameBuffer.clearDepth();
        scene.render(thisCamera);
        window.present(scene.frameBuffer);
    }
}