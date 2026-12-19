#include "Combat.h"
#include <algorithm>
#include <cmath>

Combat::Combat(const AttackConfig& config) : config(config) {}

void Combat::Update(float dt) {
    if (dt > 0.0f) {
        remainingCooldown = std::max(0.0f, remainingCooldown - dt);
    }
}

void Combat::Reset() {
    remainingCooldown = 0.0f;
}

bool Combat::TryAttack(const GameObject& attacker, const GameObject& target, Health& targetHealth) {
    // Проверяем цель
    if (&attacker == &target || targetHealth.IsDead()) {
        return false;
    }

    // Расстояние между центрами объектов
    float dx =
        target.position.x + target.width / 2.0f -
        (attacker.position.x + attacker.width / 2.0f);

    float dy =
        target.position.y + target.height / 2.0f -
        (attacker.position.y + attacker.height / 2.0f);

    if (std::hypot(dx, dy) > config.range) {
        return false;
    }

    // Проверяем возможность выполнения атаки
    if (!TryBeginAttack()) {
        return false;
    }

    targetHealth.TakeDamage(config.damage);

    return true;
}

bool Combat::TryBeginAttack() {
    // Проверяем возможность атаки
    if (remainingCooldown > 0.0f ||
        config.damage <= 0 ||
        config.range < 0.0f) {
        return false;
    }

    remainingCooldown = std::max(
        0.0f,
        config.cooldown
    );

    return true;
}