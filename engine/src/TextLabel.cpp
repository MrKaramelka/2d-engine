#include "TextLabel.h"
#include <iostream>

TextLabel::TextLabel(Renderer& renderer, const char* fontPath, int fontSize) :
    renderer(renderer) {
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

TextLabel::~TextLabel() {
    if (texture) {
        SDL_DestroyTexture(texture);
    }
    if (font) {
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

void TextLabel::Draw(int x, int y) const {
    if (texture) {
        renderer.DrawTexture(texture, x, y, width, height);
    }
}