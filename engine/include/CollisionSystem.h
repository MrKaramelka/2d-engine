#pragma once
#include "Scene.h"
#include "EventManager.h"
#include <cstdint>
#include <set>
#include <utility>

// Идентификаторы сохраняются и после удаления сущности; FindByID вернёт nullptr.
enum class CollisionPhase { Enter, Stay, Exit };
struct CollisionEvent {
    std::uint64_t first, second;
    CollisionPhase phase;
    bool trigger;
};
class CollisionSystem {
    using Pair=std::pair<std::uint64_t,std::uint64_t>;
    std::set<std::pair<Pair,bool>> previous;
public:
    // Обрабатывает пересечения триггеров и контакт твёрдых тел после MovementSystem.
    void Update(Scene& scene,EventManager& events);
    void Reset(){previous.clear();}
};

