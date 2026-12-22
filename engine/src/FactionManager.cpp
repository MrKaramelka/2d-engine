#include "FactionManager.h"

// Задаёт отношение между двумя фракциями.
void FactionManager::SetRelation(const std::string& first, const std::string& second,
                                 FactionRelation relation) {
    // Устанавливаем отношения в обе стороны
    relations[{first, second}] = relation;
    relations[{second, first}] = relation;
}

// Возвращает установленное отношение фракций.
FactionRelation FactionManager::GetRelation(const std::string& first, const std::string& second) const {

    // Члены одной команды являются союзниками
    if (first == second) {
        return FactionRelation::Friendly;
    }

    auto it = relations.find({first, second});

    // Если отношения не были настроены
    if (it == relations.end()) {
        return FactionRelation::Neutral;
    }

    return it->second;
}

// Проверяет, враждебны ли две сущности.
bool FactionManager::IsHostile(const GameObject& first, const GameObject& second) const {

    const auto* firstFaction = first.GetComponent<Faction>();

    const auto* secondFaction = second.GetComponent<Faction>();

    // Если хотя бы один объект не принадлежит команде
    if (!firstFaction || !secondFaction) {
        return false;
    }

    return GetRelation(firstFaction->GetName(), secondFaction->GetName()) == FactionRelation::Hostile;
}

// Проверяет возможность нанесения урона с учётом фракций.
bool FactionManager::CanDamage(const GameObject& attacker, const GameObject& target) const {

    // Запрещаем атаку самого себя
    if (&attacker == &target) {
        return false;
    }

    // Объекты без команды можно атаковать
    // Например, разрушаемые ящики
    if (!target.HasComponent<Faction>()) {
        return true;
    }

    return IsHostile(attacker, target);
}
