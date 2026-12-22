#include "TimerManager.h"
#include <cmath>
#include <vector>

// Регистрирует таймер с функцией обратного вызова.
TimerManager::ID TimerManager::Schedule(float seconds, std::function<void()> callback, bool repeat) {
    if (!std::isfinite(seconds) || seconds <= 0 || !callback)
        return 0;
    auto id = nextID++;
    timers.emplace(
        id, Timer{seconds, seconds, repeat, std::make_shared<std::function<void()>>(std::move(callback))});
    return id;
}

// Отменяет таймер по идентификатору.
bool TimerManager::Cancel(ID id) {
    return timers.erase(id) != 0;
}

// Обновляет таймеры и вызывает сработавшие обработчики.
void TimerManager::Update(float dt) {
    if (!std::isfinite(dt) || dt <= 0)
        return;
    std::vector<ID> ids;
    for (auto& [id, t] : timers)
        ids.push_back(id);
    for (auto id : ids) {
        auto it = timers.find(id);
        if (it == timers.end())
            continue;
        auto& t = it->second;
        t.remaining -= dt;
        if (t.remaining > 0)
            continue;
        auto cb = t.callback;
        if (t.repeat)
            t.remaining = t.interval - std::fmod(-t.remaining, t.interval);
        else
            timers.erase(it);
        // При длинном кадре повторный таймер срабатывает один раз, не пачкой.
        (*cb)();
    }
}
