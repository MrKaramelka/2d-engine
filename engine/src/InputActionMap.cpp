#include "InputActionMap.h"
#include <utility>

// Связывает игровое действие с клавишами.
void InputActionMap::Bind(std::string action, std::vector<SDL_Scancode> keys) {
    bindings[std::move(action)] = std::move(keys);
}

// Удаляет привязку действия.
void InputActionMap::Unbind(const std::string& action) {
    bindings.erase(action);
}

// Сбрасывает данные одиночных нажатий и отпусканий.
void InputActionMap::BeginFrame() {
    pressed.fill(false);
    released.fill(false);
}

// Обновляет состояние клавиш по событию SDL.
void InputActionMap::HandleEvent(const SDL_Event& event) {
    if (event.type == SDL_WINDOWEVENT && event.window.event == SDL_WINDOWEVENT_FOCUS_LOST) {
        for (std::size_t i = 0; i < held.size(); ++i)
            if (held[i])
                released[i] = true;
        held.fill(false);
    }

    if (event.type != SDL_KEYDOWN && event.type != SDL_KEYUP)
        return;
    auto key = event.key.keysym.scancode;
    if (key <= SDL_SCANCODE_UNKNOWN || key >= SDL_NUM_SCANCODES)
        return;
    if (event.type == SDL_KEYDOWN) {
        if (!held[key] && !event.key.repeat)
            pressed[key] = true;
        held[key] = true;
    } else {
        released[key] = held[key] || released[key];
        held[key] = false;
    }
}

// Проверяет состояние клавиш, назначенных действию.
bool InputActionMap::Check(const std::string& action,
                           const std::array<bool, SDL_NUM_SCANCODES>& state) const {
    auto it = bindings.find(action);
    if (it == bindings.end())
        return false;
    for (auto key : it->second)
        if (key > SDL_SCANCODE_UNKNOWN && key < SDL_NUM_SCANCODES && state[key])
            return true;
    return false;
}
