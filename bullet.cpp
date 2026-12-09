#include "Bullet.h"

Bullet::Bullet(float startX, float startY, float dirX, float dirY, float speed) {
    x = startX;
    y = startY;
    vx = dirX * speed;
    vy = dirY * speed;
}

void Bullet::Update(float deltaTime) {
    x += vx * deltaTime;
    y += vy * deltaTime;
}

void Bullet::Render(SDL_Renderer* renderer) {
    SDL_Rect rect = { (int)x, (int)y, size, size };
    SDL_SetRenderDrawColor(renderer, 255, 220, 50, 255);
    SDL_RenderFillRect(renderer, &rect);
}

bool Bullet::IsOffScreen(int screenW, int screenH) const {
    return (x < -size || x > screenW + size || y < -size || y > screenH + size);
}
