#pragma once
#include <SDL2/SDL.h>
#include <vector>
#include "Player.h"
#include "Bullet.h"
#include "Enemy.h"

class Engine {
private:
    SDL_Window* window = nullptr;
    SDL_Renderer* renderer = nullptr;
    bool isRunning = false;

    Player player;
    std::vector<Bullet> bullets;
    std::vector<Enemy> enemies;
    float spawnTimer = 0.0f;

    void HandleEvents();
    void Update(float deltaTime);
    void Render();
    void SpawnEnemy();

public:
    Engine();
    ~Engine();
    bool Init(const char* title, int width, int height);
    void Run();
};
