#ifndef PROCEDURAL_H
#define PROCEDURAL_H

#include "raylib.h"
#include <vector>


struct Tree {
    Vector3 position; // tree's position in world space
};

struct Chunk {
    Vector3 worldPos; // center of the chunk, y is ground height
    float size;
    std::vector<Tree> trees;
};

inline void GenerateTrees(std::vector<Chunk>& chunks) {
    int iAmountOfTrees = 3;

    // for each chunk generate a tree 3 times
    for (Chunk& chunk : chunks) {
        chunk.trees.clear();

        for (int i = 0; i < iAmountOfTrees; i++) {
            float randomX = chunk.worldPos.x + static_cast<float>(GetRandomValue(0, static_cast<int>(chunk.size))) - chunk.size / 2.0f;
            float randomZ = chunk.worldPos.z + static_cast<float>(GetRandomValue(0, static_cast<int>(chunk.size))) - chunk.size / 2.0f;

            chunk.trees.push_back({ { randomX, chunk.worldPos.y, randomZ } });
        }
    }
}

#endif
