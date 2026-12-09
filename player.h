#pragma once
#include <SDL2/SDL.h>
#include <vector>
#include "Bullet.h"

class Player {
public:
    float x, y;
    int size = 50;
    float speed = 300.0f;
    float shootCooldown = 0.2f;
    float shootTimer = 0.0f;

    Player(float startX, float startY);
    void Update(float deltaTime, const Uint8* keys, std::vector<Bullet>& bullets);
    void Render(SDL_Renderer* renderer);
};
