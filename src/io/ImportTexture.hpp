#ifndef IMPORT_TEXTURE_HPP
#define IMPORT_TEXTURE_HPP

#include <cstddef>
#include <fstream>
#include <vector>
#include <string>
#include <cstdint>
#include <sstream>

#include "../misc/Logging.hpp"
#include "../rendering/Texture2D.hpp"

inline std::string nextPpmAsciiToken(std::ifstream &file, std::istringstream &lineStream) {
    std::string line;
    std::string thisToken;

    while (!(lineStream >> thisToken)) {
        if (!std::getline(file, line)) return "";
        lineStream = std::istringstream(line);
    }

    while (thisToken.empty() || thisToken[0] == '#') {
        if (!std::getline(file, line)) return "";

        lineStream = std::istringstream(line);

        while (!(lineStream >> thisToken)) {
            if (!std::getline(file, line)) return "";
            lineStream = std::istringstream(line);
        }
    }

    return thisToken;
}

inline Texture2D importTextureFromPpm(const std::string& filename) {

    std::ifstream file(filename, std::ios::binary);

    if (!file.is_open()) {
        Logging::warn(false, "PPM open fail: ", filename);
        return Texture2D(0, 0, {});
    }

    std::string line;
    std::getline(file, line);
    std::istringstream lineStream(line);

    std::string format = nextPpmAsciiToken(file, lineStream);

    if (!(format == "P3" || format == "P6")) {
        Logging::error(false, "Bad PPM format: ", filename);
        return Texture2D(0, 0, {});
    }

    size_t width = static_cast<std::size_t>(std::stoull(nextPpmAsciiToken(file, lineStream)));
    size_t height = static_cast<std::size_t>(std::stoull(nextPpmAsciiToken(file, lineStream)));
    size_t maxColorVal = static_cast<std::size_t>(std::stoull(nextPpmAsciiToken(file, lineStream)));

    if (maxColorVal == 0 || maxColorVal > 65535) {
        Logging::warn(false, "Bad PPM max color: ", filename);
        return Texture2D(0, 0, {});
    }

    double overMaxColorVal = 1.0 / maxColorVal;

    size_t dataSize = width * height;
    std::vector<Rgba8> pixelData;
    pixelData.reserve(dataSize);

    if (format == "P3") {
        while (pixelData.size() < dataSize) {
            std::string rToken = nextPpmAsciiToken(file, lineStream);
            std::string gToken = nextPpmAsciiToken(file, lineStream);
            std::string bToken = nextPpmAsciiToken(file, lineStream);

            if (rToken.empty() || gToken.empty() || bToken.empty()) break;

            std::uint8_t r = static_cast<std::uint8_t>(std::stod(rToken) * overMaxColorVal * 255.0);
            std::uint8_t g = static_cast<std::uint8_t>(std::stod(gToken) * overMaxColorVal * 255.0);
            std::uint8_t b = static_cast<std::uint8_t>(std::stod(bToken) * overMaxColorVal * 255.0);

            pixelData.push_back(Rgba8(r, g, b, 255));
        }
    } else { // P6
        bool isLong = maxColorVal > 255;


        while (pixelData.size() < dataSize) {
            std::uint16_t rToken = 0;
            if (!file.read(reinterpret_cast<char*>(&rToken), 1)) break;

            if (isLong) {
                std::uint16_t secondHalf = 0;
                if (!file.read(reinterpret_cast<char*>(&secondHalf), 1)) break;
                rToken = (rToken << 8) + secondHalf;
            }

            std::uint16_t gToken = 0;
            if (!file.read(reinterpret_cast<char*>(&gToken), 1)) break;

            if (isLong) {
                std::uint16_t secondHalf = 0;
                if (!file.read(reinterpret_cast<char*>(&secondHalf), 1)) break;
                gToken = (gToken << 8) + secondHalf;
            }

            std::uint16_t bToken = 0;
            if (!file.read(reinterpret_cast<char*>(&bToken), 1)) break;

            if (isLong) {
                std::uint16_t secondHalf = 0;
                if (!file.read(reinterpret_cast<char*>(&secondHalf), 1)) break;
                bToken = (bToken << 8) + secondHalf;
            }

            std::uint8_t r = static_cast<std::uint8_t>(rToken * overMaxColorVal * 255.0);
            std::uint8_t g = static_cast<std::uint8_t>(gToken * overMaxColorVal * 255.0);
            std::uint8_t b = static_cast<std::uint8_t>(bToken * overMaxColorVal * 255.0);

            pixelData.push_back(Rgba8(r, g, b, 255));
        }
    }

    if (pixelData.size() != dataSize) {
        Logging::warn(false, "Incomplete PPM data: ", filename);
    }

    return Texture2D(width, height, pixelData);
}

#endif
