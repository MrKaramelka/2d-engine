#pragma once

#include "GameObject.h"
#include "EventManager.h"

class DamageSystem {
public:
    static int ApplyDamage(
        GameObject& target,
        int amount,
        EventManager& events
    );
};