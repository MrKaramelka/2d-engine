#include "InteractionSystem.h"
#include "Scene.h"
#include "GameObject.h"
#include "Pickup.h"
#include "Inventory.h"
#include "Physics.h"
#include "EventManager.h"
#include "GameEvents.h"
#include <utility>

// Регистрирует обработчик подбора предмета по его ID
void InteractionSystem::RegisterPickupHandler(const std::string& id, PickupHandler handler) {

    pickupHandlers[id] = std::move(handler);
}

// Регистрирует предмет, который добавляется в инвентарь
void InteractionSystem::RegisterInventoryItem(const std::string& id) {

    RegisterPickupHandler(id,

                          [](GameObject& collector, const Pickup& pickup) {
                              // Получаем инвентарь сущности
                              auto* inventory = collector.GetComponent<Inventory>();

                              // Без инвентаря предмет подобрать нельзя
                              if (!inventory) {
                                  return false;
                              }

                              // Добавляем предмет в инвентарь
                              inventory->Add(pickup.GetId());

                              return true;
                          });
}

// Ищет объект, с которым сущность может взаимодействовать
bool InteractionSystem::TryInteract(Scene& scene, const GameObject& actor, SDL_Scancode key) const {

    // Перебираем игровые объекты сцены
    for (GameObject* object : scene.GetObjects()) {

        // Сущность не должна взаимодействовать сама с собой
        if (object == &actor) {
            continue;
        }

        // Проверяем возможность взаимодействия
        if (object->TryInteract(actor, key)) {
            return true;
        }
    }

    return false;
}

// Проверяет взаимодействия для всех нажатых клавиш
void InteractionSystem::HandlePressedKeys(Scene& scene, const GameObject& actor,
                                          const std::vector<SDL_Scancode>& keys) const {

    for (SDL_Scancode key : keys) {

        TryInteract(scene, actor, key);
    }
}

// Проверяет пересечение сущности с подбираемыми предметами
bool InteractionSystem::TryCollectPickup(Scene& scene, GameObject& collector, EventManager& events) const {

    // Получаем коллайдер подбирающей сущности
    SDL_Rect collectorRect = collector.GetCollider();

    // Перебираем объекты сцены
    for (GameObject* object : scene.GetObjects()) {

        if (object == &collector) {
            continue;
        }

        // Проверяем, является ли объект подбираемым предметом
        const auto* pickup = dynamic_cast<const Pickup*>(object);

        if (!pickup) {
            continue;
        }

        // Проверяем пересечение коллайдеров
        if (!Physics::CheckAABB(collectorRect, pickup->GetCollider())) {
            continue;
        }

        // Ищем зарегистрированный обработчик предмета
        auto it = pickupHandlers.find(pickup->GetId());

        // Если поведение предмета не зарегистрировано
        if (it == pickupHandlers.end() || !it->second) {
            continue;
        }

        // Выполняем действие предмета
        if (!it->second(collector, *pickup)) {
            continue;
        }

        // Сохраняем ID перед уничтожением предмета
        std::string pickupId = pickup->GetId();

        // Удаляем успешно подобранный предмет
        scene.RemoveObject(object);

        // Сообщаем остальным системам о подборе
        events.Emit(PickupCollectedEvent{pickupId});

        return true;
    }

    return false;
}
