#pragma once
#include "Component.h"
#include <SDL.h>
class Renderer;
class Camera2D;

// Независимый компонент отображения текстуры или её фрагмента.
class SpriteRenderer : public Component {
public:
    SDL_Texture* texture = nullptr; // Не владеет ресурсом.
    SDL_Rect source{};              // Нулевой размер означает всю текстуру.
    SDL_RendererFlip flip = SDL_FLIP_NONE;
    SDL_Color tint{255,255,255,255};
    bool visible = true;
    explicit SpriteRenderer(SDL_Texture* texture = nullptr) : texture(texture) {}
    void Draw(const GameObject& object, Renderer& renderer, const Camera2D* camera,
              SDL_Texture* fallback = nullptr, const SDL_Rect* frame = nullptr) const;
};

