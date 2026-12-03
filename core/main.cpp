#include "raylib.h"
#include "Procedural.h"
#include "Player.h"
#include "Item.h"

#include <vector>
#include <cstddef>

int main(void)
{
    CPlayer cplayer;

    InitWindow(800, 450, "engine");
    SetTargetFPS(60);

    Camera camera = {};
    camera.position = { 0.0f, 8.0f, 12.0f };
    camera.target = cplayer.position;
    camera.up = { 0.0f, 1.0f, 0.0f };
    camera.fovy = 60.0f;
    camera.projection = CAMERA_PERSPECTIVE;

    const float chunkSize = 20.0f;
    std::vector<Chunk> chunks;

    for (int z = 0; z < 4; z++) {
        for (int x = 0; x < 4; x++) {
            chunks.push_back({
                { (x - 1.5f) * chunkSize, 0.0f, (z - 1.5f) * chunkSize },
                chunkSize,
                {},
                {},
                {}
            });
        }
    }

    GenerateTrees(chunks);
    GenerateGrass(chunks, 90);
    GenerateMountains(chunks);

    int treeCount = 0;
    int grassCount = 0;
    int mountainCount = 0;

    for (const Chunk& chunk : chunks) {
        treeCount += static_cast<int>(chunk.trees.size());
        grassCount += static_cast<int>(chunk.grass.size());
        mountainCount += static_cast<int>(chunk.mountains.size());
    }

    CItem::items.push_back(CItem("item_food", { 3.0f, GetTerrainHeight(3.0f, 3.0f) + 1.0f, 3.0f }));
    CItem::items.push_back(CItem("item_weapon", { -3.0f, GetTerrainHeight(-3.0f, 3.0f) + 1.0f, 3.0f }));
    CItem::items.push_back(CItem("item_armor", { 0.0f, GetTerrainHeight(0.0f, -5.0f) + 1.0f, -5.0f }));

    while (!WindowShouldClose())
    {
        cplayer.Update();

        camera.target = cplayer.position;
        camera.position = {
            cplayer.position.x,
            cplayer.position.y + 8.0f,
            cplayer.position.z + 12.0f
        };

        BeginDrawing();
        ClearBackground(SKYBLUE);

        BeginMode3D(camera);

        for (std::size_t i = 0; i < chunks.size(); i++) {
            const Chunk& chunk = chunks[i];

            Color ground = ((i % 2) ^ ((i / 4) % 2))
                ? Color{ 82, 158, 66, 255 } : Color{ 70, 142, 56, 255 };

            float centerY = GetTerrainHeight(chunk.worldPos.x, chunk.worldPos.z);
            DrawPlane({ chunk.worldPos.x, centerY, chunk.worldPos.z }, { chunk.size, chunk.size }, ground);

            for (const Mountain& mountain : chunk.mountains) {
                DrawMountain(mountain);
            }

            for (const GrassBlade& blade : chunk.grass) {
                DrawGrassBlade(blade);
            }

            for (const Tree& tree : chunk.trees) {
                float trunkH = 2.0f * tree.scale;
                float foliageH = 2.4f * tree.scale;

                DrawCylinder(
                    { tree.position.x, tree.position.y + trunkH * 0.5f, tree.position.z },
                    0.25f * tree.scale, 0.35f * tree.scale, trunkH, 8, BROWN
                );

                DrawCylinder(
                    { tree.position.x, tree.position.y + trunkH + foliageH * 0.5f, tree.position.z },
                    0.0f, 1.2f * tree.scale, foliageH, 8, DARKGREEN
                );
            }
        }

        cplayer.Draw();
        CItem::DrawAll();

        EndMode3D();

        DrawText(TextFormat("Trees: %d", treeCount), 10, 10, 20, DARKGRAY);
        DrawText(TextFormat("Grass: %d", grassCount), 10, 34, 20, DARKGRAY);
        DrawText(TextFormat("Mountains: %d", mountainCount), 10, 58, 20, DARKGRAY);
        DrawText(TextFormat("Items: %d", static_cast<int>(CItem::items.size())),
                 10, 82, 20, DARKGRAY);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}