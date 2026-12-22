#include "Combat.h"
#include "DamageSystem.h"
#include <algorithm>
#include <cmath>

// Сохраняет параметры атаки.
Combat::Combat(const AttackConfig& config) : config(config) {
}

// Обновляет таймер между атаками.
void Combat::Update(float dt) {
    if (dt > 0.0f) {
        remainingCooldown = std::max(0.0f, remainingCooldown - dt);
    }
}

// Сбрасывает задержку между ударами.
void Combat::Reset() {
    remainingCooldown = 0.0f;
}

// Проверяет возможность атаки и применяет урон.
bool Combat::TryAttack(const GameObject& attacker, GameObject& target, EventManager& events) {

    auto* targetHealth = target.GetComponent<Health>();

    // Проверяем цель
    if (&attacker == &target || !targetHealth || targetHealth->IsDead()) {

        return false;
    }

    float dx = target.position.x + target.width / 2.0f - (attacker.position.x + attacker.width / 2.0f);

    float dy = target.position.y + target.height / 2.0f - (attacker.position.y + attacker.height / 2.0f);

    // Проверяем дальность атаки
    if (std::hypot(dx, dy) > config.range) {
        return false;
    }

    // Проверяем перезарядку
    if (!TryBeginAttack()) {
        return false;
    }

    // Наносим урон через общую систему
    return DamageSystem::ApplyDamage(target, config.damage, events) > 0;
}

// Проверяет готовность к атаке и запускает её задержку.
bool Combat::TryBeginAttack() {
    // Проверяем возможность атаки
    if (remainingCooldown > 0.0f || config.damage <= 0 || config.range < 0.0f) {
        return false;
    }

    remainingCooldown = std::max(0.0f, config.cooldown);

    return true;
}
