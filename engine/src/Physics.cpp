#include "Physics.h"

// Проверяет пересечение двух прямоугольников.
bool Physics::CheckAABB(const SDL_Rect& a, const SDL_Rect& b) {
    //a левее b
    if (a.x + a.w <= b.x)
        return false;
    //a правее b
    if (a.x >= b.x + b.w)
        return false;
    //a выше b
    if (a.y + a.h <= b.y)
        return false;
    //a нижк b
    if (a.y >= b.y + b.h)
        return false;

    return true;
}
#include "GameObject.h"
#include "Collider.h"
#include <algorithm>

// Определяет, имеет ли объект круглый коллайдер.
bool Physics::IsCircle(const GameObject& object) {
    auto* c = object.GetComponent<Collider>();
    return c && c->GetConfig().shape == ColliderShape::Circle;
}

// Проверяет пересечение с учётом формы коллайдеров.
bool Physics::CheckColliders(SDL_Rect a, const GameObject* first, SDL_Rect b, const GameObject* second) {
    if (a.w <= 0 || a.h <= 0 || b.w <= 0 || b.h <= 0 || !CheckAABB(a, b))
        return false;
    bool ca = first && IsCircle(*first), cb = second && IsCircle(*second);
    if (!ca && !cb)
        return true;
    if (!ca) {
        std::swap(a, b);
        std::swap(ca, cb);
    }

    float x = a.x + a.w / 2.0f, y = a.y + a.h / 2.0f, r = std::min(a.w, a.h) / 2.0f;
    float dx, dy;
    if (cb) {
        dx = x - b.x - b.w / 2.0f;
        dy = y - b.y - b.h / 2.0f;
        r += std::min(b.w, b.h) / 2.0f;
    } else {
        dx = x - std::clamp(x, float(b.x), float(b.x + b.w));
        dy = y - std::clamp(y, float(b.y), float(b.y + b.h));
    }

    return dx * dx + dy * dy < r * r;
}
