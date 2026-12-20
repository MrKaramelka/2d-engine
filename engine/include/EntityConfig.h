#pragma once

#include <string>
#include <functional>
#include <optional>
#include "Collider.h"
#include "Vec2.h"
#include "Interactable.h"

// Тип создаваемого объекта
enum class ObjectSpawnType {
    Static,
    Interactable,
    Pickup,
    Animated
};

// Настройки анимации
struct EntityAnimationConfig {
    int frameWidth = 0;
    int frameHeight = 0;
    int frameCount = 4;

    float frameDuration = 0.1f;
};

// Конфигурация игровой сущности
struct EntityConfig {
    std::string textureKey;

    Vec2 position;

    bool isSolid = true;

    ObjectSpawnType type = ObjectSpawnType::Static;

    std::string pickupId{};

    InteractionConfig interaction{};

    // Размеры объекта
    int width = 0;
    int height = 0;

    // Группа коллизий
    int collisionGroup = 0;

    // Настройки анимации
    EntityAnimationConfig animation{};

    // Запасная текстура
    std::string fallbackTextureKey{};

    // Дополнительная настройка объекта позволяет присваивать произвольные компаненты
    std::function<void(GameObject&)> configure{};

    // Дополнительные настройки коллайдера
    std::optional<ColliderConfig> collider{};
};