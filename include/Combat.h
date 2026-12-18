#pragma once

#include "GameObject.h"
#include "Health.h"

struct AttackConfig {
    int damage = 10;
    float range = 100.0f;
    float cooldown = 1.0f;
};

class Combat {
private:
    AttackConfig config;
    float remainingCooldown = 0.0f;
public:
    explicit Combat(const AttackConfig& config);

    void Update(float dt);
    void Reset();

    bool TryAttack(const GameObject& attacker, const GameObject& target, Health& targetHealth);
};