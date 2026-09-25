#include <SDL.h>
#include <iostream>

int main(int argc, char* argv[]) {

    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        std::cerr << "SDL_Init failed: " << SDL_GetError() << "\n";
        return 1;
    }

    //Создаем окно: заголовок, позиция, оазмер, флаги
    SDL_Window* window = SDL_CreateWindow(
        "2D Engine - Egor",
        SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
        1280, 720,
        SDL_WINDOW_SHOWN
    );

    if (!window) {
        std::cerr << "SDL_CreateWindow failed: " << SDL_GetError() << "\n";
        SDL_Quit();
        return 1;
    }

    std::cout << "Window created. Press Escape or close to exit.\n";

    bool running = true;
    SDL_Event event;

    //Главный цикл
    while (running) {
        //обрабатываем события
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                running = false;
            }
            else if (event.type == SDL_KEYDOWN) {
                if (event.key.keysym.sym == SDLK_ESCAPE) {
                    running = false;
                }
            }
        }
        SDL_Delay(16); // пауза 16мс (~60 FPS)
    }

    SDL_DestroyWindow(window);
    SDL_Quit();

    std::cout << "By! \n";

    return 0;
}