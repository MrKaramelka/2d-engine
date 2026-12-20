#pragma once
#include "Animator.h"
#include <functional>
#include <string>
#include <vector>

// Переходы между зарегистрированными клипами по условиям игры.
class AnimationStateMachine {
    struct Rule{std::string from,to;std::function<bool()> condition;};
    std::vector<Rule> rules;
public:
    void AddTransition(std::string from,std::string to,std::function<bool()> condition);
    // Первый подходящий переход имеет приоритет; пустое from подходит любому клипу.
    bool Evaluate(Animator& animator) const;
};

