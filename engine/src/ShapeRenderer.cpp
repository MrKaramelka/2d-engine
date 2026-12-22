#include "ShapeRenderer.h"
#include "GameObject.h"
#include "Transform.h"
#include <cmath>
#include <algorithm>

// Отрисовывает геометрическую фигуру объекта.
void ShapeRenderer::Draw(const GameObject& object, Renderer& renderer, const Camera2D* camera) const {
    SDL_Rect rect{static_cast<int>(object.position.x), static_cast<int>(object.position.y), object.width,
                  object.height};
    if (auto* transform = object.GetComponent<Transform>()) {
        rect.w = static_cast<int>(rect.w * std::abs(transform->scale.x));
        rect.h = static_cast<int>(rect.h * std::abs(transform->scale.y));
    }

    if (camera)
        rect = camera->WorldToScreen(rect);
    if (type == ShapeType::Circle) {
        renderer.DrawCircle(rect.x + rect.w / 2, rect.y + rect.h / 2, std::min(rect.w, rect.h) / 2, color,
                            true);
    } else if (type == ShapeType::Outline)
        renderer.DrawOutline(rect, color);
    else
        renderer.DrawRect(rect.x, rect.y, rect.w, rect.h, color.r, color.g, color.b, color.a);
}
