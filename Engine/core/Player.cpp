#include "Player.h"
#include "raylib.h"

CPlayer::CPlayer() {
    iHealth = 100;
    position = {0.0f, 1.0f, 0.0f};
    velocity = {0.0f, 0.0f, 0.0f};
    size = {2.0f, 2.0f, 2.0f};
    color = RED;
    speed = 10.0f;
}

void CPlayer::Update() {
    float deltaTime = GetFrameTime();

    // Movement
    if (IsKeyDown(KEY_W))
        position.z -= speed * deltaTime;

    if (IsKeyDown(KEY_S))
        position.z += speed * deltaTime;

    if (IsKeyDown(KEY_A))
        position.x -= speed * deltaTime;

    if (IsKeyDown(KEY_D))
        position.x += speed * deltaTime;
}

void CPlayer::Draw() {
    DrawCube(position, size.x, size.y, size.z, color);
    DrawCubeWires(position, size.x, size.y, size.z, BLACK);
}