#include "SystemManager.h"
#include <algorithm>

// Регистрирует систему с фазой и порядком выполнения.
bool SystemManager::Register(std::string name, SystemPhase phase, int order,
                             std::function<void(float)> callback) {
    if (name.empty() || !callback ||
        std::any_of(entries.begin(), entries.end(), [&](const Entry& e) { return e.name == name; }))
        return false;
    entries.push_back({std::move(name), phase, order,
                       std::make_shared<std::function<void(float)>>(std::move(callback)), true});
    std::stable_sort(entries.begin(), entries.end(),
                     [](const Entry& a, const Entry& b) { return a.order < b.order; });
    return true;
}

// Включает или отключает зарегистрированную систему.
bool SystemManager::SetEnabled(const std::string& name, bool enabled) {
    for (auto& entry : entries)
        if (entry.name == name) {
            entry.enabled = enabled;
            return true;
        }
    return false;
}

// Удаляет систему по имени.
bool SystemManager::Remove(const std::string& name) {
    auto it = std::find_if(entries.begin(), entries.end(), [&](const Entry& e) { return e.name == name; });
    if (it == entries.end())
        return false;
    entries.erase(it);
    return true;
}

// Выполняет активные системы выбранной фазы.
void SystemManager::Run(SystemPhase phase, float dt) const {
    // Копируем только имена: регистрацию/удаление разрешено выполнить из callback.
    std::vector<std::string> names;
    for (const auto& entry : entries)
        if (entry.phase == phase)
            names.push_back(entry.name);
    for (const auto& name : names) {
        auto it = std::find_if(entries.begin(), entries.end(), [&](const Entry& e) {
            return e.name == name && e.enabled && e.phase == phase;
        });
        if (it != entries.end()) {
            auto callback = it->callback;
            (*callback)(dt);
        }
    }
}
