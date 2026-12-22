#include "FiniteStateMachine.h"
#include <utility>

// Регистрирует состояние и его обработчики.
bool FiniteStateMachine::Register(std::string name, State state) {
    return !name.empty() && states.emplace(std::move(name), std::move(state)).second;
}

// Выполняет переход с вызовом выхода и входа в состояние.
bool FiniteStateMachine::Transition(const std::string& name) {
    if (transitioning || !states.count(name) || current == name)
        return false;
    auto next = name;
    transitioning = true;
    try {
        if (!current.empty()) {
            auto cb = states.at(current).exit;
            if (cb)
                cb();
        }

        current = std::move(next);
        auto cb = states.at(current).enter;
        if (cb)
            cb();
    } catch (...) {
        transitioning = false;
        throw;
    }

    transitioning = false;
    return true;
}

// Вызывает обработчик текущего состояния.
void FiniteStateMachine::Update(float dt) {
    if (!current.empty()) {
        auto cb = states.at(current).update;
        if (cb)
            cb(dt);
    }
}
