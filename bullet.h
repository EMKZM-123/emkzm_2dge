#pragma once
#include <SDL2/SDL.h>

class Bullet {
public:
    float x, y;
    float vx, vy;
    int size = 10;

    Bullet(float startX, float startY, float dirX, float dirY, float speed);
    void Update(float deltaTime);
    void Render(SDL_Renderer* renderer);
    bool IsOffScreen(int screenW, int screenH) const;
};