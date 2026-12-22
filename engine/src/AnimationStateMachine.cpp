#include "AnimationStateMachine.h"
#include <utility>

// Регистрирует условие перехода между двумя анимациями.
void AnimationStateMachine::AddTransition(std::string from, std::string to, std::function<bool()> condition) {
    if (!to.empty() && condition)
        rules.push_back({std::move(from), std::move(to), std::move(condition)});
}

// Выполняет первый подходящий переход к зарегистрированному клипу.
bool AnimationStateMachine::Evaluate(Animator& animator) const {
    // Проверяем переходы в порядке регистрации; первый успешный завершает поиск.
    for (auto& rule : rules)
        if ((rule.from.empty() || rule.from == animator.GetCurrentAnimation()) &&
            rule.to != animator.GetCurrentAnimation() && rule.condition() && animator.Play(rule.to))
            return true;
    return false;
}
