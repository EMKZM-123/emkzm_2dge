#include "Engine.h"
#include <iostream>
#include <cstdlib>
#include <ctime>

Engine::Engine() : player(375.0f, 275.0f) {
    std::srand((unsigned int)std::time(nullptr));
}

Engine::~Engine() {
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
}

bool Engine::Init(const char* title, int width, int height) {
    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        std::cout << "SDL Error: " << SDL_GetError() << std::endl;
        return false;
    }
    window = SDL_CreateWindow(title, SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, width, height, SDL_WINDOW_SHOWN);
    renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
    isRunning = true;
    return true;
}

void Engine::Run() {
    Uint64 lastTime = SDL_GetPerformanceCounter();

    while (isRunning) {
        Uint64 currentTime = SDL_GetPerformanceCounter();
        float deltaTime = (float)(currentTime - lastTime) / (float)SDL_GetPerformanceFrequency();
        lastTime = currentTime;

        HandleEvents();
        Update(deltaTime);
        Render();
    }
}

void Engine::HandleEvents() {
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        if (event.type == SDL_QUIT) isRunning = false;
        if (event.type == SDL_KEYDOWN && event.key.keysym.sym == SDLK_ESCAPE) isRunning = false;
    }
}

void Engine::SpawnEnemy() {
    // Spawn on one of the 4 screen edges
    int side = std::rand() % 4;
    float x = 0.0f, y = 0.0f;

    if (side == 0) { x = (float)(std::rand() % 800); y = -40.0f; }        // Top
    else if (side == 1) { x = (float)(std::rand() % 800); y = 600.0f; }   // Bottom
    else if (side == 2) { x = -40.0f; y = (float)(std::rand() % 600); }   // Left
    else { x = 800.0f; y = (float)(std::rand() % 600); }                  // Right

    enemies.emplace_back(x, y);
}

void Engine::Update(float deltaTime) {
    const Uint8* keys = SDL_GetKeyboardState(NULL);
    player.Update(deltaTime, keys, bullets);

    // 1. Spawn a new enemy every 1.5 seconds
    spawnTimer -= deltaTime;
    if (spawnTimer <= 0.0f) {
        SpawnEnemy();
        spawnTimer = 1.5f;
    }

    // 2. Update bullets
    for (int i = 0; i < (int)bullets.size(); ) {
        bullets[i].Update(deltaTime);
        if (bullets[i].IsOffScreen(800, 600)) {
            bullets.erase(bullets.begin() + i);
        } else {
            i++;
        }
    }

    // 3. Update enemies & check AABB collisions
    SDL_Rect playerRect = { (int)player.x, (int)player.y, player.size, player.size };

    for (int i = 0; i < (int)enemies.size(); ) {
        enemies[i].Update(deltaTime, player.x, player.y);
        SDL_Rect enemyRect = enemies[i].GetRect();

        // Check if enemy touches the player (resets player to center)
        if (SDL_HasIntersection(&enemyRect, &playerRect)) {
            player.x = 375.0f;
            player.y = 275.0f;
            enemies.clear();
            bullets.clear();
            return;
        }

        // Check if any bullet hits this enemy
        bool enemyDestroyed = false;
        for (int j = 0; j < (int)bullets.size(); ) {
            SDL_Rect bulletRect = { (int)bullets[j].x, (int)bullets[j].y, bullets[j].size, bullets[j].size };

            if (SDL_HasIntersection(&bulletRect, &enemyRect)) {
                bullets.erase(bullets.begin() + j); // Remove bullet
                enemies[i].hp--;

                if (enemies[i].hp <= 0) {
                    enemies.erase(enemies.begin() + i); // Destroy enemy
                    enemyDestroyed = true;
                }
                break;
            } else {
                j++;
            }
        }

        if (!enemyDestroyed) {
            i++;
        }
    }
}

void Engine::Render() {
    SDL_SetRenderDrawColor(renderer, 30, 30, 35, 255);
    SDL_RenderClear(renderer);

    for (auto& b : bullets) b.Render(renderer);
    for (auto& e : enemies) e.Render(renderer);
    player.Render(renderer);

    SDL_RenderPresent(renderer);
}
