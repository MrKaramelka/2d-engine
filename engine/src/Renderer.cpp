#include "Renderer.h"
#include <SDL_image.h>
#include <iostream>

Renderer::Renderer(SDL_Window* window) {

    // Создаем рендерер, привязанный к окну
    // -1 означает выбор первого подходящего видеодрайвера
    // Флаг ACCELERATED включает аппаратное ускорение (через видеокарту)
    // Флаг PRESENTVSYNC включает вертикальную синхронизацию (привязка к герцовке монитора)
    sdlRenderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);

    if (!sdlRenderer) {
        std::cerr <<  "SDL_CreateRender Error: " << SDL_GetError() << "\n";
    }
    else {
        SDL_SetRenderDrawBlendMode(
            sdlRenderer,
            SDL_BLENDMODE_BLEND
        );
    }
}

Renderer::~Renderer() {
    if (sdlRenderer) {
        SDL_DestroyRenderer(sdlRenderer);
    }
}

void Renderer::Clear() {
    // Устанавливаем цвет (RGBA). Здесь темно-синий цвет: R=30, G=30, B=50, Alpha=255
    SDL_SetRenderDrawColor(sdlRenderer, 30, 30, 50, 255);
    // Очищаем экран этим цветом
    SDL_RenderClear(sdlRenderer);
}

void Renderer::Present() {
    // показываем все что подготовили в буфере
    SDL_RenderPresent(sdlRenderer);
}

void Renderer::DrawRect(int x, int y, int w, int h, Uint8 r, Uint8 g, Uint8 b, Uint8 a) {
    // SDL_Rect — это встроенная структура SDL, хранящая позицию и размер
    SDL_Rect rect = {x, y, w, h};

    // Меняем цвет "кисти" на тот, что мы передали
    SDL_SetRenderDrawColor(sdlRenderer, r, g, b, a);

    //Рисуем заполненый прямоугольник
    SDL_RenderFillRect(sdlRenderer, &rect);
}

SDL_Texture* Renderer::LoadTexture(const std::string& path) {
    //IMG_loadTexture сама читает PNG и сразу превращает его в текстуру для видиокарты
    SDL_Texture* texture = IMG_LoadTexture(sdlRenderer, path.c_str());
    if (!texture) {
        std::cerr << "Failed to load texture " << path << ": " << IMG_GetError() << "\n";
    }
    return texture;
}

void Renderer::DrawTexture(SDL_Texture* texture, int x, int y, int w, int h, const Camera2D* camera) {
    if (!texture) return; // если текстура пустая

    int renderX = x;
    int renderY = y;

    if (camera) {
        renderX -= static_cast<int>(camera->position.x);
        renderY -= static_cast<int>(camera->position.y);
    }

    SDL_Rect dest = {renderX, renderY, w, h};
    // SDL_RenderCopy копирует текстуру на экран в заданный прямоугольник
    SDL_RenderCopy(sdlRenderer, texture, nullptr, &dest);
}

void Renderer::DrawTexture(SDL_Texture* texture, int srcX, int srcY, int srcW, int srcH, int destX, int destY, int destW, int destH, const Camera2D* camera) {
    if (!texture) return;

    int renderX = destX;
    int renderY = destY;

    if (camera) {
        renderX -= static_cast<int>(camera->position.x);
        renderY -= static_cast<int>(camera->position.y);
    }

    SDL_Rect srcRect = {srcX, srcY, srcW, srcH}; //что вырезем из текстуры
    SDL_Rect destRect = {renderX, renderY, destW, destH}; // Куда и какого размера рисуем

    SDL_RenderCopy(sdlRenderer, texture, &srcRect, &destRect);
}
