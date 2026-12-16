#include <cstddef>
#include <cmath>
#include <cstdlib>
#include <vector>
#include <numbers>

#include "../../src/math/Mat4.hpp"
#include "../../src/math/Vec3.hpp"
#include "../../src/math/Vec4.hpp"

#include "../../src/rendering/Helpers.hpp"

#include "../../src/rendering/BuiltInShaders.hpp"
#include "../../src/rendering/Camera.hpp"
#include "../../src/rendering/RenderObject.hpp"
#include "../../src/rendering/Transform.hpp"
#include "../../src/rendering/Scene.hpp"

#include "../../src/io/ImportOBJ.hpp"

#include "../../src/platform/Window.hpp"

int main() {
    int width = 1028;
    int height = 1028;

    const float camSpeed = 10.0f;

    Window window(width, height, "RenderCore");

    Scene scene(width, height);

    Camera camera = Camera();

    float yaw = 0.0f;
    float pitch = 0.0f;

    Mesh mesh = importObj("assets/models/suzanne.obj", true);

    using AllVertexShader = StandardVertexShader;
    using AllFragmentShader = LitColorShader;

    auto material = Material(
        AllVertexShader::shader(),
        AllFragmentShader::shader()
    );

    size_t numObjects = 1000;

    std::vector<RenderObject> objects;
    std::vector<AllVertexShader::NamedUniforms> vertexUniformsVector;
    std::vector<AllFragmentShader::NamedUniforms> fragmentUniformsVector;
    std::vector<Vec3> rotationAxes;
    std::vector<float> rotationSpeeds;
    
    objects.reserve(numObjects);
    vertexUniformsVector.reserve(numObjects);
    fragmentUniformsVector.reserve(numObjects);
    rotationAxes.reserve(numObjects);
    rotationSpeeds.reserve(numObjects);

    Vec3 ambientLight  (0.2, 0.2, 0.2);
    Vec3 lightDirection(0.0, -1.0, 0.0);
    Vec3 lightColor    (1.0, 1.0, 1.0);

    Mat4 view = camera.view();

    const float monkeyFar = 50.0f;

    for (int i = 0; i < numObjects; i++) {
        RenderObject thisObject(
            mesh,
            material,
            Transform(
                Vec3( // position
                    (random()) * monkeyFar * 2 - monkeyFar,
                    (random()) * monkeyFar * 2 - monkeyFar,
                    (random()) * monkeyFar
                ),
                Quaternion::fromXYZ( // rotation
                    random(),
                    random(),
                    random()
                ), 
                Vec3::ones() // scale
            )
        );

        fragmentUniformsVector.emplace_back();
        AllFragmentShader::NamedUniforms &fragmentUniforms = fragmentUniformsVector.back();

        fragmentUniforms.overrideColor = true;
        fragmentUniforms.lightIntensity = 1.0f;
        fragmentUniforms.ambientLight = ambientLight;
        fragmentUniforms.lightDirection = lightDirection;
        fragmentUniforms.lightColor = lightColor;
        
        Vec4 thisColor(
            random(),
            random(),
            random(),
            1.0f
        );
        fragmentUniforms.colorOverride = thisColor;
        
        AllFragmentShader::setUniforms(thisObject, fragmentUniforms);

        vertexUniformsVector.emplace_back(AllVertexShader::constructUniforms(thisObject, camera, &view));
        AllVertexShader::setUniforms(thisObject, vertexUniformsVector.back());

        objects.push_back(thisObject);
        
        rotationAxes.push_back(
            Vec3(
                random(),
                random(),
                random()
            ).normalized()
        );
        rotationSpeeds.push_back(random() * 10.0f + 2.0f);
    }

    for (int i = 0; i < numObjects; i++) {
        scene.addObject(objects[i]);
    }

    window.setWindowRelativeMouseMode(true);
    const bool* keystate = Window::keystate();
    while (window.isOpen()) {
        const float deltaTime = scene.deltaTime();
        Window::PumpEvents();
        Window::Event event;
        while (Window::PollEvent(&event)) {
            if (event.type == Window::EventType::QUIT) window.close();
            else if (event.type == Window::EventType::WINDOW_RESIZED) {
                width = event.window.data1;
                height = event.window.data2;
                resize(camera, window, scene, width, height);
                view = camera.view();
            }
            else if (event.type == Window::EventType::KEY_DOWN) {
                if (event.key.key == Window::Key::ESCAPE) window.close(); 
                if (event.key.key == Window::Key::TAB) window.setWindowRelativeMouseMode(!window.getWindowRelativeMouseMode()); // toggle mouse lock
            }

            if (event.type == Window::EventType::MOUSE_MOTION && window.getWindowRelativeMouseMode()) {
                float dx = event.motion.xrel;
                float dy = event.motion.yrel;
                
                yaw += dx * 0.01f;
                pitch = std::max(std::min(pitch - dy * 0.01f, std::numbers::pi_v<float> * 0.5f), -std::numbers::pi_v<float> * 0.5f);
            }
        }

        camera.transform.rotation = Quaternion::fromYawPitchRoll(yaw, pitch);

          if (keystate[Window::Scancode::W]) {
           camera.transform.position = camera.transform.position + deltaTime * camSpeed * Mat3::rotationY(yaw) * Vec3::zAxis();
        } if (keystate[Window::Scancode::S]) {
            camera.transform.position = camera.transform.position + deltaTime * camSpeed * Mat3::rotationY(yaw) * -Vec3::zAxis();
        } if (keystate[Window::Scancode::D]) {
            camera.transform.position = camera.transform.position + deltaTime * camSpeed * Mat3::rotationY(yaw) * Vec3::xAxis();
        } if (keystate[Window::Scancode::A]) {
            camera.transform.position = camera.transform.position + deltaTime * camSpeed * Mat3::rotationY(yaw) * -Vec3::xAxis();
        } if (keystate[Window::Scancode::SPACE]) {
            camera.transform.position.y += deltaTime * camSpeed;
        } if (keystate[Window::Scancode::LSHIFT]) {
            camera.transform.position.y -= deltaTime * camSpeed;
        }

        scene.frameBuffer.clearColor(Vec4(0.03f, 0.03f, 0.05f, 1.0f));
        scene.frameBuffer.clearDepth(0.0f);

        const Mat4 view = camera.view();

        for (int i = 0; i < numObjects; i++) {
            auto &object = objects[i];
            object.transform.rotation = object.transform.rotation * Quaternion::fromAxisAngle(rotationAxes[i], deltaTime * rotationSpeeds[i]);

            vertexUniformsVector[i] = AllVertexShader::constructUniforms(object, camera, &view);
            AllVertexShader::setUniforms(object, vertexUniformsVector[i]);
        }

        scene.render(camera);

        window.present(scene.frameBuffer);

    }

    return 0;
}

