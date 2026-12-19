#pragma once

#include <map>
#include <string>
#include <utility>
#include "GameObject.h"
#include "Faction.h"

// Возможные отношения между командами
enum class FactionRelation {
    Friendly,
    Neutral,
    Hostile
};

class FactionManager {
private:
    // Хранилище отношений между командами
    std::map<
        std::pair<std::string, std::string>,
        FactionRelation
    > relations;

public:
    void SetRelation(
        const std::string& first,
        const std::string& second,
        FactionRelation relation
    );

    FactionRelation GetRelation(
        const std::string& first,
        const std::string& second
    ) const;

    bool IsHostile(
        const GameObject& first,
        const GameObject& second
    ) const;

    bool CanDamage(
        const GameObject& attacker,
        const GameObject& target
    ) const;
};