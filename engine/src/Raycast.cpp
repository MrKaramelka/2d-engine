#include "Raycast.h"
#include "Scene.h"
#include "Collider.h"
#include "Physics.h"
#include <algorithm>
#include <cmath>

// Ищет ближайшее пересечение отрезка с коллайдером сцены.
std::optional<RaycastHit> Raycast(Scene& scene, Vec2 from, Vec2 to, std::uint64_t ignore, bool solid) {
    std::optional<RaycastHit> best;
    Vec2 d{to.x - from.x, to.y - from.y};
    float length = std::hypot(d.x, d.y), bestT = 2;
    for (auto* o : scene.GetObjects()) {
        auto* collider = o->GetComponent<Collider>();
        if (o->GetID() == ignore ||
            (solid && (!o->isSolid || (collider && collider->GetConfig().isTrigger))) ||
            (!solid && !o->isSolid && !collider))
            continue;
        auto r = o->GetCollider();
        float t = 0, far = 1;
        if (r.w <= 0 || r.h <= 0)
            continue;
        if (Physics::IsCircle(*o)) {
            float radius = std::min(r.w, r.h) * 0.5f;
            float x = from.x - r.x - r.w * 0.5f, y = from.y - r.y - r.h * 0.5f;
            float a = d.x * d.x + d.y * d.y, b = x * d.x + y * d.y, c = x * x + y * y - radius * radius;
            if (c > 0) {
                float disc = b * b - a * c;
                if (a <= 0 || disc < 0)
                    continue;
                t = (-b - std::sqrt(disc)) / a;
                if (t < 0 || t > 1)
                    continue;
            }
        } else {
            auto axis = [&](float origin, float delta, float lo, float hi) {
                if (delta == 0)
                    return origin >= lo && origin <= hi;
                float a = (lo - origin) / delta, b = (hi - origin) / delta;
                if (a > b)
                    std::swap(a, b);
                t = std::max(t, a);
                far = std::min(far, b);
                return t <= far;
            };
            if (!axis(from.x, d.x, r.x, r.x + r.w) || !axis(from.y, d.y, r.y, r.y + r.h))
                continue;
        }

        if (t < bestT) {
            bestT = t;
            best = RaycastHit{o->GetID(), from + d * t, length * t};
        }
    }

    return best;
}
