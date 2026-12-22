#include "Renderer.h"
#include <SDL_image.h>
#include <iostream>
#include <cmath>

// Создаёт SDL-рендерер для окна.
Renderer::Renderer(SDL_Window* window) {

    // Создаем рендерер, привязанный к окну
    // -1 означает выбор первого подходящего видеодрайвера
    // Флаг ACCELERATED включает аппаратное ускорение (через видеокарту)
    // Флаг PRESENTVSYNC включает вертикальную синхронизацию (привязка к герцовке монитора)
    sdlRenderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);

    if (!sdlRenderer && window)
        sdlRenderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_SOFTWARE);
    if (!sdlRenderer) {
        std::cerr << "SDL_CreateRender Error: " << SDL_GetError() << "\n";
    } else {
        SDL_SetRenderDrawBlendMode(sdlRenderer, SDL_BLENDMODE_BLEND);
    }
}

// Освобождает SDL-рендерер.
Renderer::~Renderer() {
    if (sdlRenderer) {
        SDL_DestroyRenderer(sdlRenderer);
    }
}

// Очищает область отрисовки.
void Renderer::Clear() {
    // Устанавливаем цвет (RGBA). Здесь темно-синий цвет: R=30, G=30, B=50, Alpha=255
    SDL_SetRenderDrawColor(sdlRenderer, 30, 30, 50, 255);
    // Очищаем экран этим цветом
    SDL_RenderClear(sdlRenderer);
}

// Выводит готовый кадр на экран.
void Renderer::Present() {
    // показываем все что подготовили в буфере
    SDL_RenderPresent(sdlRenderer);
}

// Отрисовывает заполненный прямоугольник.
void Renderer::DrawRect(int x, int y, int w, int h, Uint8 r, Uint8 g, Uint8 b, Uint8 a) {
    // SDL_Rect — это встроенная структура SDL, хранящая позицию и размер
    SDL_Rect rect = {x, y, w, h};

    // Меняем цвет "кисти" на тот, что мы передали
    SDL_SetRenderDrawColor(sdlRenderer, r, g, b, a);

    //Рисуем заполненый прямоугольник
    SDL_RenderFillRect(sdlRenderer, &rect);
}

// Загружает изображение в SDL-текстуру.
SDL_Texture* Renderer::LoadTexture(const std::string& path) {
    //IMG_loadTexture сама читает PNG и сразу превращает его в текстуру для видиокарты
    SDL_Texture* texture = IMG_LoadTexture(sdlRenderer, path.c_str());
    if (!texture) {
        std::cerr << "Failed to load texture " << path << ": " << IMG_GetError() << "\n";
    }

    return texture;
}

// Отрисовывает текстуру или заданную часть изображения.
void Renderer::DrawTexture(SDL_Texture* texture, int x, int y, int w, int h, const Camera2D* camera) {
    if (!texture)
        return; // если текстура пустая

    DrawSprite(texture, nullptr, {x, y, w, h}, 0, SDL_FLIP_NONE, {255, 255, 255, 255}, camera);
}

// Отрисовывает текстуру или заданную часть изображения.
void Renderer::DrawTexture(SDL_Texture* texture, int srcX, int srcY, int srcW, int srcH, int destX, int destY,
                           int destW, int destH, const Camera2D* camera) {
    if (!texture)
        return;

    SDL_Rect srcRect{srcX, srcY, srcW, srcH};
    DrawSprite(texture, &srcRect, {destX, destY, destW, destH}, 0, SDL_FLIP_NONE, {255, 255, 255, 255},
               camera);
}

// Отрисовывает линию между двумя точками.
void Renderer::DrawLine(int x1, int y1, int x2, int y2, SDL_Color c) {
    SDL_SetRenderDrawColor(sdlRenderer, c.r, c.g, c.b, c.a);
    SDL_RenderDrawLine(sdlRenderer, x1, y1, x2, y2);
}

// Отрисовывает контур прямоугольника.
void Renderer::DrawOutline(SDL_Rect rect, SDL_Color c) {
    SDL_SetRenderDrawColor(sdlRenderer, c.r, c.g, c.b, c.a);
    SDL_RenderDrawRect(sdlRenderer, &rect);
}

// Отрисовывает окружность или заполненный круг.
void Renderer::DrawCircle(int x, int y, int radius, SDL_Color color, bool filled) {
    if (radius < 0)
        return;
    for (int row = -radius; row <= radius; ++row) {
        int dx = static_cast<int>(std::sqrt(double(radius) * radius - double(row) * row));
        if (filled)
            DrawLine(x - dx, y + row, x + dx, y + row, color);
        else {
            DrawLine(x - dx, y + row, x - dx, y + row, color);
            DrawLine(x + dx, y + row, x + dx, y + row, color);
        }
    }

    if (!filled)
        for (int col = -radius; col <= radius; ++col) {
            int dy = static_cast<int>(std::sqrt(double(radius) * radius - double(col) * col));
            DrawLine(x + col, y - dy, x + col, y - dy, color);
            DrawLine(x + col, y + dy, x + col, y + dy, color);
        }
}

// Рисует спрайт с преобразованием камеры, поворотом и цветом.
void Renderer::DrawSprite(SDL_Texture* texture, const SDL_Rect* src, SDL_Rect dst, double angle,
                          SDL_RendererFlip flip, SDL_Color tint, const Camera2D* camera) {
    if (!texture || !sdlRenderer)
        return;
    if (camera)
        dst = camera->WorldToScreen(dst);
    if (dst.w <= 0 || dst.h <= 0)
        return;
    Uint8 r = 255, g = 255, b = 255, a = 255;
    SDL_GetTextureColorMod(texture, &r, &g, &b);
    SDL_GetTextureAlphaMod(texture, &a);
    SDL_SetTextureColorMod(texture, r * tint.r / 255, g * tint.g / 255, b * tint.b / 255);
    SDL_SetTextureAlphaMod(texture, a * tint.a / 255);
    SDL_RenderCopyEx(sdlRenderer, texture, src, &dst, angle, nullptr, flip);
    SDL_SetTextureColorMod(texture, r, g, b);
    SDL_SetTextureAlphaMod(texture, a);
}
