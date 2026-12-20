#include "DamageSystem.h"
#include "GameEvents.h"
#include "Health.h"

int DamageSystem::ApplyDamage(
    GameObject& target,
    int amount,
    EventManager& events
) {

    auto* health = target.GetComponent<Health>();

    // Проверяем возможность нанесения урона
    if (!health ||
        health->IsDead() ||
        amount <= 0) {

        return 0;
    }

    int previousHealth = health->GetCurrent();

    // Наносим урон
    health->TakeDamage(amount);

    int currentHealth = health->GetCurrent();

    // Вычисляем реально нанесённый урон
    int appliedDamage = previousHealth - currentHealth;

    if (appliedDamage <= 0) {
        return 0;
    }

    // Создаём событие получения урона
    events.Emit(DamageEvent{
        target,
        appliedDamage,
        currentHealth
    });

    // Создаём событие гибели сущности
    if (currentHealth == 0) {

        events.Emit(EntityDiedEvent{
            target
        });
    }

    return appliedDamage;
}