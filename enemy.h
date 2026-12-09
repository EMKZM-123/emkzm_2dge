#pragma once
#include <SDL2/SDL.h>

class Enemy {
public:
    float x, y;
    int size = 40;
    float speed = 120.0f;
    int hp = 2; // Takes 2 hits to destroy

    Enemy(float startX, float startY);
    void Update(float deltaTime, float targetX, float targetY);
    void Render(SDL_Renderer* renderer);
    SDL_Rect GetRect() const;
};
