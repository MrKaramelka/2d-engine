#pragma once
#include <SDL.h>
#include <string>

class Renderer {
private:
    SDL_Renderer* sdlRenderer = nullptr;
public:
    Renderer(SDL_Window* window);
    ~Renderer();

    void Clear(); // Закрашивает экран фоновым цветом
    void Present(); // Выводит нарисованный кадр на экран

    void DrawRect(int x, int y, int w, int h, Uint8 r, Uint8 g, Uint8 b, Uint8 a = 255);

    //Новые методы для текстур:
    SDL_Texture* LoadTexture(const std::string& path);
    void DrawTexture(SDL_Texture* texture, int x, int y, int w, int h);
};