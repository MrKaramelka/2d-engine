#include "CombatSystem.h"
#include "Scene.h"
#include "GameObject.h"
#include "Combat.h"
#include "Health.h"
#include "AIController.h"
#include "FactionManager.h"
#include "EventManager.h"
#include "GameEvents.h"
#include <algorithm>

// Поиск ближайшей доступной цели и выполнение атаки
bool CombatSystem::TryAttackNearest(GameObject& attacker, Scene& scene, const FactionManager& factionManager,
                                    EventManager& events, const AttackRequestConfig& config) const {

    // Проверяем состояние атакующей сущности
    const auto* health = attacker.GetComponent<Health>();

    if (health && health->IsDead()) {
        return false;
    }

    // Получаем боевой компонент сущности
    auto* combat = attacker.GetComponent<Combat>();

    // Объект не обладает возможностью атаковать
    if (!combat) {
        return false;
    }

    // Ищем ближайшую цель в радиусе атаки
    GameObject* target =
        scene.FindNearestVisibleObject(attacker, combat->GetRange(),

                                       [&](const GameObject& candidate) {
                                           const auto* targetHealth = candidate.GetComponent<Health>();

                                           // Цель должна обладать здоровьем и быть живой
                                           if (!targetHealth || targetHealth->IsDead()) {
                                               return false;
                                           }

                                           // Проверяем разрешённый тип цели
                                           if (config.hostileOnly) {

                                               return factionManager.IsHostile(attacker, candidate);
                                           }

                                           return factionManager.CanDamage(attacker, candidate);
                                       });

    bool attackStarted = false;

    // Выполняем атаку найденной цели
    if (target) {

        attackStarted = combat->TryAttack(attacker, *target, events);
    }

    // Выполняем удар в воздух, если это разрешено
    else if (config.swingWithoutTarget) {

        attackStarted = combat->TryBeginAttack();
    }

    // Уведомляем системы об успешном начале атаки
    if (attackStarted) {

        events.Emit(AttackStartedEvent{attacker, target});
    }

    return attackStarted;
}

// Обновление атак всех сущностей под управлением ИИ
void CombatSystem::UpdateAI(Scene& scene, const FactionManager& factionManager, EventManager& events,
                            const GameObject* excludedObject) const {

    for (GameObject* object : scene.GetObjectsWithComponent<AIController>()) {

        // Пропускаем объект под ручным управлением
        if (object == excludedObject) {
            continue;
        }

        // Получаем контроллер искусственного интеллекта
        auto* aiController = object->GetComponent<AIController>();

        // Атаковать могут только преследующие цель сущности
        if (aiController->GetState() != AIState::Chase) {
            continue;
        }

        // ИИ атакует только врагов и не бьёт в воздух
        TryAttackNearest(*object, scene, factionManager, events, AttackRequestConfig{true, false});
    }
}

// Добавляет погибшую сущность в очередь удаления
void CombatSystem::QueueDefeated(const GameObject& object) {

    // Проверяем, не была ли сущность добавлена ранее
    auto it = std::find(defeatedObjects.begin(), defeatedObjects.end(), &object);

    if (it == defeatedObjects.end()) {

        defeatedObjects.push_back(&object);
    }
}

// Удаляет уничтоженные сущности после завершения атак
void CombatSystem::RemoveDefeated(Scene& scene) {

    for (const GameObject* object : defeatedObjects) {

        scene.RemoveObject(object);
    }

    defeatedObjects.clear();
}

// Очищает очередь при загрузке новой сцены
void CombatSystem::ClearDefeated() {

    defeatedObjects.clear();
}
