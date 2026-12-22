#include "QuestApp.h"
#include <SDL.h>
#include <string>

// Точка входа: выбирает обычный запуск или режим автоматической проверки.
int main(int argc, char** argv) {
    const bool test = argc > 1 && std::string(argv[1]) == "--self-test";

    // В тестовом режиме SDL работает без реального окна и аудиоустройства.
    if (test) {
        SDL_setenv("SDL_VIDEODRIVER", "dummy", 1);
        SDL_setenv("SDL_AUDIODRIVER", "dummy", 1);
    }

    return RunQuest(test);
}
