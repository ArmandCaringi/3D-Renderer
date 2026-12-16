#include <numbers>
#include <queue>
#include <vector>
#include <algorithm>

#include "../../src/rendering/Mesh.hpp"
#include "../../src/rendering/MeshFactory.hpp"
#include "../../src/rendering/Material.hpp"
#include "../../src/rendering/BuiltInShaders.hpp"
#include "../../src/rendering/RenderObject.hpp"
#include "../../src/io/ImportTexture.hpp"
#include "../../src/rendering/Scene.hpp"
#include "../../src/platform/Window.hpp"
#include "../../src/io/ImportOBJ.hpp"

#include "../../src/rendering/Mipmap.hpp"

struct Projectile{
    RenderObject renderObject;
    StandardVertexShader::NamedUniforms vertexUniforms;
    Vec3 rotationAxis;
    float rotationSpeed;
    Vec3 velocity;

    Projectile(
        const RenderObject &renderObj,
        StandardVertexShader::NamedUniforms vertUniforms,
        Vec3 rotAxis,
        float rotSpeed,
        Vec3 vel
    ) : renderObject(renderObj), vertexUniforms(vertUniforms), rotationAxis(rotAxis), rotationSpeed(rotSpeed), velocity(vel) {}
};



int main() {
    Logging::enableLogging();
    //Logging::disableLogging(Logging::LogType::Untyped);

    const Vec3 lightColor(1.0f, 1.0f, 1.0f);
    const Vec3 ambientColor(0.08f, 0.08f, 0.08f);
    float lightIntensity = 0.8f;

    Mesh groundMesh = makeQuad(10000.0f);
    Material groundMaterial(
        StandardVertexShader::shader(),
        LitMipmapShader::shader()
    );
    Texture2D groundTexture = importTextureFromPpm("assets/textures/grass.ppm");
    RenderObject ground(
        groundMesh,
        groundMaterial,
        Vec3(0.0f, 0.0f, 0.0f)
    );
    Mipmap groundMipmap(groundTexture);
    LitMipmapShader::NamedUniforms groundFragmentUniforms;
    groundFragmentUniforms.mipmap = &groundMipmap;
    groundFragmentUniforms.scaleX = 10000.0f;
    groundFragmentUniforms.scaleY = 10000.0f;
    groundFragmentUniforms.ambientLight = ambientColor * lightIntensity;
    groundFragmentUniforms.lightColor = lightColor;
    groundFragmentUniforms.lightDirection = -Vec3::yAxis();
    groundFragmentUniforms.lightIntensity = lightIntensity;
    LitMipmapShader::setUniforms(ground, groundFragmentUniforms);

    const std::size_t numEnemies = 50;
    const float enemyGenerateDistance = 50.0f;
    const float enemyScale = 0.4f;
    std::vector<RenderObject> enemies;
    std::vector<StandardVertexShader::NamedUniforms> enemyVertexUniforms;
    std::vector<LitColorShader::NamedUniforms> enemyFragmentUniforms;
    std::vector<float> enemySpeeds;
    enemies.reserve(numEnemies);
    enemyVertexUniforms.reserve(numEnemies);
    enemyFragmentUniforms.reserve(numEnemies);
    enemySpeeds.reserve(numEnemies);

    Mesh enemyMesh = importObj("assets\\models\\suzanne.obj", true);
    Material enemyMaterial(
        StandardVertexShader::shader(),
        LitColorShader::shader()
    );
    for (std::size_t i = 0; i < numEnemies; i++) {
        Vec3 enemyPosition = enemyGenerateDistance * Vec3(
            random() - 0.5,
            0.0f,
            random() - 0.5
        ) * 2 + enemyScale * 2 * Vec3::yAxis();

        RenderObject thisEnemy(
            enemyMesh,
            enemyMaterial,
            Transform(
                enemyPosition,
                Quaternion(),
                Vec3::ones() * enemyScale
            )
        );

        enemyVertexUniforms.emplace_back();

        enemyFragmentUniforms.emplace_back();
        LitColorShader::NamedUniforms &thisFragmentUniforms = enemyFragmentUniforms.back();
        thisFragmentUniforms.lightColor = lightColor;
        thisFragmentUniforms.ambientLight = ambientColor * lightIntensity;
        thisFragmentUniforms.lightIntensity = lightIntensity;
        thisFragmentUniforms.lightDirection = Vec3::zAxis();
        thisFragmentUniforms.overrideColor = true;
        thisFragmentUniforms.colorOverride = Vec4(
            (random() + 0.5f) / 1.5f,
            (random() + 0.5f) / 1.5f,
            (random() + 0.5f) / 1.5f,
            1.0f
        );

        thisEnemy.fragmentUniforms =
            LitColorShader::makeUniformsGeneric(thisFragmentUniforms);

        enemies.push_back(thisEnemy);
        enemySpeeds.push_back(random() * 2.0f + 0.5f);
    }

    Mesh projectileMesh = importObj("assets\\models\\Banana_lp.obj", false);
    Texture2D projectileTexture = importTextureFromPpm("assets\\textures\\banana.ppm");

    LitTextureShader::NamedUniforms projectileFragmentUniforms;
    projectileFragmentUniforms.ambientLight = ambientColor * lightIntensity;
    projectileFragmentUniforms.lightColor = lightColor;
    projectileFragmentUniforms.lightDirection = -Vec3::yAxis();
    projectileFragmentUniforms.lightIntensity = 1.0f;
    projectileFragmentUniforms.scaleX = 1.0f;
    projectileFragmentUniforms.scaleY = 1.0f;
    projectileFragmentUniforms.texture = &projectileTexture;

    Material projectileMaterial(
        StandardVertexShader::shader(),
        LitTextureShader::shader()
    );

    const std::size_t maxProjectiles = 100;
    const float projectileSpeed = 8.0f;
    const float projectileScale = 0.3f;

    std::deque<std::unique_ptr<Projectile>> projectiles;

    const float playerHeight = 0.6f;
    const float groundFriction = 0.1f * playerHeight;
    const float jumpSpeed = 4.8f * playerHeight;
    const float gravity = -30.0f * playerHeight;
    const float walkAcceleration = 20.0f * playerHeight;
    const float maxWalkSpeed = 6.0f * playerHeight;

    float playerHealth = 1.0f;

    float yaw = 0;
    float pitch = 0;

    Vec3 position;
    Vec3 velocity;

    Camera camera(
        Transform(
            position + Vec3::yAxis() * playerHeight
        )
    );

    int width = 1024;
    int height = 1024;
    Scene scene(width, height);
    Window window(width, height, "Test Game");

    Mat4 view = camera.view();

    for (std::size_t i = 0; i < numEnemies; i++) {
        StandardVertexShader::NamedUniforms thisVertexUniforms =
            StandardVertexShader::constructUniforms(enemies[i], camera, &view);

        StandardVertexShader::setUniforms(enemies[i], thisVertexUniforms);
    }

    StandardVertexShader::NamedUniforms groundVertexUniforms =
        StandardVertexShader::constructUniforms(ground, camera, &view);

    StandardVertexShader::setUniforms(ground, groundVertexUniforms);

    scene.addObject(ground);

    for (std::size_t i = 0; i < numEnemies; i++) {
        scene.addObject(enemies[i]);
    }

    window.setWindowRelativeMouseMode(true);
    const auto keystate = Window::keystate();
    
    float deltaTime = scene.deltaTime();
    while (window.isOpen()) {

        
        Window::PumpEvents();
        Window::Event event;
        
        while (Window::PollEvent(&event)) {
            if (event.type == Window::EventType::QUIT) {
                window.close();
            } else if (event.type == Window::EventType::KEY_DOWN) {
                if (event.key.key == Window::Key::ESCAPE) {
                    window.close();
                }
                
                if (event.key.key == Window::Key::TAB) {
                    window.setWindowRelativeMouseMode(
                        !window.getWindowRelativeMouseMode()
                    );
                }
                
                if (event.key.key == Window::Key::E) {
                    
                    if (projectiles.size() >= maxProjectiles) {
                        scene.removeObject(projectiles.front()->renderObject);
                        projectiles.pop_front();
                    }
                    
                    RenderObject thisRenderObject(
                        projectileMesh,
                        projectileMaterial,
                        Transform(
                            camera.transform.position
                        )
                    );
                    
                    thisRenderObject.transform.scale = projectileScale * Vec3::ones();
                    thisRenderObject.transform.rotation = camera.transform.rotation;
                    
                    LitTextureShader::setUniforms(thisRenderObject, projectileFragmentUniforms);
                    
                    Projectile thisProjectile(
                        thisRenderObject, // RenderObject
                        StandardVertexShader::NamedUniforms( // VertexUniforms
                            StandardVertexShader::constructUniforms(
                                thisRenderObject,
                                camera,
                                &view
                            )
                        ),
                        camera.transform.rotation.rotate(Vec3::xAxis()).normalized(), // Rotation axis
                        10.0f, // Rotation speeds
                        camera.transform.rotation.rotate(Vec3::zAxis()).normalized() * projectileSpeed // Velocity
                    );

                    // Make sure projectile starts not in the camera
                    thisProjectile.renderObject.transform.position += thisProjectile.velocity.normalized() * thisProjectile.renderObject.transform.scale.max();
                    
                    projectiles.push_back(
                        std::make_unique<Projectile>(thisProjectile)
                    );
                    
                    scene.addObject(projectiles.back()->renderObject);
                }
            }
            
            if (
                event.type == Window::EventType::MOUSE_MOTION &&
                window.getWindowRelativeMouseMode()
            ) {
                float dx = event.motion.xrel;
                float dy = event.motion.yrel;
                
                yaw += dx * 0.01f;
                pitch = std::max(
                    std::min(
                        pitch - dy * 0.01f,
                        std::numbers::pi_v<float> * 0.5f
                    ),
                    -std::numbers::pi_v<float> * 0.5f
                );
            }
        }
        
        camera.transform.rotation =
            Quaternion::fromYawPitchRoll(yaw, pitch);
        
        if (keystate[Window::Scancode::W]) {
            velocity +=
                walkAcceleration *
                deltaTime *
                Mat3::rotationY(yaw) * Vec3::zAxis();
        }
        
        if (keystate[Window::Scancode::S]) {
            velocity -=
                walkAcceleration *
                deltaTime *
                Mat3::rotationY(yaw) * Vec3::zAxis();
        }
        
        if (keystate[Window::Scancode::D]) {
            velocity +=
                walkAcceleration *
                deltaTime *
                Mat3::rotationY(yaw) * Vec3::xAxis();
        }
        
        if (keystate[Window::Scancode::A]) {
            velocity -=
                walkAcceleration *
                deltaTime *
                Mat3::rotationY(yaw) * Vec3::xAxis();
        }
        
        if (
            keystate[Window::Scancode::SPACE] &&
            position.y == 0
        ) {
            velocity.y = jumpSpeed;
        }
        
        float speed = Vec2(velocity.x, velocity.z).length();
        
        if (speed > maxWalkSpeed) {
            float scalar = maxWalkSpeed / speed;
            velocity.x *= scalar;
            velocity.z *= scalar;
        }
        
        position += velocity * deltaTime;
        
        float thisGroundFriction =
            std::powf(groundFriction, deltaTime);
        
        if (position.y > 0) {
            velocity.y += gravity * deltaTime;
        } else {
            velocity.x *= thisGroundFriction;
            velocity.z *= thisGroundFriction;
            position.y = 0;
            velocity.y = 0;
        }
        
        camera.transform.position =
            position + playerHeight * Vec3::yAxis();
        
        const Mat4 view = camera.view();
        
        std::size_t numProjectiles = projectiles.size();
        
        for (std::size_t i = 0; i < numProjectiles; i++) {
            if (projectiles.front()->renderObject.transform.position.y < -projectileScale) { // Remove if below ground
                scene.removeObject(projectiles.front()->renderObject);
                projectiles.pop_front();
                continue;
            }
            
            RenderObject *toRemove = nullptr;
            float minDistance = INFINITY;
            for (RenderObject &enemy : enemies) {
                float thisDistance = signedBoundingDistance(projectiles.front()->renderObject, enemy);
                if (thisDistance < minDistance && thisDistance <= 0.0f) {
                    toRemove = &enemy;
                    minDistance = thisDistance;
                }
            }
            if (toRemove != nullptr) {
                toRemove->transform.position.y = toRemove->transform.scale.y * -1000000000.0f; // Banish this enemy to the shadow realm b/c enemies are not in a SceneQueue
                
                scene.removeObject(projectiles.front()->renderObject);
                projectiles.pop_front();
                continue;
            }
            
            projectiles.front()->renderObject.transform.position +=
                projectiles.front()->velocity * deltaTime;
            
            projectiles.front()->velocity.y += gravity * deltaTime;
            
            projectiles.front()->renderObject.transform.rotation = projectiles.front()->renderObject.transform.rotation * Quaternion::fromAxisAngle(projectiles.front()->rotationAxis, projectiles.front()->rotationSpeed * deltaTime);
            
            projectiles.front()->vertexUniforms =
                StandardVertexShader::constructUniforms(
                    projectiles.front()->renderObject,
                    camera,
                    &view
                );
            
            StandardVertexShader::setUniforms(
                projectiles.front()->renderObject,
                projectiles.front()->vertexUniforms
            );
            
            std::rotate(projectiles.begin(), projectiles.begin() + 1, projectiles.end());
        }

        bool hitThisFrame = false;
        
        for (std::size_t i = 0; i < numEnemies; i++) {
            enemies[i].transform.rotation =
                Quaternion::fromLookAt(
                    enemies[i].transform.position,
                    camera.transform.position,
                    Vec3::yAxis()
                );
            
            Vec3 atPlayer =
                position - enemies[i].transform.position;
            
                if ((enemies[i].transform.position - camera.transform.position).length() < enemies[i].transform.scale.max() * enemies[i].mesh.radius) {
                    playerHealth = fmax(0.0f, playerHealth - 0.1f * deltaTime);
                    hitThisFrame = true;
                } else {
                    enemies[i].transform.position +=
                        Vec3(atPlayer.x, 0.0f, atPlayer.z).normalized() *
                        enemySpeeds[i] *
                        deltaTime;
                }
            
            
            
            
            enemyVertexUniforms[i] =
                StandardVertexShader::constructUniforms(
                    enemies[i],
                    camera,
                    &view
                );
            
            StandardVertexShader::setUniforms(
                enemies[i],
                enemyVertexUniforms[i]
            );
            
            enemyFragmentUniforms[i].lightDirection =
                camera.transform.rotation.rotate(Vec3::zAxis());

            enemyFragmentUniforms[i].lightIntensity = lightIntensity;
            enemyFragmentUniforms[i].ambientLight = ambientColor * lightIntensity;
            
            LitColorShader::setUniforms(
                enemies[i],
                enemyFragmentUniforms[i]
            );
        }

        if (!hitThisFrame) playerHealth = std::fmin(playerHealth + 0.1f * deltaTime, 1.0f);
        
        StandardVertexShader::NamedUniforms groundVertexUniforms =
            StandardVertexShader::constructUniforms(
                ground,
                camera,
                &view
            );
        
        StandardVertexShader::setUniforms(
            ground,
            groundVertexUniforms
        );
        
        deltaTime = scene.deltaTime();
        Logging::log(false, "FPS: ", 1.0f / deltaTime);

        Vec4 bottomColor = lerp(
            Vec4(0.2f, 0.05f, 0.04f, 1.0f),
            Vec4(0.04f, 0.05f, 0.08f, 1.0f),
            playerHealth
        );

        Vec4 topColor = lerp(
            Vec4(0.8f, 0.1f, 0.1f, 1.0f),
            Vec4(0.45f, 0.70f, 1.0f, 1.0f),
            playerHealth
        );

        lightIntensity = 0.8f * playerHealth;
        groundFragmentUniforms.lightIntensity = lightIntensity;
        groundFragmentUniforms.ambientLight = ambientColor * lightIntensity;
        LitMipmapShader::setUniforms(ground, groundFragmentUniforms);

        scene.frameBuffer.drawSky(camera, bottomColor, topColor);
        scene.frameBuffer.clearDepth(0.0f);
        scene.render(camera);
        window.present(scene.frameBuffer);
    }
    
    return 0;
}