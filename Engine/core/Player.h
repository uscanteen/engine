
#ifndef PLAYER_H
#define PLAYER_H

#include "raylib.h"

class CPlayer {
public:
    int iHealth = 100;

    Vector3 position = {0.0f, 1.0f, 0.0f};
    Vector3 velocity = {0.0f, 0.0f, 0.0f};
    Vector3 size = {2.0f, 2.0f, 2.0f};

    Color color = RED;
    float speed = 10.0f;

    CPlayer();

    void Update();
    void Draw();
};

#endif
