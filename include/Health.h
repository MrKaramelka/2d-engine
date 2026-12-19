#pragma once

#include "Component.h"
#include <algorithm>

class Health: public Component {
private:
    int maximum;
    int current;
public:
    explicit Health(int maximum) : maximum(std::max(1, maximum)), current(this->maximum) {}

    int GetCurrent() const {
        return current;
    }

    int GetMax() const {
        return maximum;
    }

    float GetRatio() const {
        return static_cast<float>(current) / maximum;
    }

    bool IsDead() const {
        return current == 0;
    }
    //урон
    void TakeDamage(int amount) {
        if (amount > 0) {
            current -= std::min(current, amount);
        }
    }

    bool Heal(int amount) {
        if (amount <= 0 || IsDead() || current == maximum) {
            return false;
        }

        current += std::min(amount, maximum - current);
        return true;
    }

    void Reset() {
        current = maximum;
    }
};