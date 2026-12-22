#include "SpriteRenderer.h"
#include "GameObject.h"
#include "Transform.h"
#include <cmath>

// Отрисовывает спрайт объекта с заданными визуальными параметрами.
void SpriteRenderer::Draw(const GameObject& object, Renderer& renderer, const Camera2D* camera,
                          SDL_Texture* fallback, const SDL_Rect* frame) const {
    if (!visible)
        return;
    auto* tex = texture ? texture : fallback;
    SDL_Rect dest{static_cast<int>(object.position.x), static_cast<int>(object.position.y), object.width,
                  object.height};
    auto finalFlip = flip;
    float angle = 0;
    if (auto* transform = object.GetComponent<Transform>()) {
        dest.w = static_cast<int>(dest.w * std::abs(transform->scale.x));
        dest.h = static_cast<int>(dest.h * std::abs(transform->scale.y));
        angle = transform->rotation;
        if (transform->scale.x < 0)
            finalFlip = static_cast<SDL_RendererFlip>(finalFlip ^ SDL_FLIP_HORIZONTAL);
        if (transform->scale.y < 0)
            finalFlip = static_cast<SDL_RendererFlip>(finalFlip ^ SDL_FLIP_VERTICAL);
    }

    auto* src = frame ? frame : (source.w > 0 && source.h > 0 ? &source : nullptr);
    renderer.DrawSprite(tex, src, dest, angle, finalFlip, tint, camera);
}
