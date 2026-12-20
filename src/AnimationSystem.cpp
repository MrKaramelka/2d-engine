#include "AnimationSystem.h"
#include "AnimatedGameObject.h"
#include "Animator.h"
#include "Scene.h"
#include <cmath>

// Разрезает текстуру на кадры и регистрирует анимации
bool AnimationSystem::AddDirectionalAnimations(GameObject& object,SDL_Texture* texture,const DirectionalAnimationConfig& config) const {

    // Проверяем поддержку анимаций объектом
    auto* animated =
        dynamic_cast<AnimatedGameObject*>(&object);

    // Проверяем корректность настроек
    if (!animated ||
        !texture ||
        config.prefix.empty() ||
        config.directions.empty() ||
        config.frameCount <= 0 ||
        config.frameDuration <= 0.0f ||
        !std::isfinite(config.frameDuration)) {

        return false;
    }

    int sheetWidth = 0;
    int sheetHeight = 0;

    // Получаем исходные размеры спрайтшилда
    if (SDL_QueryTexture(
        texture,
        nullptr,
        nullptr,
        &sheetWidth,
        &sheetHeight
    ) != 0) {

        return false;
    }

    // Количество строк и столбцов спрайтшилда
    int rows = static_cast<int>(
        config.directions.size()
    );

    int cols = config.frameCount;

    // Проверяем достаточность размеров текстуры
    if (sheetWidth < cols ||
        sheetHeight < rows) {

        return false;
    }

    bool allAdded = true;

    // Каждая строка представляет отдельное направление
    for (int row = 0; row < rows; ++row) {

        AnimationClip clip;

        clip.texture = texture;
        clip.frameDuration = config.frameDuration;
        clip.loop = config.loop;

        // Разрезаем строку на отдельные кадры
        for (int col = 0; col < cols; ++col) {

            int x = col * sheetWidth / cols;
            int y = row * sheetHeight / rows;

            int nextX =
                (col + 1) * sheetWidth / cols;

            int nextY =
                (row + 1) * sheetHeight / rows;

            // Сохраняем координаты кадра
            clip.frames.push_back({
                x,
                y,
                nextX - x,
                nextY - y
            });
        }

        // Формируем название анимации
        std::string name =
            config.prefix + config.directions[row];

        // Регистрируем анимацию в Animator
        if (!animated->GetAnimator().AddAnimation(
            name,
            clip
        )) {

            allAdded = false;
        }
    }

    return allAdded;
}

// Запускает анимацию по её названию
bool AnimationSystem::Play(
    GameObject& object,
    const std::string& name,
    bool resumeMovement
) const {

    // Проверяем поддержку анимаций
    auto* animated =
        dynamic_cast<AnimatedGameObject*>(&object);

    if (!animated) {
        return false;
    }

    return animated->PlayAnimation(
        name,
        resumeMovement
    );
}

// Запускает анимацию в направлении цели
bool AnimationSystem::PlayDirectional(
    GameObject& object,
    const std::string& prefix,
    const GameObject* target,
    bool resumeMovement
) const {

    auto* animated =
        dynamic_cast<AnimatedGameObject*>(&object);

    if (!animated) {
        return false;
    }

    return animated->PlayDirectionalAnimation(
        prefix,
        target,
        resumeMovement
    );
}

// Обновляет анимации всех объектов сцены
void AnimationSystem::Update(
    Scene& scene,
    float dt
) const {

    // Перебираем игровые объекты
    for (GameObject* object : scene.GetObjects()) {

        // Получаем только анимированные объекты
        auto* animated =
            dynamic_cast<AnimatedGameObject*>(object);

        if (!animated) {
            continue;
        }

        // Обновляем состояние анимации
        animated->UpdateAnimation(dt);
    }
}