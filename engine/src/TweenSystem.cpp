#include "TweenSystem.h"
#include <algorithm>
#include <cmath>
#include <vector>

// Регистрирует плавное изменение значения за заданное время.
TweenSystem::ID TweenSystem::Add(float from, float to, float duration, std::function<void(float)> apply,
                                 Easing easing) {
    if (!apply || !std::isfinite(from) || !std::isfinite(to) || !std::isfinite(duration) || duration <= 0)
        return 0;
    auto id = nextID++;
    tweens.emplace(id, Tween{from, to, duration, 0, easing,
                             std::make_shared<std::function<void(float)>>(std::move(apply))});
    return id;
}

// Отменяет интерполяцию по идентификатору.
bool TweenSystem::Cancel(ID id) {
    return tweens.erase(id) != 0;
}

// Обновляет интерполируемые значения и завершает законченные переходы.
void TweenSystem::Update(float dt) {
    if (!std::isfinite(dt) || dt <= 0)
        return;
    std::vector<ID> ids;
    for (auto& [id, t] : tweens)
        ids.push_back(id);
    for (auto id : ids) {
        auto it = tweens.find(id);
        if (it == tweens.end())
            continue;
        auto& t = it->second;
        t.elapsed = std::min(t.duration, t.elapsed + dt);
        float x = t.elapsed / t.duration;
        switch (t.easing) {
        case Easing::SmoothStep:
            x = x * x * (3 - 2 * x);
            break;
        case Easing::EaseIn:
            x = x * x;
            break;
        case Easing::EaseOut:
            x = 1 - (1 - x) * (1 - x);
            break;
        default:
            break;
        }

        auto cb = t.apply;
        float value = t.from + (t.to - t.from) * x;
        if (t.elapsed >= t.duration)
            tweens.erase(it);
        (*cb)(value);
    }
}
