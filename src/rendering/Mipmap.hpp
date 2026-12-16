#ifndef MIPMAP_HPP
#define MIPMAP_HPP

#include <vector>
#include <cmath>

#include <iostream>

#include "Texture2D.hpp"

Texture2D halfTexture(const Texture2D &texture) {
    std::size_t width0 = texture.width();
    std::size_t height0 = texture.height();

    std::size_t width1 = width0 >> 1;
    std::size_t height1 = height0 >> 1;
    std::vector<Rgba8> pixelData;
    pixelData.resize((height0 * texture.width()) >> 2);

    for (std::size_t y = 0; y < height1; y++) {
        for (std::size_t x = 0; x < width1; x++) {
            pixelData[y * width1 + x] =
                texture.sampleBilinear(
                    (x + 0.5f) / static_cast<float>(width1),
                    (y + 0.5f) / static_cast<float>(height1)
                );
        }   
    }

    return Texture2D(width1, height1, pixelData);
}

struct Mipmap {
    std::vector<Texture2D> levels;

    Mipmap(const Texture2D &texture) {
        std::size_t levelCount = static_cast<std::size_t>(std::log2(std::min(texture.width(), texture.height()))) + 1;
        levels.reserve(levelCount);

        levels.push_back(texture);

        for (std::size_t level = 1; level < levelCount; level++) {
            levels.push_back(halfTexture(levels[level - 1]));
        }
    }
};




#endif