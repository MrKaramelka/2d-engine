#pragma once
#include "TextLabel.h"
#include <string>

class Button {
private:
    SDL_Rect bounds;
    TextLabel label;
    bool pressedInside = false;
public:
    Button(Renderer& renderer, const SDL_Rect& bounds, const std::string& text,
        const char* fontPath = "assets/fonts/DejaVuSansMono.ttf", int fontSize = 20) :
        bounds(bounds), label(renderer, fontPath, fontSize) {
            label.SetText(text);
    }

    bool HandleEvent(const SDL_Event& event) {
        if (event.type == SDL_WINDOWEVENT && event.window.event == SDL_WINDOWEVENT_FOCUS_LOST) {
            pressedInside = false;
            return false;
        }

        if (event.type == SDL_MOUSEBUTTONDOWN && event.button.button == SDL_BUTTON_LEFT) {
            const SDL_Point point{event.button.x, event.button.y};
            pressedInside = SDL_PointInRect(&point, &bounds);
        }

        if (event.type == SDL_MOUSEBUTTONUP && event.button.button == SDL_BUTTON_LEFT) {
            const SDL_Point point{event.button.x, event.button.y};
            bool clicked = pressedInside && SDL_PointInRect(&point, &bounds);
            pressedInside = false;
            return clicked;
        }

        return false;
    }

    void Draw(Renderer& renderer) const {
        SDL_Point mouse{};
        SDL_GetMouseState(&mouse.x, &mouse.y);
        bool hovered = SDL_PointInRect(&mouse, &bounds);

        Uint8 shade = hovered ? (pressedInside ? 58 : 86) : 46;
        renderer.DrawRect(bounds.x, bounds.y, bounds.w, bounds.h, shade, shade, 112);
        label.Draw(bounds.x + 14, bounds.y + 9);
    }

    void SetText(const std::string& text) {
        label.SetText(text);
    }

    void CancelPress() {
        pressedInside = false;
    }
};