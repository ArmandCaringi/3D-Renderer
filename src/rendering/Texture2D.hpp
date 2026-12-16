#ifndef TEXTURE_2D_HPP
#define TEXTURE_2D_HPP

#include <algorithm>
#include <cmath>
#include <vector>
#include <cstddef>

#include "Rgba8.hpp"



struct Texture2D {
    private:
        std::size_t width_;
        std::size_t height_;
        std::vector<Rgba8> pixelData_;
    
    public:
        Texture2D(
            const std::size_t width,
            const std::size_t height,
            const std::vector<Rgba8> &pixelData
        ) : width_(width), height_(height), pixelData_(pixelData) {}

        std::size_t width() const {
            return width_;
        }
        
        std::size_t height() const {
            return height_;
        }

        Rgba8 sampleRaw(const std::size_t x, const std::size_t y) const {
            const Rgba8& sample = pixelData_[y * width_ + x];
            return sample;
        }
        
        
        Rgba8 sampleRaw(const float x, const float y) const {
            
            const std::size_t x0Wrapped = static_cast<std::size_t>(
                std::clamp(std::floor(x * width_), 0.0f, static_cast<float>(width_ - 1))
            );
            
            const std::size_t y0Wrapped = static_cast<std::size_t>(
                std::clamp(std::floor(y * height_), 0.0f, static_cast<float>(height_ - 1))
            );
            
            return sampleRaw(x0Wrapped, y0Wrapped);
        }
        
        Rgba8 sampleBilinear(const float x, const float y) const {
            const float u = x * width_ - 0.5f;
            const float v = y * height_ - 0.5f;

            const float x0 = floor(u);
            const float y0 = floor(v);
            const float tx = u - x0;
            const float ty = v - y0;

            const std::size_t x0Wrapped = static_cast<std::size_t>(wrap(x0, width_));
            const std::size_t x1Wrapped = static_cast<std::size_t>(wrap(x0 + 1.0f, width_));
            const std::size_t y0Wrapped = static_cast<std::size_t>(wrap(y0, height_));
            const std::size_t y1Wrapped = static_cast<std::size_t>(wrap(y0 + 1.0f, height_));

            const Rgba8& aa = pixelData_[y0Wrapped * width_ + x0Wrapped];
            const Rgba8& ab = pixelData_[y0Wrapped * width_ + x1Wrapped];
            const Rgba8& ba = pixelData_[y1Wrapped * width_ + x0Wrapped];
            const Rgba8& bb = pixelData_[y1Wrapped * width_ + x1Wrapped];

            return lerp(
                lerp(aa, ab, tx),
                lerp(ba, bb, tx),
                ty
            );
        }
    };
    
    #endif
