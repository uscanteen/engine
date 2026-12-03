#pragma once

#include "raylib.h"
#include <vector>
#include <string>

class CItem {
public:
    Vector3 position;
    Vector3 size;
    Color color;
    std::string type;

    CItem(std::string itemType, Vector3 pos);

    void Draw();

    static std::vector<CItem> items;
    static void DrawAll();
};