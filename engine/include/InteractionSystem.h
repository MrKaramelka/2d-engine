#pragma once

#include <SDL.h>
#include <functional>
#include <unordered_map>
#include <vector>
#include <string>

class Scene;
class GameObject;
class Pickup;
class EventManager;

// Система взаимодействия и подбора игровых предметов
class InteractionSystem {
public:

    // Тип функции, определяющей действие при подборе предмета
    using PickupHandler = std::function<bool(GameObject&, const Pickup&)>;

private:

    // Хранилище обработчиков подбираемых предметов
    std::unordered_map<std::string, PickupHandler> pickupHandlers;

public:

    // Регистрирует пользовательское поведение предмета
    void RegisterPickupHandler(
        const std::string& id,
        PickupHandler handler
    );

    // Регистрирует предмет, добавляемый в инвентарь
    void RegisterInventoryItem(const std::string& id);

    // Выполняет взаимодействие по указанной клавише
    bool TryInteract(
        Scene& scene,
        const GameObject& actor,
        SDL_Scancode key
    ) const;

    // Обрабатывает все клавиши, нажатые в текущем кадре
    void HandlePressedKeys(
        Scene& scene,
        const GameObject& actor,
        const std::vector<SDL_Scancode>& keys
    ) const;

    // Проверяет возможность подбора предмета
    bool TryCollectPickup(
        Scene& scene,
        GameObject& collector,
        EventManager& events
    ) const;
};