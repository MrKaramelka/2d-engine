#pragma once

#include <SDL.h>
#include <string>
#include <vector>

class Scene;
class GameObject;

// Настройки направленного спрайтшилда
struct DirectionalAnimationConfig {

    // Префикс названия анимации
    std::string prefix;

    // Направления в порядке расположения строк спрайтшилда
    std::vector<std::string> directions{
        "down",
        "up",
        "left",
        "right"
    };

    // Количество кадров в каждой строке
    int frameCount = 4;

    // Продолжительность одного кадра
    float frameDuration = 0.1f;

    // Повторяется ли анимация
    bool loop = false;
};

// Система управления анимациями игровых объектов
class AnimationSystem {
public:

    // Разрезает спрайтшилд и регистрирует направленные анимации
    bool AddDirectionalAnimations(
        GameObject& object,
        SDL_Texture* texture,
        const DirectionalAnimationConfig& config
    ) const;

    // Запускает указанную анимацию объекта
    bool Play(
        GameObject& object,
        const std::string& name,
        bool resumeMovement = false
    ) const;

    // Запускает анимацию в направлении указанной цели
    bool PlayDirectional(
        GameObject& object,
        const std::string& prefix,
        const GameObject* target = nullptr,
        bool resumeMovement = true
    ) const;

    // Обновляет анимации всех объектов сцены
    void Update(Scene& scene, float dt) const;
};