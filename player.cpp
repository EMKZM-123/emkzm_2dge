#include "Player.h"

Player::Player(float startX, float startY) : x(startX), y(startY) {}

void Player::Update(float deltaTime, const Uint8* keys, std::vector<Bullet>& bullets) {
    // 1. Movement (WASD + Shift)
    float currentSpeed = (keys[SDL_SCANCODE_LSHIFT] || keys[SDL_SCANCODE_RSHIFT]) ? speed * 2.0f : speed;
    if (keys[SDL_SCANCODE_W]) y -= currentSpeed * deltaTime;
    if (keys[SDL_SCANCODE_S]) y += currentSpeed * deltaTime;
    if (keys[SDL_SCANCODE_A]) x -= currentSpeed * deltaTime;
    if (keys[SDL_SCANCODE_D]) x += currentSpeed * deltaTime;

    // Keep inside 800x600 screen
    if (x < 0) x = 0;
    if (x > 800 - size) x = 800 - size;
    if (y < 0) y = 0;
    if (y > 600 - size) y = 600 - size;

    // 2. Shooting (Arrow keys)
    shootTimer -= deltaTime;
    if (shootTimer <= 0.0f) {
        float dirX = 0.0f, dirY = 0.0f;
        if (keys[SDL_SCANCODE_UP])    dirY = -1.0f;
        if (keys[SDL_SCANCODE_DOWN])  dirY =  1.0f;
        if (keys[SDL_SCANCODE_LEFT])  dirX = -1.0f;
        if (keys[SDL_SCANCODE_RIGHT]) dirX =  1.0f;

        if (dirX != 0.0f || dirY != 0.0f) {
            bullets.emplace_back(x + 20.0f, y + 20.0f, dirX, dirY, 600.0f);
            shootTimer = shootCooldown;
        }
    }
}

void Player::Render(SDL_Renderer* renderer) {
    SDL_Rect rect = { (int)x, (int)y, size, size };
    SDL_SetRenderDrawColor(renderer, 0, 200, 120, 255);
    SDL_RenderFillRect(renderer, &rect);
}
