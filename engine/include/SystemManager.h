#pragma once
#include <functional>
#include <memory>
#include <string>
#include <vector>

// Порядок фаз: фиксированная симуляция, обновление, позднее обновление, отрисовка.
enum class SystemPhase { FixedUpdate, Update, LateUpdate, Render };

class SystemManager {
    struct Entry {
        std::string name;
        SystemPhase phase;
        int order;
        std::shared_ptr<std::function<void(float)>> callback;
        bool enabled;
    };
    std::vector<Entry> entries;
public:
    // Уникальное имя позволяет отключать и удалять систему.
    bool Register(std::string name, SystemPhase phase, int order,
                  std::function<void(float)> callback);
    bool SetEnabled(const std::string& name, bool enabled);
    bool Remove(const std::string& name);
    void Run(SystemPhase phase, float dt) const;
    void Clear() { entries.clear(); }
};

