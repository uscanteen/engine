#ifndef PROCEDURAL_H
#define PROCEDURAL_H

// fuck comments i hate this

#include "raylib.h"
#include "raymath.h"
#include <vector>
#include <cmath>

// wow a tree. suprising.
struct Tree {
    Vector3 position;
    float scale;
};

struct GrassBlade {
    Vector3 position;
    float height;
    float width;
    float yaw;
    Color color;
};

struct Mountain {
    Vector3 position;
    float baseRadius;
    float height;
    int sides;
    Color rockColor;
    bool hasSnowCap;
};

struct Chunk {
    Vector3 worldPos;
    float size;
    std::vector<Tree> trees;
    std::vector<GrassBlade> grass;
    std::vector<Mountain> mountains;
};

inline float GetTerrainHeight(float x, float z) {
    float h1 = sinf(x * 0.06f) * cosf(z * 0.06f) * 1.4f;
    float h2 = sinf((x + z) * 0.13f) * 0.55f;
    float h3 = cosf(x * 0.22f - z * 0.17f) * 0.25f;
    return h1 + h2 + h3;
}

inline void GenerateTrees(std::vector<Chunk>& chunks) {
    int iAmountOfTrees = 3;

    for (Chunk& chunk : chunks) {
        chunk.trees.clear();

        float halfSize = chunk.size * 0.5f;
        for (int i = 0; i < iAmountOfTrees; i++) {
            float x = chunk.worldPos.x + static_cast<float>(GetRandomValue(0, static_cast<int>(chunk.size))) - halfSize;
            float z = chunk.worldPos.z + static_cast<float>(GetRandomValue(0, static_cast<int>(chunk.size))) - halfSize;
            float y = GetTerrainHeight(x, z);
            float scale = static_cast<float>(GetRandomValue(80, 130)) / 100.0f;

            chunk.trees.push_back({ { x, y, z }, scale });
        }
    }
}

inline void GenerateGrass(std::vector<Chunk>& chunks, int bladesPerChunk = 90) {
    Color grassPalette[] = {
        { 58, 145, 52, 255 },
        { 76, 168, 62, 255 },
        { 46, 122, 44, 255 },
        { 95, 180, 70, 255 }
    };

    for (Chunk& chunk : chunks) {
        chunk.grass.clear();

        float halfSize = chunk.size * 0.5f;
        for (int i = 0; i < bladesPerChunk; i++) {
            float x = chunk.worldPos.x + static_cast<float>(GetRandomValue(0, static_cast<int>(chunk.size))) - halfSize;
            float z = chunk.worldPos.z + static_cast<float>(GetRandomValue(0, static_cast<int>(chunk.size))) - halfSize;
            float y = GetTerrainHeight(x, z);

            float height = static_cast<float>(GetRandomValue(45, 95)) / 100.0f;
            float width  = static_cast<float>(GetRandomValue(14, 26)) / 100.0f;
            float yaw    = static_cast<float>(GetRandomValue(0, 360)) * DEG2RAD;
            Color col    = grassPalette[GetRandomValue(0, 3)];

            chunk.grass.push_back({ { x, y, z }, height, width, yaw, col });
        }
    }
}

inline void GenerateMountains(std::vector<Chunk>& chunks) {
    Color rockPalette[] = {
        { 110, 106, 102, 255 },
        { 128, 122, 116, 255 },
        { 92, 90, 94, 255 }
    };

    for (Chunk& chunk : chunks) {
        chunk.mountains.clear();

        float distFromOrigin = sqrtf(chunk.worldPos.x * chunk.worldPos.x + chunk.worldPos.z * chunk.worldPos.z);
        if (distFromOrigin < 14.0f) continue;

        if (GetRandomValue(0, 100) < 45) {
            int count = GetRandomValue(1, 2);
            float halfSize = chunk.size * 0.4f;

            for (int m = 0; m < count; m++) {
                float x = chunk.worldPos.x + static_cast<float>(GetRandomValue(0, static_cast<int>(halfSize * 2.0f))) - halfSize;
                float z = chunk.worldPos.z + static_cast<float>(GetRandomValue(0, static_cast<int>(halfSize * 2.0f))) - halfSize;
                float y = GetTerrainHeight(x, z);

                float baseRadius = static_cast<float>(GetRandomValue(45, 85)) / 10.0f; // 4.5m to 8.5m
                float height     = static_cast<float>(GetRandomValue(60, 135)) / 10.0f; // 6.0m to 13.5m
                int sides        = GetRandomValue(6, 9);
                Color rockCol    = rockPalette[GetRandomValue(0, 2)];
                bool snowCap     = (height >= 9.5f);

                // Sink slightly (-0.4f) so sloped terrain never exposes gaps under the base
                chunk.mountains.push_back({ { x, y - 0.4f, z }, baseRadius, height, sides, rockCol, snowCap });
            }
        }
    }
}

inline void DrawGrassBlade(const GrassBlade& blade) {
    Vector3 forward = { sinf(blade.yaw), 0.0f, cosf(blade.yaw) };
    Vector3 right   = { cosf(blade.yaw), 0.0f, -sinf(blade.yaw) };

    float halfW = blade.width * 0.5f;
    Vector3 baseLeft  = Vector3Add(blade.position, Vector3Scale(right, -halfW));
    Vector3 baseRight = Vector3Add(blade.position, Vector3Scale(right, halfW));
    Vector3 tip       = {
        blade.position.x + forward.x * 0.15f,
        blade.position.y + blade.height,
        blade.position.z + forward.z * 0.15f
    };

    DrawTriangle3D(baseLeft, baseRight, tip, blade.color);
    DrawTriangle3D(baseRight, baseLeft, tip, blade.color);
}

inline void DrawMountain(const Mountain& m) {
    DrawCylinder(m.position, 0.0f, m.baseRadius, m.height, m.sides, m.rockColor);

    if (m.hasSnowCap) {
        float capRatio = 0.28f;
        float capHeight = m.height * capRatio;
        float capBaseRadius = m.baseRadius * capRatio;
        Vector3 capPos = {
            m.position.x,
            m.position.y + (m.height - capHeight),
            m.position.z
        };
        DrawCylinder(capPos, 0.0f, capBaseRadius, capHeight, m.sides, RAYWHITE);
    }
}

#endif