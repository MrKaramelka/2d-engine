#include "PlayerController.h"
#include "Input.h"
#include <algorithm>
#include <cmath>

// Сохраняет настройки управления персонажем.
PlayerController::PlayerController(const PlayerControlConfig& config) : config(config) {
}

// Проверяет удержание хотя бы одной клавиши из списка.
bool PlayerController::AnyKeyHeld(const std::vector<SDL_Scancode>& keys) {

    for (SDL_Scancode key : keys) {

        if (key > SDL_SCANCODE_UNKNOWN && key < SDL_NUM_SCANCODES && Input::IsKeyHeld(key)) {

            return true;
        }
    }

    return false;
}

// Сбрасывает список нажатий за предыдущий кадр.
void PlayerController::BeginFrame() {

    pressedKeys.clear();
}

// Запоминает одиночные нажатия клавиш.
void PlayerController::HandleEvent(const SDL_Event& event) {

    if (event.type == SDL_KEYDOWN && event.key.repeat == 0) {

        pressedKeys.push_back(event.key.keysym.scancode);
    }
}

// Рассчитывает скорость объекта согласно управлению.
void PlayerController::Update(GameObject& object) const {

    Vec2 direction{0.0f, 0.0f};

    // Движение вверх
    if (AnyKeyHeld(config.upKeys)) {
        direction.y -= 1.0f;
    }

    // Движение вниз
    if (AnyKeyHeld(config.downKeys)) {
        direction.y += 1.0f;
    }

    // Движение влево
    if (AnyKeyHeld(config.leftKeys)) {
        direction.x -= 1.0f;
    }

    // Движение вправо
    if (AnyKeyHeld(config.rightKeys)) {
        direction.x += 1.0f;
    }

    // Длина вектора направления
    float length = std::hypot(direction.x, direction.y);

    // Нормализация направления движения
    if (length > 0.0f) {

        direction.x /= length;
        direction.y /= length;
    }

    // Устанавливаем скорость объекта
    object.velocity = direction * std::max(0.0f, config.speed);
}

// Проверяет нажатие клавиши в текущем кадре.
bool PlayerController::IsKeyPressed(SDL_Scancode key) const {

    return std::find(pressedKeys.begin(), pressedKeys.end(), key) != pressedKeys.end();
}

// Проверяет запрос на атаку.
bool PlayerController::IsAttackRequested() const {

    for (SDL_Scancode key : config.attackKeys) {

        if (IsKeyPressed(key)) {
            return true;
        }
    }

    return false;
}

// Возвращает список нажатых клавиш.
const std::vector<SDL_Scancode>& PlayerController::GetPressedKeys() const {

    return pressedKeys;
}

// Заменяет настройки управления.
void PlayerController::SetConfig(const PlayerControlConfig& newConfig) {

    config = newConfig;
}
