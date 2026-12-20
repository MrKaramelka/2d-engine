#pragma once
#include <SDL.h>
#include <string>
#include <Camera2D.h>

class Renderer {
private:
    SDL_Renderer* sdlRenderer = nullptr;
public:
    Renderer(SDL_Window* window);
    ~Renderer();
    Renderer(const Renderer&) = delete;
    Renderer& operator=(const Renderer&) = delete;
    bool IsReady() const { return sdlRenderer != nullptr; }
    void DrawLine(int x1,int y1,int x2,int y2,SDL_Color color);
    void DrawOutline(SDL_Rect rect, SDL_Color color);
    void DrawCircle(int x,int y,int radius,SDL_Color color,bool filled = false);
    void DrawSprite(SDL_Texture* texture,const SDL_Rect* source,SDL_Rect destination,
                    double angle = 0,SDL_RendererFlip flip = SDL_FLIP_NONE,
                    SDL_Color tint = {255,255,255,255},const Camera2D* camera = nullptr);

    void Clear(); // Закрашивает экран фоновым цветом
    void Present(); // Выводит нарисованный кадр на экран

    void DrawRect(int x, int y, int w, int h, Uint8 r, Uint8 g, Uint8 b, Uint8 a = 255);

    //Новые методы для текстур:
    SDL_Texture* LoadTexture(const std::string& path);
    void DrawTexture(SDL_Texture* texture, int x, int y, int w, int h, const Camera2D* camera = nullptr);

    //новый метод (вырезет кусок картинки)
    void DrawTexture(SDL_Texture* texture, int srcX, int srcY, int srcW, int srcH, int dectX, int destY, int destW, int destH, const Camera2D* camera = nullptr);

    //создание текстур например(текст)
    SDL_Texture* CreateTexture(SDL_Surface* surface) {
        return SDL_CreateTextureFromSurface(sdlRenderer, surface);
    }
};