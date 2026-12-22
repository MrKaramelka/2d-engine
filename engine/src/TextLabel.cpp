#include "TextLabel.h"
#include <iostream>
#include <algorithm>
#include <utility>

// Создаёт текстовую метку со шрифтом и рендерером.
TextLabel::TextLabel(Renderer& renderer, const char* fontPath, int fontSize) : renderer(renderer) {
    if (TTF_Init() != 0) {
        std::cerr << "TTF_Init failed: " << TTF_GetError() << '\n';
        return;
    }

    ttfReady = true;
    font = TTF_OpenFont(fontPath, fontSize);
    if (!font) {
        std::cerr << "Could not open font " << fontPath << ": " << TTF_GetError() << '\n';
    }
}

// Создаёт текстовую метку со шрифтом и рендерером.
TextLabel::TextLabel(Renderer& r, FontHandle handle)
    : renderer(r), font(handle.get()), sharedFont(std::move(handle)) {
}

// Освобождает текстовую текстуру и принадлежащий метке шрифт.
TextLabel::~TextLabel() {
    if (texture) {
        SDL_DestroyTexture(texture);
    }

    if (font && !sharedFont) {
        TTF_CloseFont(font);
    }

    if (ttfReady) {
        TTF_Quit();
    }
}

// пересоздает текстуру при изменении надписи
void TextLabel::SetText(const std::string& text) {
    if (!font || text == currentText) {
        return;
    }

    if (text.empty()) {
        if (texture)
            SDL_DestroyTexture(texture);
        texture = nullptr;
        width = height = 0;
        currentText.clear();
        return;
    }

    const SDL_Color color{255, 255, 255, 255};
    SDL_Surface* surface = TTF_RenderUTF8_Blended(font, text.c_str(), color);
    if (!surface) {
        std::cerr << "Could not render text: " << TTF_GetError() << '\n';
        return;
    }

    SDL_Texture* newTexture = renderer.CreateTexture(surface);
    int newWidth = surface->w;
    int newHeight = surface->h;
    SDL_FreeSurface(surface);

    if (!newTexture) {
        std::cerr << "Could not create text texture: " << SDL_GetError() << '\n';
        return;
    }

    if (texture) {
        SDL_DestroyTexture(texture);
    }

    texture = newTexture;
    width = newWidth;
    height = newHeight;
    currentText = text;
}

// Выводит текстовую метку в экранной позиции.
void TextLabel::Draw(int x, int y) const {
    if (texture) {
        renderer.DrawTexture(texture, x, y, width, height);
    }
}

// Отрисовывает текст с учётом заданной области.
void TextLabel::DrawFit(SDL_Rect bounds) const {
    if (!texture || width <= 0 || height <= 0 || bounds.w <= 0 || bounds.h <= 0)
        return;
    float scale = std::min(float(bounds.w) / width, float(bounds.h) / height);
    int w = std::max(1, int(width * scale)), h = std::max(1, int(height * scale));
    renderer.DrawTexture(texture, bounds.x + (bounds.w - w) / 2, bounds.y + (bounds.h - h) / 2, w, h);
}
