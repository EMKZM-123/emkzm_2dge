#include "Enemy.h"
#include <cmath>

Enemy::Enemy(float startX, float startY) : x(startX), y(startY) {}

void Enemy::Update(float deltaTime, float targetX, float targetY) {
    float dx = targetX - x;
    float dy = targetY - y;
    float length = std::sqrt(dx * dx + dy * dy);

    if (length > 0.0f) {
        x += (dx / length) * speed * deltaTime;
        y += (dy / length) * speed * deltaTime;
    }
}

void Enemy::Render(SDL_Renderer* renderer) {
    SDL_Rect rect = GetRect();
    // Red color shifts slightly brighter when damaged
    if (hp == 2) {
        SDL_SetRenderDrawColor(renderer, 220, 50, 60, 255);
    } else {
        SDL_SetRenderDrawColor(renderer, 255, 130, 80, 255);
    }
    SDL_RenderFillRect(renderer, &rect);
}

SDL_Rect Enemy::GetRect() const {
    return { (int)x, (int)y, size, size };
}
