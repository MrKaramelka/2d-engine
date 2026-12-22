#include "Window.h"
#include <SDL_image.h>
#include <iostream>

// Создаёт окно и инициализирует необходимые подсистемы SDL.
Window::Window(const std::string& title, int width, int height) {
    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        std::cerr << "SDL_Init Error: " << SDL_GetError() << "\n";
        isRunning = false;
        return;
    }

    window = SDL_CreateWindow(title.c_str(), SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, width, height,
                              SDL_WINDOW_SHOWN);

    //дял работы с png
    if (IMG_Init(IMG_INIT_PNG) == 0) {
        std::cerr << "IMG_Init Error: " << IMG_GetError() << "\n";
        isRunning = false;
    }

    if (!window) {
        std::cerr << "SDL_CreateWindow Error: " << SDL_GetError() << "\n";
        isRunning = false;
    }
    // Инициализируем таймер
    lastTime = SDL_GetPerformanceCounter();
}

// Уничтожает окно и освобождает системные ресурсы.
Window::~Window() {
    IMG_Quit();

    if (window) {
        SDL_DestroyWindow(window);
    }

    SDL_Quit();
}

// Обрабатывает очередь событий окна.
bool Window::ProcessEvents(const std::function<void(const SDL_Event&)>& onEvent) {
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        if (event.type == SDL_QUIT) {
            isRunning = false;
        } else if (event.type == SDL_KEYDOWN) {
            if (event.key.keysym.sym == SDLK_ESCAPE) {
                isRunning = false;
            }
        }

        if (onEvent) {
            onEvent(event);
        }
    }

    return isRunning;
}

// Обновляет данные времени кадра.
void Window::Tick() {
    // Подсчет Delta Time (dt)
    Uint64 currentTime = SDL_GetPerformanceCounter();
    deltaTime = (currentTime - lastTime) / (float)SDL_GetPerformanceFrequency();

    // Временное ограничение кадров (~60 FPS)
    if (deltaTime < 0.016f) {
        SDL_Delay(static_cast<Uint32>((0.016f - deltaTime) * 1000.0f));
        currentTime = SDL_GetPerformanceCounter();
        deltaTime = (currentTime - lastTime) / (float)SDL_GetPerformanceFrequency();
    }

    lastTime = currentTime;
}
