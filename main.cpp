#include "Engine.h"

int main(int argc, char* argv[]) {
    Engine engine;
    if (engine.Init("My 2D Engine", 800, 600)) {
        engine.Run();
    }
    return 0;
}
