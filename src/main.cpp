#include "core/game_config.h"
#include "core/game_engine.h"

// int main(int argc, char **argv)
// └── seeds rng, parses optional --demo-test flag, initializes GameEngine, and runs loop
int main(int argc, char **argv) {
    // seed standard random generator with current time
    std::srand(static_cast<unsigned int>(std::time(nullptr)));

    GameEngine game_engine;

    // enable live scripted demo mode when requested for automated visual testing
    if (argc >= 3 && std::strcmp(argv[1], "--demo-test") == 0) {
        game_engine.enableDemoMode(argv[2]);
    }

    if (!game_engine.initialize()) {
        return 1;
    }

    game_engine.run();
    return 0;
}
