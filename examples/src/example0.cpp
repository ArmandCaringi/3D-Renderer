
#include "AllHeaders.hpp" // I personally would not recommend this--I would recommend including headers as they are needed,
                          // but I also understand that most people will not know which ones to include

int main() {
    // ---- Make the camera ----
    Camera camera; // the camera contains its own transform (position, rotation, scale), its frustum planes, a projection function
        // (such as perspective or orthographic), and a projection matrix
        // it has a default position of (0,0,0) and a reverse-z projection function. we will keep the defaults

    Mat4 view = camera.view(); // we compute the view matrix early to avoid recalculating it when constructing vertex uniforms.
                               // Passing a pointer to this matrix lets the shader reuse it; the pointer is optional


    // ---- Make a cube ----
    Mesh cubeMesh = makeCube(1.0f, Vec4(0.5f, 0.9f, 0.95f, 1.0f)); // the mesh is the shape of the object, defined as a list of triangles
        // makeCube takes a float for size and a Vec4 for color (RGBA)
    
    Material cubeMaterial( // the material is the collection of the object's vertex and fragment shaders
        StandardVertexShader::shader(), // ::shader() constructs a VertexShader object
        LitColorShader::shader() // ::shader() constructs a FragmentShader object
    );

    RenderObject cubeRenderObj( // the RenderObject is a collection of the object's mesh, material, and shader uniforms
        cubeMesh,
        cubeMaterial
    ); // uniforms must be set before rendering or the program may crash

    LitColorShader::NamedUniforms cubeFragmentUniforms;
        // NamedUniforms are an optional feature of built-in shaders that provide a human-friendly way to set uniforms
        // They are specific to each shader and must be converted to ShaderUniforms before being assigned to the object.

    cubeFragmentUniforms.ambientLight = Vec3::all(0.2f);
    cubeFragmentUniforms.lightColor = Vec3::ones();
    cubeFragmentUniforms.lightDirection = -Vec3::yAxis();
    cubeFragmentUniforms.lightIntensity = 0.9f;

    cubeRenderObj.fragmentUniforms = LitColorShader::makeUniformsGeneric(cubeFragmentUniforms);
        // Alternatively: LitColorShader::setUniforms(cubeRenderObj, cubeFragmentUniforms);

    StandardVertexShader::NamedUniforms cubeVertexUniforms = StandardVertexShader::constructUniforms(cubeRenderObj, camera, &view);
        // constructUniforms() calculates the vertex uniforms using the render object and camera
    StandardVertexShader::setUniforms(cubeRenderObj, cubeVertexUniforms);
        // Alternatively: cubeRenderObj.vertexUniforms = StandardVertexShader::makeUniformsGeneric(cubeVertexUniforms);
    
    cubeRenderObj.transform.position = Vec3(0.0f, 0.0f, 2.0f); // Left-handed system: +X is right, +Y is up, +Z is into the screen
    cubeRenderObj.transform.rotation = Quaternion::fromXYZ(1.0f, 0.0f, 1.0f); // rotate the cube by 1 radian about the X axis, then 1 radian about the Z (XYZ rotation order)

    // ---- Make Window and Scene ----d
    int width = 1024;
    int height = 1024;

    Window window(width, height, "Example 0"); // the window object presents the frames and handles input
    Scene scene(width, height); // the scene object owns the RenderObjects and is responsible for rendering

    // ---- Add cube to scene ----
    scene.addObject(cubeRenderObj);

    // ---- Main Loop ----
    while (window.isOpen()) {
        //window.pollEvents(); // this needs to be called on scenes that don't use Window::PollEvent()
        float deltaTime = scene.deltaTime(); // get the time since last frame

        Window::Event event;
        while (Window::PollEvent(&event)) { // retrieve events until there are no more to process
            if (event.type == Window::EventType::QUIT) window.close();
            else if (event.type == Window::EventType::WINDOW_RESIZED) {
                width = event.window.data1;
                height = event.window.data2;
                resize(camera, window, scene, width, height);
                view = camera.view();
            }
        }

        cubeRenderObj.transform.rotation.multiplyLeft(Quaternion::fromAxisAngle(Vec3::yAxis(), deltaTime * 2.5f)); // rotate the cube around the y-axis at 2.5 radians/sec
            // matrix.multiplyLeft(other) is equivalent to matrix = other * matrix;
        cubeVertexUniforms = StandardVertexShader::constructUniforms(cubeRenderObj, camera, &view);
        StandardVertexShader::setUniforms(cubeRenderObj, cubeVertexUniforms);

        scene.frameBuffer.clearDepth();
        scene.frameBuffer.clearColor();
        scene.render(camera);
        window.present(scene.frameBuffer);
    }

    return 0;
}
