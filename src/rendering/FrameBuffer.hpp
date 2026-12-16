#ifndef FRAME_BUFFER_HPP
#define FRAME_BUFFER_HPP

#include <algorithm>
#include <atomic>
#include <cstddef>
#include <memory>
#include <vector>
#include <format>
#include <forward_list>
#include <utility>

#include "../math/Vec4.hpp"
#include "../rendering/Comparison.hpp"

#include "Rgba8.hpp"
#include "Camera.hpp"

struct PPLL { // this stands for per-pixel linked lists
    struct Node {
        float depth;
        Rgba8 color;
    };

    int width_;
    int height_;

    std::vector<std::forward_list<Node>> alphaBuffer_; // this is a flattened 2d array of singly linked lists
    std::unique_ptr<std::atomic_bool[]> activeFlags_;
    std::vector<int> activePixels_;
    std::atomic<std::size_t> activeCount_{0};

    PPLL(const int w, const int h)
        : width_(w),
          height_(h),
          alphaBuffer_(w * h),
          activeFlags_(std::make_unique<std::atomic_bool[]>(static_cast<std::size_t>(w) * h)),
          activePixels_(static_cast<std::size_t>(w) * h) {
        for (std::size_t i = 0; i < static_cast<std::size_t>(w) * h; ++i) {
            activeFlags_[i].store(false, std::memory_order_relaxed);
        }
    }
    

    void insert(const int x, const int y, const float depth, const Rgba8 &color, Comparison comparison) {
        const int pixelId = std::fma(y, width_, x);
        auto& list = alphaBuffer_[pixelId];

        if (list.empty() || compare(list.begin()->depth, depth, comparison)) list.push_front(Node({depth, color}));
        else {
            auto it = list.begin();
            while (true) {
                const auto next = std::next(it);
                if (next == list.end() || compare(next->depth, depth, comparison)) {
                    list.emplace_after(it, Node({depth, color}));
                    break;
                } else it = next;
            }
        }

        if (!activeFlags_[pixelId].load(std::memory_order_relaxed)
            && !activeFlags_[pixelId].exchange(true, std::memory_order_relaxed)) {
            const std::size_t activeIndex = activeCount_.fetch_add(1, std::memory_order_relaxed);
            activePixels_[activeIndex] = pixelId;
        }
    }

    void clear() {
        const std::size_t count = activeCount_.load(std::memory_order_relaxed);
        for (std::size_t i = 0; i < count; ++i) {
            const int pixelId = activePixels_[i];
            alphaBuffer_[pixelId].clear();
            activeFlags_[pixelId].store(false, std::memory_order_relaxed);
        }
        activeCount_.store(0, std::memory_order_relaxed);
    }

    std::size_t activePixelCount() const {
        return activeCount_.load(std::memory_order_acquire);
    }

    int activePixel(const std::size_t index) const {
        return activePixels_[index];
    }

};

struct FrameBuffer {
private:
    int width_;
    int height_;
    std::vector<float> depthBuffer_;
    std::vector<Rgba8> colorBuffer_;
    
    Vec4 sampleSky(const Vec3 &direction, const Vec4 &bottomColor,  const Vec4 &topColor) {
        float t = std::clamp(0.5f * (direction.y + 1.0f), 0.0f, 1.0f);
        return lerp(
            bottomColor,
            topColor,
            t
        );
    }
    
public:
    PPLL ppll_;
    
    FrameBuffer(const int w, const int h)
        : width_(w), height_(h), depthBuffer_(w * h, 0.0), colorBuffer_(w * h, {0, 0, 0, 0}), ppll_(w, h) {}

    auto depthBufferPtr() const {
        return &depthBuffer_;
    }

    auto colorBufferPtr() const {
        return &colorBuffer_;
    }

    int width() const {
        return width_;
    }

    int height() const {
        return height_;
    }

    float getDepth(const int x, const int y) const {
        return depthBuffer_[std::fma(y, width_, x)];
    }

    const Rgba8 &getColor(const int x, const int y) const {
        return colorBuffer_[std::fma(y, width_, x)];
    }

    void setDepth(const int x, const int y, const float depth) {
        depthBuffer_[std::fma(y, width_, x)] = depth;
    }

    void setColor(const int x, const int y, const Rgba8 &color) {
        colorBuffer_[std::fma(y, width_, x)] = color;
    }

    void clearDepth(const float depth = 0.0) {
        std::fill(depthBuffer_.begin(), depthBuffer_.end(), depth);
    }

    void clearColor(const Vec4 &color = Vec4()) {
        std::fill(colorBuffer_.begin(), colorBuffer_.end(), color);
    }

    void clearAlpha() {
        ppll_.clear();
    }

    void clear() {
        clearDepth();
        clearColor();
        clearAlpha();
    }

    void drawRectangle(const int x1, const int y1, const int x2, const int y2, const Rgba8 &color) {
        const auto begin = colorBuffer_.begin();
        int startRow = y1 * width_;
        for (int y = y1; y < y2; y++) {
            std::fill(begin + startRow + x1, begin + startRow + x2 + 1, color);
            startRow += width_;
        }
    }

    void resize(const int width, const int height) {
        width_ = width;
        height_ = height;
        depthBuffer_.resize(height_ * width_);
        colorBuffer_.resize(height_ * width_);

        ppll_.width_ = width_;
        ppll_.height_ = height_;
        ppll_.alphaBuffer_.resize(height_ * width_);
        ppll_.activeFlags_ = std::make_unique<std::atomic_bool[]>(static_cast<std::size_t>(width_) * height_);
        ppll_.activePixels_.resize(width_ * height_);
    }

    void drawSky(const Camera &camera, const Vec4 &bottomColor = Vec4(0.04f, 0.05f, 0.08f, 1.0f), const Vec4 &topColor = Vec4(0.45f, 0.70f, 1.0f, 1.0f)) {
        for (float y = 0; y < height_; y++) {
            for (float x = 0; x < width_; x++) {
                Vec3 viewDir = Vec3(lerp(camera.left, camera.right, (x + 0.5)/width_), lerp(camera.top, camera.bottom, (y + 0.5)/height_), camera.near).normalized();
                Vec3 worldDir = camera.transform.rotation.rotate(viewDir);
                colorBuffer_[std::fma(y, width_, x)] = sampleSky(worldDir, bottomColor, topColor);
            }
        }
    }
};

#endif
