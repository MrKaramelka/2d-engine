#pragma once

#include "GameObject.h"
#include "Health.h"
#include "Component.h"

class EventManager;
struct AttackConfig {
    int damage = 10;
    float range = 100.0f;
    float cooldown = 1.0f;
};

class Combat: public Component {
private:
    AttackConfig config;
    float remainingCooldown = 0.0f;
public:
    explicit Combat(const AttackConfig& config);

    void Update(float dt);
    void Reset();

    void OnUpdate(GameObject& owner, float dt) override {
        Update(dt);
    }

bool TryAttack(const GameObject& attacker, GameObject& target, EventManager& events);

    bool TryBeginAttack(); // проверка возможности выполнения удара

    float GetRange() const { // дальность атаки
        return config.range;
    }
};