#pragma once

#include <string>
#include "Vec2.h"

class GameObject;

// Получение урона
struct DamageEvent {
    const GameObject& target;

    int amount;
    int remainingHealth;
};

// Гибель сущности
struct EntityDiedEvent {
    const GameObject& target;
};

// Подбор предмета
struct PickupCollectedEvent {
    std::string id;
};

// Взаимодействие с объектом
struct InteractionEvent {
    const GameObject& object;

    std::string action;
};

// Переход на следующий уровень
struct LevelTransitionEvent {
    int levelIndex;

    Vec2 position;
};

// Событие успешного начала атаки
struct AttackStartedEvent {

    // Сущность, выполняющая атаку
    GameObject& attacker;

    // Цель атаки, nullptr при ударе в воздух
    const GameObject* target;
};