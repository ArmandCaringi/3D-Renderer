#include <numbers>

#include "../../src/rendering/Mesh.hpp"
#include "../../src/rendering/MeshFactory.hpp"
#include "../../src/rendering/Material.hpp"
#include "../../src/rendering/BuiltInShaders.hpp"
#include "../../src/rendering/RenderObject.hpp"
#include "../../src/io/ImportTexture.hpp"
#include "../../src/rendering/Scene.hpp"
#include "../../src/platform/Window.hpp"


#include "../../src/rendering/Mipmap.hpp"

int main() {
    using FragShader = UnlitMipmapShader;

    Mesh groundMesh = makeQuad(10.0f);
    Material groundMaterial(
        StandardVertexShader::shader(),
        FragShader::shader()
    );
    Texture2D groundTexture = importTextureFromPpm("assets/textures/grass.ppm");
    RenderObject ground(
        groundMesh,
        groundMaterial,
        Transform(Vec3(0.0f, 0.0f, 0.0f), Quaternion::fromXYZ(0.0f, 0.0f, 0.0f))
    );
    FragShader::NamedUniforms groundFragmentUniforms;

    Mipmap mipmap(groundTexture);


    groundFragmentUniforms.mipmap = &mipmap;
    groundFragmentUniforms.scaleX = 10.0f;
    groundFragmentUniforms.scaleY = 10.0f;
    FragShader::setUniforms(ground, groundFragmentUniforms);

    Camera camera(
        Transform(
            Vec3(0.0f, 1.0f, 0.0f)
        )
    );
    float yaw = 0;
    float pitch = 0;

    
    int width = 1024;
    int height = 1024;
    Scene scene(width, height);
    Window window(width, height, "Test Mipmap");
    
    scene.addObject(ground);
    
    window.setWindowRelativeMouseMode(true); // Lock mouse pointer by default
    const auto keystate = Window::keystate();
    while (window.isOpen()) {
        float deltaTime = scene.deltaTime();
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
                
                yaw += dx * 0.01f;
                pitch = std::max(std::min(pitch - dy * 0.01f, std::numbers::pi_v<float> * 0.5f), -std::numbers::pi_v<float> * 0.5f);
            }
        }
        
        camera.transform.rotation = Quaternion::fromYawPitchRoll(yaw, pitch);
        
          if (keystate[Window::Scancode::W]) {
          camera.transform.position += deltaTime * Mat3::rotationY(yaw) * Vec3::zAxis();
        } if (keystate[Window::Scancode::S]) {
            camera.transform.position -= deltaTime * Mat3::rotationY(yaw) * Vec3::zAxis();
        } if (keystate[Window::Scancode::D]) {
            camera.transform.position += deltaTime * Mat3::rotationY(yaw) * Vec3::xAxis();
        } if (keystate[Window::Scancode::A]) {
            camera.transform.position -= deltaTime * Mat3::rotationY(yaw) * Vec3::xAxis();
        } if (keystate[Window::Scancode::SPACE]) {
            camera.transform.position.y += deltaTime * 1.0f;
        } if (keystate[Window::Scancode::LSHIFT]) {
            camera.transform.position.y -= deltaTime * 1.0f;
        }

        StandardVertexShader::NamedUniforms groundVertexUniforms = StandardVertexShader::constructUniforms(ground, camera);
        StandardVertexShader::setUniforms(ground, groundVertexUniforms);

        scene.frameBuffer.drawSky(camera);
        scene.frameBuffer.clearDepth(0.0f);
        scene.render(camera);
        window.present(scene.frameBuffer);
    }

    return 0;
}