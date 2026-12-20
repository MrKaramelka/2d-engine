#include "HealthBarSystem.h"
#include "GameObject.h"
#include "Health.h"
#include "Renderer.h"
#include "Camera2D.h"
#include "Scene.h"
#include <algorithm>

// Отрисовывает фон и заполненную часть полоски здоровья
void HealthBarSystem::DrawBar(Renderer& renderer,int x,int y,
    int width,float ratio,const HealthBarConfig& config) const {

    // Проверяем корректность размеров
    if (width <= 0 || config.height <= 0) {
        return;
    }

    // Ограничиваем коэффициент здоровья диапазоном от 0 до 1
    ratio = std::clamp(ratio, 0.0f, 1.0f);

    // Вычисляем ширину заполненной части полоски
    int filledWidth = static_cast<int>(
        width * ratio
    );

    // Отрисовываем фон полоски
    renderer.DrawRect(
        x,
        y,
        width,
        config.height,
        config.backgroundColor.r,
        config.backgroundColor.g,
        config.backgroundColor.b,
        config.backgroundColor.a
    );

    // Отрисовываем оставшееся здоровье
    if (filledWidth > 0) {

        renderer.DrawRect(
            x,
            y,
            filledWidth,
            config.height,
            config.fillColor.r,
            config.fillColor.g,
            config.fillColor.b,
            config.fillColor.a
        );
    }
}

// Отображает здоровье объекта в экранных координатах
void HealthBarSystem::DrawScreen(
    const GameObject& object,
    Renderer& renderer,
    int x,
    int y,
    const HealthBarConfig& config
) const {

    // Получаем компонент здоровья
    const auto* health =
        object.GetComponent<Health>();

    // Если объект не обладает здоровьем
    if (!health) {
        return;
    }

    // При необходимости скрываем полное здоровье
    if (!config.showFullHealth &&
        health->GetCurrent() == health->GetMax()) {

        return;
    }

    // Определяем ширину полоски
    int width = config.width > 0
        ? config.width
        : object.width;

    // Отрисовываем полоску
    DrawBar(
        renderer,
        x,
        y,
        width,
        health->GetRatio(),
        config
    );
}

// Отображает полоску здоровья над объектом с учётом камеры
void HealthBarSystem::DrawWorldBar(
    const GameObject& object,
    Renderer& renderer,
    const Camera2D& camera,
    const HealthBarConfig& config
) const {

    // Определяем ширину полоски
    int width = config.width > 0
        ? config.width
        : object.width;

    // Переводим мировые координаты в экранные
    int x =
        static_cast<int>(object.position.x) -
        static_cast<int>(camera.position.x);

    int y =
        static_cast<int>(object.position.y) -
        static_cast<int>(camera.position.y);

    // Центрируем полоску относительно объекта
    x += (object.width - width) / 2;

    // Применяем пользовательское смещение
    x += config.offsetX;
    y += config.offsetY;

    // Отрисовываем полоску в рассчитанных координатах
    DrawScreen(
        object,
        renderer,
        x,
        y,
        config
    );
}

// Отрисовывает здоровье всех сущностей сцены
void HealthBarSystem::DrawWorld(
    Scene& scene,
    Renderer& renderer,
    const Camera2D& camera,
    const GameObject* excludedObject,
    const HealthBarConfig& config
) const {

    // Получаем все объекты с компонентом здоровья
    for (GameObject* object :
         scene.GetObjectsWithComponent<Health>()) {

        // Пропускаем исключённый объект
        if (object == excludedObject) {
            continue;
        }

        // Отображаем здоровье над сущностью
        DrawWorldBar(
            *object,
            renderer,
            camera,
            config
        );
    }
}