#include "AnimatedGameObject.h"
#include <cmath>

AnimatedGameObject::AnimatedGameObject(float x, float y, SDL_Texture* tex, int frameWidth, int frameHeight, int numFrames, float frameDuration) :
    GameObject(x, y, tex) {
    // Размеры самого объекта на экране приравниваем к размеру одного кадра
    width = frameWidth;
    height = frameHeight;

    const char* directions[] = {
        "down",
        "up",
        "left",
        "right"
    };

    for (int row = 0; row < 4; ++row) {
        AnimationClip walkClip;

        walkClip.frameDuration = frameDuration;
        walkClip.loop = true;

        // Создаем кадры движения
        for (int col = 0; col < numFrames; ++col) {
            walkClip.frames.push_back({
                col * frameWidth,
                row * frameHeight,
                frameWidth,
                frameHeight
            });
        }

        animator.AddAnimation(
            std::string("walk_") + directions[row],
            walkClip
        );

        // Создаем анимацию ожидания
        AnimationClip idleClip;

        idleClip.frames.push_back({
            0,
            row * frameHeight,
            frameWidth,
            frameHeight
        });

        animator.AddAnimation(
            std::string("idle_") + directions[row],
            idleClip
        );
    }

    animator.Play("idle_down");
}

void AnimatedGameObject::Update(float dt) {
    GameObject::Update(dt);
}
// Обновляет состояние анимаций объекта
void AnimatedGameObject::UpdateAnimation(float dt) {
    
    // Пользовательская анимация
    if (!automaticMovement) {
        animator.Update(dt);

        if (returnToMovement && animator.IsFinished()) {
            UseMovementAnimations();
        }

        return;
    }

    bool moving =
        velocity.x != 0.0f ||
        velocity.y != 0.0f;

    if (moving) {
        if (velocity.x > 0.0f) {
            direction = "right";
        }
        else if (velocity.x < 0.0f) {
            direction = "left";
        }
        else if (velocity.y > 0.0f) {
            direction = "down";
        }
        else if (velocity.y < 0.0f) {
            direction = "up";
        }

        animator.Play("walk_" + direction);
    }
    else {
        animator.Play("idle_" + direction);
    }

    animator.Update(dt);
}

void AnimatedGameObject::Draw(
    Renderer* renderer,
    const Camera2D* camera
) {
    if (!renderer) return;

    SDL_Texture* animationTexture =
        animator.GetCurrentTexture();

    if (!animationTexture) {
        animationTexture = texture;
    }

    if (!animationTexture) return;

    SDL_Rect frame = animator.GetCurrentFrame();

    if (frame.w <= 0 || frame.h <= 0) {
        GameObject::Draw(renderer, camera);
        return;
    }

    renderer->DrawTexture(
        animationTexture,
        frame.x,
        frame.y,
        frame.w,
        frame.h,
        static_cast<int>(position.x),
        static_cast<int>(position.y),
        width,
        height,
        camera
    );
}

Animator& AnimatedGameObject::GetAnimator() {
    return animator;
}

//позволяет временно отключить автоматический выбор анимации движения
bool AnimatedGameObject::PlayAnimation(
    const std::string& name,
    bool resumeMovement
) {
    if (!animator.Play(name, true)) {
        return false;
    }

    automaticMovement = false;
    returnToMovement = resumeMovement;

    return true;
}

void AnimatedGameObject::UseMovementAnimations() {
    automaticMovement = true;
    returnToMovement = false;
}

// Определяет направление относительно цели
// и запускает соответствующую анимацию
bool AnimatedGameObject::PlayDirectionalAnimation(const std::string& prefix, const GameObject* target, bool resumeMovement) {

    // Используем последнее направление движения
    std::string animationDirection = direction;

    // Если есть цель, определяем направление на неё
    if (target) {

        float dx =
            target->position.x + target->width / 2.0f -
            (position.x + width / 2.0f);

        float dy =
            target->position.y + target->height / 2.0f -
            (position.y + height / 2.0f);

        // Определяем преобладающую ось
        if (std::abs(dx) > std::abs(dy)) {

            animationDirection =
                dx > 0.0f ? "right" : "left";
        }
        else {

            animationDirection =
                dy > 0.0f ? "down" : "up";
        }
    }

    // Формируем имя анимации и запускаем её
    return PlayAnimation(
        prefix + animationDirection,
        resumeMovement
    );
}

