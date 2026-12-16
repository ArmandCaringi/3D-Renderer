#include "AllHeaders.hpp"

struct Suzanne {
    RenderObject renderObj;
    StandardVertexShader::NamedUniforms vertUniforms;
    LitColorShader::NamedUniforms fragUniforms;
    Vec3 rotationAxis;
    float rotationSpeed;

    Suzanne() : renderObj(), vertUniforms(), fragUniforms(), rotationAxis(), rotationSpeed() {}
};

void generateSuzanne(std::deque<std::unique_ptr<Suzanne>>& objects, Scene& scene, Mesh& suzanneMesh, Camera& camera, Mat4* view) {
    constexpr float suzanneGenRadius = 2.0f;
    constexpr float suzanneScale = 0.1f;
    constexpr float minSuzanneSpin = 0.8f;
    constexpr float maxSuzanneSpin = 5.0f;

    const Vec3 ambientLight = Vec3::all(0.2f);
    const Vec3 lightColor = Vec3::ones();
    const Vec3 lightDirection = -Vec3::yAxis();
    const float lightIntensity = 0.8f;

    objects.emplace_back(std::make_unique<Suzanne>());
    Suzanne& back = *objects.back();

    back.renderObj = RenderObject(
        suzanneMesh,
        Material(
            SVS::shader(),
            LitColorShader::shader()
        ),
        Transform(
            suzanneGenRadius * Vec3::randomInSphere()
        )
    );

    back.renderObj.transform.rotation = Quaternion::fromAxisAngle(Vec3::randomOnSphere(), randomAngle());
    back.renderObj.transform.scale = Vec3::all(suzanneScale);

    back.fragUniforms.ambientLight = ambientLight;
    back.fragUniforms.overrideColor = true;
    back.fragUniforms.colorOverride = Vec4(Vec3::random3(), 1.0f);
    back.fragUniforms.lightColor = lightColor;
    back.fragUniforms.lightDirection = lightDirection;
    back.fragUniforms.lightIntensity = lightIntensity;

    back.rotationAxis = Vec3::randomOnSphere();
    back.rotationSpeed = lerp(minSuzanneSpin, maxSuzanneSpin, random());

    back.vertUniforms = SVS::constructUniforms(back.renderObj, camera, view);

    LitColorShader::setUniforms(back.renderObj, back.fragUniforms);
    SVS::setUniforms(back.renderObj, back.vertUniforms);

    scene.addObject(back.renderObj);
    // The unique_ptr may move, but the Suzanne and its RenderObject remain at stable addresses.
}

int main() {
    constexpr float playerSpeed = 3.0f;
    constexpr float xSensitivity = 10.0f;
    constexpr float ySensitivity = 10.0f;

    Camera camera;
    camera.far = 10000.0f;
    camera.recalculate();
    float pitch = 0.0f;
    float yaw = 0.0f;

    camera.transform.position.z = -2.5f;
    Mat4 view = camera.view();

    constexpr int initialSuzannes = 50;
    constexpr int maxSuzannes = 2000;
    constexpr float genPeriod = 0.01f;

    constexpr float suzanneCutoffSquared = 80.0f * 80.0f;
    constexpr float suzanneExpansionCoeff = 1.5f;

    std::deque<std::unique_ptr<Suzanne>> objects;

    Mesh suzanneMesh = importObj("assets/models/suzanne.obj", true);

    int width = 1800;
    int height = 1800;
    Scene scene(width, height);

    for (int i = 0; i < initialSuzannes; i++) {
        generateSuzanne(objects, scene, suzanneMesh, camera, &view);
    }

    Window window(width, height, "Example 2");

    window.setWindowRelativeMouseMode(true);

    const bool* keystate = Window::keystate();
    float genTimer = 0.0f;

    while (window.isOpen()) {
        const float deltaTime = scene.deltaTime();

        genTimer += deltaTime;
        while (genTimer >= genPeriod && objects.size() < maxSuzannes) {
            genTimer -= genPeriod;
            generateSuzanne(objects, scene, suzanneMesh, camera, &view);
        }

        bool recalcView = false;

        Window::Event event;
        while (Window::PollEvent(&event)) {
            if ((event.type == Window::EventType::KEY_DOWN && event.key.key == Window::Key::ESCAPE)
                || event.type == Window::EventType::QUIT) {
                window.close();
            }

            if (event.type == Window::EventType::KEY_DOWN && event.key.key == Window::Key::TAB)
                window.setWindowRelativeMouseMode(!window.getWindowRelativeMouseMode());

            if (event.type == Window::EventType::KEY_DOWN && event.key.key == Window::Key::F11)
                window.setWindowFullscreen(!window.getWindowFullscreen());

            if (event.type == Window::EventType::WINDOW_RESIZED) {
                width = event.window.data1;
                height = event.window.data2;
                resize(camera, window, scene, width, height);
                view = camera.view();
            }

            if (event.type == Window::EventType::MOUSE_MOTION && window.getWindowRelativeMouseMode()) {
                float dx = event.motion.xrel;
                float dy = event.motion.yrel;

                if (dx || dy) {
                    recalcView = true;
                    yaw += dx / width * xSensitivity;
                    pitch = std::max(
                        std::min(
                            pitch - dy / height * ySensitivity,
                            std::numbers::pi_v<float> * 0.5f
                        ),
                        -std::numbers::pi_v<float> * 0.5f
                    );

                    camera.transform.rotation = Quaternion::fromYawPitchRoll(yaw, pitch);
                }
            }
        }

        Vec3 movement;
        using SC = Window::Scancode;
        const Mat3 rotY = Mat3::rotationY(yaw);

        if (keystate[SC::W])      movement += rotY * Vec3::zAxis();
        if (keystate[SC::S])      movement -= rotY * Vec3::zAxis();
        if (keystate[SC::D])      movement += rotY * Vec3::xAxis();
        if (keystate[SC::A])      movement -= rotY * Vec3::xAxis();
        if (keystate[SC::SPACE])  movement +=        Vec3::yAxis();
        if (keystate[SC::LSHIFT]) movement -=        Vec3::yAxis();

        if (movement != Vec3()) {
            recalcView = true;
            movement = movement.normalized();
        }

        if (recalcView) {
            camera.transform.position += deltaTime * playerSpeed * movement;
            view = camera.view();
        }

        const std::size_t size = objects.size();

        for (std::size_t i = 0; i < size; i++) {
            Suzanne& front = *objects.front();

            front.renderObj.transform.rotation.multiplyLeft(
                Quaternion::fromAxisAngle(front.rotationAxis, deltaTime * front.rotationSpeed)
            );

            front.renderObj.transform.position =
                front.renderObj.transform.position * std::powf(suzanneExpansionCoeff, deltaTime);

            if (front.renderObj.transform.position.lengthSquared() > suzanneCutoffSquared) {
                scene.removeObject(front.renderObj);
                objects.pop_front();
            }
            else {
                front.vertUniforms = SVS::constructUniforms(front.renderObj, camera, &view);
                SVS::setUniforms(front.renderObj, front.vertUniforms);
            }

            // Rotate the queue without moving the Suzanne object itself.
            if (!objects.empty()) {
                auto next = std::move(objects.front());
                objects.pop_front();
                objects.push_back(std::move(next));
            }
        }

        scene.frameBuffer.clearColor();
        scene.frameBuffer.clearDepth();
        scene.render(camera);
        window.present(scene.frameBuffer);
    }
}