#include "AISystem.h"
#include "Scene.h"
#include "AIController.h"
#include "Health.h"
#include "FactionManager.h"

// Обновление искусственного интеллекта всех сущностей
void AISystem::Update(Scene& scene, const FactionManager& factionManager, int worldWidth, int worldHeight,
                      float dt, const GameObject* excludedObject) const {

    // Получаем все объекты с компонентом искусственного интеллекта
    for (GameObject* object : scene.GetObjectsWithComponent<AIController>()) {

        // Пропускаем исключённый объект
        if (object == excludedObject) {
            continue;
        }

        // Проверяем состояние здоровья сущности
        const auto* health = object->GetComponent<Health>();

        // Мёртвые сущности не должны двигаться
        if (health && health->IsDead()) {

            object->velocity = Vec2{};
            continue;
        }

        // Получаем контроллер искусственного интеллекта
        auto* aiController = object->GetComponent<AIController>();

        // Ищем ближайшую враждебную сущность
        GameObject* target = scene.FindNearestObject(*object, aiController->GetSearchRange(),

                                                     [&](const GameObject& candidate) {
                                                         const auto* targetHealth =
                                                             candidate.GetComponent<Health>();

                                                         // Цель должна быть живой и враждебной
                                                         return targetHealth && !targetHealth->IsDead() &&
                                                                factionManager.IsHostile(*object, candidate);
                                                     });

        // Обновляем поведение конкретной сущности
        aiController->Update(*object, target, scene, worldWidth, worldHeight, dt);
    }
}
