#pragma once

#include <vector>

class Scene;
class GameObject;
class FactionManager;
class EventManager;

// Настройки выбора целей при атаке
struct AttackRequestConfig {

    // Разрешает атаковать только враждебные сущности
    bool hostileOnly = false;

    // Разрешает выполнение удара без цели
    bool swingWithoutTarget = true;
};

// Система управления атаками игровых сущностей
class CombatSystem {
private:

    // Очередь объектов для отложенного удаления
    std::vector<const GameObject*> defeatedObjects;

public:

    // Ищет ближайшую подходящую цель и выполняет атаку
    bool TryAttackNearest(
        GameObject& attacker,
        Scene& scene,
        const FactionManager& factionManager,
        EventManager& events,
        const AttackRequestConfig& config = {}
    ) const;

    // Обновляет атаки сущностей под управлением ИИ
    void UpdateAI(
        Scene& scene,
        const FactionManager& factionManager,
        EventManager& events,
        const GameObject* excludedObject = nullptr
    ) const;

    // Добавляет уничтоженный объект в очередь удаления
    void QueueDefeated(const GameObject& object);

    // Удаляет все объекты из очереди
    void RemoveDefeated(Scene& scene);

    // Очищает очередь при смене уровня
    void ClearDefeated();
};