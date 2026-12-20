#pragma once
#include "Renderer.h"
#include <SDL_ttf.h>
#include "FontManager.h"
#include <string>

class TextLabel {
private:
    Renderer& renderer;
    bool ttfReady = false;
    TTF_Font* font = nullptr;
    FontHandle sharedFont;
    SDL_Texture* texture = nullptr;
    int width = 0;
    int height = 0;
    std::string currentText;
public:
    TextLabel(Renderer& renderer, const char* fontPath, int fontSize);
    TextLabel(Renderer& renderer, FontHandle font);
    ~TextLabel();

    TextLabel(const TextLabel&) = delete;
    TextLabel& operator=(const TextLabel&) = delete;

    void SetText(const std::string& text);
    void Draw(int x, int y) const;
    void DrawFit(SDL_Rect bounds) const;
};