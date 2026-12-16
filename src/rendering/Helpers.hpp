#ifndef HELPERS_HPP
#define HELPERS_HPP

#include "../platform/Window.hpp"
#include "Scene.hpp"


void resize(Camera &camera, Window &window, Scene &scene, const int width, const int height) {
    window.resizeTextures(width, height);
    scene.frameBuffer.resize(width, height);
    camera.left = camera.bottom * width / height;
    camera.right = camera.top * width / height;
    camera.recalculate();
}

#endif