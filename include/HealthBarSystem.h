#pragma once

#include <SDL.h>

class Scene;
class GameObject;
class Renderer;
class Camera2D;

// Настройки внешнего вида полоски здоровья
struct HealthBarConfig {

    // Размеры полоски
    int width = 0;
    int height = 6;

    // Смещение относительно объекта в игровом мире
    int offsetX = 0;
    int offsetY = -10;

    // Цвет фона полоски
    SDL_Color backgroundColor{
        52, 48, 57, 255
    };

    // Цвет заполненной части полоски
    SDL_Color fillColor{
        220, 65, 75, 255
    };

    // Отображать полоску при максимальном здоровье
    bool showFullHealth = true;
};

// Система отображения здоровья игровых объектов
class HealthBarSystem {
private:

    // Отрисовывает полоску по заданным координатам
    void DrawBar(
        Renderer& renderer,
        int x,
        int y,
        int width,
        float ratio,
        const HealthBarConfig& config
    ) const;

public:

    // Отображает здоровье объекта в координатах экрана
    void DrawScreen(
        const GameObject& object,
        Renderer& renderer,
        int x,
        int y,
        const HealthBarConfig& config = {}
    ) const;

    // Отображает здоровье над игровым объектом
    void DrawWorldBar(
        const GameObject& object,
        Renderer& renderer,
        const Camera2D& camera,
        const HealthBarConfig& config = {}
    ) const;

    // Отображает здоровье всех подходящих объектов сцены
    void DrawWorld(
        Scene& scene,
        Renderer& renderer,
        const Camera2D& camera,
        const GameObject* excludedObject = nullptr,
        const HealthBarConfig& config = {}
    ) const;
};