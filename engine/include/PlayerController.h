#pragma once

#include <SDL.h>
#include <vector>
#include "GameObject.h"

// Настройки управления персонажем
struct PlayerControlConfig {

    float speed = 200.0f;

    // Клавиши перемещения
    std::vector<SDL_Scancode> upKeys{
        SDL_SCANCODE_W,
        SDL_SCANCODE_UP
    };

    std::vector<SDL_Scancode> downKeys{
        SDL_SCANCODE_S,
        SDL_SCANCODE_DOWN
    };

    std::vector<SDL_Scancode> leftKeys{
        SDL_SCANCODE_A,
        SDL_SCANCODE_LEFT
    };

    std::vector<SDL_Scancode> rightKeys{
        SDL_SCANCODE_D,
        SDL_SCANCODE_RIGHT
    };

    // Клавиши атаки
    std::vector<SDL_Scancode> attackKeys{
        SDL_SCANCODE_SPACE
    };
};

// Класс управления игровым объектом через клавиатуру
class PlayerController {
private:
    // Настройки скорости и клавиш управления
    PlayerControlConfig config;

    // Список одиночных нажатий в текущем кадре
    std::vector<SDL_Scancode> pressedKeys;

    // Проверяет, удерживается ли хотя бы одна клавиша из списка
    static bool AnyKeyHeld(
        const std::vector<SDL_Scancode>& keys
    );

public:
    // Создаёт контроллер с заданными настройками управления
    explicit PlayerController(
        const PlayerControlConfig& config = {}
    );

    // Очищает список нажатий перед началом нового кадра
    void BeginFrame();

    // Обрабатывает события клавиатуры без повторных нажатий
    void HandleEvent(const SDL_Event& event);

    // Рассчитывает направление и скорость движения объекта
    void Update(GameObject& object) const;

    // Проверяет одиночное нажатие указанной клавиши
    bool IsKeyPressed(SDL_Scancode key) const;

    // Проверяет, запросил ли пользователь выполнение атаки
    bool IsAttackRequested() const;

    // Возвращает список клавиш, нажатых в текущем кадре
    const std::vector<SDL_Scancode>& GetPressedKeys() const;

    // Позволяет менять настройки управления во время игры
    void SetConfig(const PlayerControlConfig& newConfig);
};