#pragma once
#include <SDL.h>

class Renderer {
private:
    SDL_Renderer* sdlRenderer = nullptr;
public:
    Renderer(SDL_Window* window);
    ~Renderer();

    void Clear(); // Закрашивает экран фоновым цветом
    void Present(); // Выводит нарисованный кадр на экран
};