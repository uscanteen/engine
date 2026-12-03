#include "raylib.h"
#include "Item.h"

// i don't what the hell is happening here but ok

std::vector<CItem> CItem::items;

CItem::CItem(std::string itemType, Vector3 pos) {
    type = itemType;
    position = pos;
    size = {1.0f, 1.0f, 1.0f};
    color = RED;
}

void CItem::Draw() {
    DrawCube(position, size.x, size.y, size.z, color);
    DrawCubeWires(position, size.x, size.y, size.z, BLACK);
}

void CItem::DrawAll() {
    for (CItem& item : items) {
        item.Draw();
    }
}