#include "AnimatedGameObject.h"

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