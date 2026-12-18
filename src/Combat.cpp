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
    // Проверяем возможность удара
    if (&attacker == &target || remainingCooldown > 0.0f || targetHealth.IsDead() || config.damage <= 0 || config.range < 0.0f) {
        return false;
    }

    //Расстояние между центрами обекта
    float dx = target.position.x + target.width / 2.0f - (attacker.position.x + attacker.width / 2.0f);

    float dy = target.position.y + target.height / 2.0f - (attacker.position.y + attacker.height / 2.0f);

    if (std::hypot(dx, dy) > config.range) {
        return false;
    }

    //Нанесение урона
    targetHealth.TakeDamage(config.damage);

    remainingCooldown = std::max(0.0f, config.cooldown);

    return true;
}