#include "AllHeaders.hpp"

#define CAM_SPEED 1.0f
#define SENSITIVITY_X 10.0f
#define SENSITIVITY_Y 10.0f

#define LASER_SIZE 0.2f
const Vec4 LASER_COLOR(0.0f, 1.0f, 1.0f, 1.0f);
const Vec3 LASER_SCALE(0.1f, 0.1f, 1.0f);
#define LASER_SPEED 3.0f
#define MAX_LASERS 500
#define MAX_LASER_DISTANCE 25.0f
#define MIN_LASER_PERIOD 0.005f

constexpr int MAX_LASER_DISTANCE_SQUARED = MAX_LASER_DISTANCE * MAX_LASER_DISTANCE;

struct Laser {
    RenderObject renderObj;
    StandardVertexShader::NamedUniforms vertUniforms;
    UnlitColorShader::NamedUniforms fragUniforms;

    Laser() : renderObj(), vertUniforms(), fragUniforms() {}
};

void spawnLaser(std::deque<std::unique_ptr<Laser>>& lasers, Scene& scene, Mesh& laserMesh, Camera& camera, Mat4* view) {
    lasers.emplace_back(std::make_unique<Laser>());
    
    auto &back = *lasers.back();

    back.renderObj.mesh = laserMesh;
    back.renderObj.material = Material(
        SVS::shader(),
        UnlitColorShader::shader()
    );
    back.renderObj.transform = camera.transform;
    back.renderObj.transform.scale = LASER_SCALE;
    back.renderObj.transform.position += back.renderObj.transform.forward() * LASER_SIZE * LASER_SCALE.z;

    back.vertUniforms = SVS::constructUniforms(back.renderObj, camera, view);
    
    SVS::setUniforms(back.renderObj, back.vertUniforms);
    UnlitColorShader::setUniforms(back.renderObj, back.fragUniforms);
    
    scene.addObject(back.renderObj);
}


int main() {
    int width = 1000;
    int height = 1000;

    Logging::enableLogging(Logging::LogType::Info);


    Mesh laserMesh = makeCube(LASER_SIZE, LASER_COLOR);
    std::deque<std::unique_ptr<Laser>> lasers;
    
    Camera camera;
    float pitch = 0.0f;
    float yaw = 0.0f;
    Mat4 view = camera.view();

    Scene scene(width, height);
    Window window(width, height, "Example 4");
    window.setWindowRelativeMouseMode(true);

    const bool* keystate = Window::keystate();
    float shotTime = 0;
    while (window.isOpen()) {
        const float deltaTime = scene.deltaTime();
        shotTime += deltaTime;
        bool recalcView = false;

        Window::Event event;
        while (Window::PollEvent(&event)) {
            if (event.type == Window::EventType::QUIT) window.close();
            if (event.type == Window::EventType::KEY_DOWN) {
                if (event.key.key == Window::Key::ESCAPE) window.close();
                if (event.key.key == Window::Key::TAB) window.setWindowRelativeMouseMode(!window.getWindowRelativeMouseMode());
                if (event.key.key == Window::Key::F11) window.setWindowFullscreen(!window.getWindowFullscreen());
            }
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
                    yaw += dx / width * SENSITIVITY_X;
                    pitch = std::max(
                        std::min(
                            pitch - dy / height * SENSITIVITY_Y,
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

        
        if (shotTime > MIN_LASER_PERIOD && (keystate[SC::E] || Window::mouseDown())) {
            spawnLaser(lasers, scene, laserMesh, camera, &view);
            shotTime = std::fmodf(shotTime, MIN_LASER_PERIOD);
        }

        if (movement != Vec3()) {
            recalcView = true;
            movement = movement.normalized();
        }

        if (recalcView) {
            camera.transform.position += deltaTime * CAM_SPEED * movement;
            view = camera.view();
        }


        const std::size_t size = lasers.size();

        for (std::size_t i = 0; i < size; i++) {
            Laser& front = *lasers.front();

            front.renderObj.transform.position += front.renderObj.transform.forward() * LASER_SPEED * deltaTime;
            front.vertUniforms = SVS::constructUniforms(front.renderObj, camera, &view);
            SVS::setUniforms(front.renderObj, front.vertUniforms);

            if (!lasers.empty()) {
                auto next = std::move(lasers.front());
                lasers.pop_front();
                if ((front.renderObj.transform.position - camera.transform.position).lengthSquared() < MAX_LASER_DISTANCE_SQUARED && size - i <= MAX_LASERS) lasers.push_back(std::move(next));
                else scene.removeObject(next->renderObj);
            }
        }

        scene.frameBuffer.clear();
        scene.render(camera);
        window.present(scene.frameBuffer);


        Logging::info(false, 1.0f / deltaTime, " FPS");
    }

    return 0;
}