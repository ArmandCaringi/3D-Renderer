#ifndef IMPORT_OBJ_HPP
#define IMPORT_OBJ_HPP

#include <cstddef>
#include <fstream>
#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>

#include "../misc/Logging.hpp"
#include "../rendering/Mesh.hpp"

struct ObjVertexKey {
    int position = -1;
    int texCoord = -1;
    int normal = -1;

    bool operator==(const ObjVertexKey &other) const {
        return position == other.position
            && texCoord == other.texCoord
            && normal == other.normal;
    }
};

struct ObjVertexKeyHash {
    std::size_t operator()(const ObjVertexKey &vertex) const {
        const std::size_t h1 = std::hash<int>{}(vertex.position);
        const std::size_t h2 = std::hash<int>{}(vertex.texCoord);
        const std::size_t h3 = std::hash<int>{}(vertex.normal);

        std::size_t seed = h1;
        seed ^= h2 + 0x9e3779b9 + (seed << 6) + (seed >> 2);
        seed ^= h3 + 0x9e3779b9 + (seed << 6) + (seed >> 2);

        return seed;
    }
};

inline ObjVertexKey parseFaceVertex(const std::string &faceVertex) {
    ObjVertexKey key;

    std::istringstream stream(faceVertex);
    std::string token;

    for (unsigned char component = 0; std::getline(stream, token, '/'); component++) {
        if (component > 2) {
            return ObjVertexKey();
        }

        if (token.empty()) {
            continue;
        }

        switch (component) {
            case 0:
                key.position = std::stoi(token);
                break;

            case 1:
                key.texCoord = std::stoi(token);
                break;

            case 2:
                key.normal = std::stoi(token);
                break;
        }
    }

    return key;
}

inline Mesh importObj(const std::string &filename, const bool flipHandedness, const Vec4 &color = Vec4(1.0, 1.0, 1.0, 1.0)) {
    Mesh mesh({}, {});

    std::vector<Vec3> vertexPositions;
    std::vector<Vec2> textureCoordinates;
    std::vector<Vec3> normals;

    bool hasNormals = false;

    std::unordered_map<ObjVertexKey, std::size_t, ObjVertexKeyHash> vertexMap;

    std::ifstream file(filename);

    if (!file.is_open()) {
        Logging::warn(false, "OBJ open fail: ", filename);
        return mesh;
    }

    std::string line;

    while (std::getline(file, line)) {
        std::istringstream lineStream(line);

        std::string entryType;

        if (!(lineStream >> entryType)) {
            continue;
        }

        if (!entryType.empty() && entryType[0] == '#') {
            continue;
        }

        std::string token;
        std::vector<std::string> entryData;

        while (lineStream >> token) {
            if (!token.empty() && token[0] == '#') {
                break;
            }

            entryData.push_back(token);
        }

        if (entryType == "v") {
            if (entryData.size() < 3) {
                continue;
            }

            vertexPositions.push_back(Vec3(
                std::stod(entryData[0]),
                std::stod(entryData[1]),
                flipHandedness ? -std::stod(entryData[2]) : std::stod(entryData[2])
            ));

            continue;
        }

        if (entryType == "vt") {
            if (entryData.size() < 2) {
                continue;
            }

            textureCoordinates.push_back(Vec2(
                std::stod(entryData[0]),
                std::stod(entryData[1])
            ));

            continue;
        }

        if (entryType == "vn") {
            if (entryData.size() < 3) {
                continue;
            }

            normals.push_back(Vec3(
                std::stod(entryData[0]),
                std::stod(entryData[1]),
                flipHandedness ? -std::stod(entryData[2]) : std::stod(entryData[2])
            ));

            hasNormals = true;

            continue;
        }

        if (entryType != "f") {
            continue;
        }

        std::vector<std::size_t> faceIndices;
        faceIndices.reserve(entryData.size());

        for (const std::string &entry : entryData) {
            ObjVertexKey key = parseFaceVertex(entry);

            if (key.normal == -1) {
                key.normal = static_cast<int>(mesh.vertices.size());
            }

            if (key.position <= 0) {
                Logging::warn(false, "Unsupported OBJ face index: ", filename);
                continue;
            }

            const std::size_t positionIndex =
                static_cast<std::size_t>(key.position - 1);

            if (positionIndex >= vertexPositions.size()) {
                Logging::warn(false, "OBJ position out of range: ", filename);
                continue;
            }

            const auto found = vertexMap.find(key);

            if (found != vertexMap.end()) {
                faceIndices.push_back(found->second);
                continue;
            }

            Vec2 texCoord(0.0, 0.0);
            Vec3 normal(0.0, 0.0, 0.0);

            if (key.texCoord > 0) {
                const std::size_t texCoordIndex =
                    static_cast<std::size_t>(key.texCoord - 1);

                if (texCoordIndex < textureCoordinates.size()) {
                    texCoord = textureCoordinates[texCoordIndex];
                } else {
                    Logging::warn(false, "OBJ texcoord out of range: ", filename);
                }
            }

            if (key.normal > 0) {
                const std::size_t normalIndex =
                    static_cast<std::size_t>(key.normal - 1);

                if (normalIndex < normals.size()) {
                    normal = normals[normalIndex];
                } else {
                    Logging::warn(false, "OBJ normal out of range: ", filename);
                }
            }

            const std::size_t newIndex = mesh.vertices.size();

            mesh.vertices.push_back(VertexIn(
                vertexPositions[positionIndex],
                normal,
                texCoord,
                color
            ));

            vertexMap.emplace(key, newIndex);
            faceIndices.push_back(newIndex);
        }

        if (faceIndices.size() < 3) {
            Logging::warn(false, "OBJ face has fewer than 3 vertices: ", filename);
            continue;
        }

        if (flipHandedness) for (std::size_t i = 1; i + 1 < faceIndices.size(); i++) {
            mesh.triangles.push_back(Triangle<std::size_t>(
                faceIndices[0],
                faceIndices[i + 1],
                faceIndices[i]
            ));
        } 
        else for (std::size_t i = 1; i + 1 < faceIndices.size(); i++) {
            mesh.triangles.push_back(Triangle<std::size_t>(
                faceIndices[0],
                faceIndices[i],
                faceIndices[i + 1]
            ));
        }
    }

    if (!hasNormals) {
        std::vector<Vec3> generatedNormals(mesh.vertices.size());

        for (const auto &triangle : mesh.triangles) {
            Vec3 &a = mesh.vertices[triangle.a].position;
            Vec3 &b = mesh.vertices[triangle.b].position;
            Vec3 &c = mesh.vertices[triangle.c].position;

            Vec3 edge1 = b - a;
            Vec3 edge2 = c - a;

            Vec3 faceNormal = edge1.cross(edge2);

            generatedNormals[triangle.a] = generatedNormals[triangle.a] + faceNormal;
            generatedNormals[triangle.b] = generatedNormals[triangle.b] + faceNormal;
            generatedNormals[triangle.c] = generatedNormals[triangle.c] + faceNormal;
        }

        for (std::size_t i = 0; i < mesh.vertices.size(); i++) {
            mesh.vertices[i].normal =
                generatedNormals[i].normalized();
        }
    }

    mesh.recalculateBounds();

    return mesh;
}

#endif