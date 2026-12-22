#include "Animator.h"
#include <cmath>

// Проверяет кадры и регистрирует клип по имени.
bool Animator::AddAnimation(const std::string& name, const AnimationClip& clip) {
    if (name.empty() || clip.frames.empty() || clip.frameDuration <= 0.0f ||
        !std::isfinite(clip.frameDuration)) {
        return false;
    }

    for (const auto& frame : clip.frames) {
        if (frame.x < 0 || frame.y < 0 || frame.w <= 0 || frame.h <= 0) {
            return false;
        }
    }

    return animations.emplace(name, clip).second;
}

// Выбирает клип и при необходимости начинает его заново.
bool Animator::Play(const std::string& name, bool restart) {
    if (animations.find(name) == animations.end()) {
        return false;
    }

    if (currentAnimation == name && !restart) {
        return true;
    }

    currentAnimation = name;

    currentFrame = 0;
    timer = 0.0f;
    finished = false;

    return true;
}

// Накапливает время и переключает кадры с учётом зацикливания.
void Animator::Update(float dt) {
    auto it = animations.find(currentAnimation);

    if (it == animations.end() || finished || dt <= 0.0f || !std::isfinite(dt)) {
        return;
    }

    const AnimationClip& clip = it->second;

    // Накапливаем время до следующего кадра.
    timer += dt;

    // Для повторяющейся анимации пропускаем целые циклы.
    if (clip.loop) {
        float totalDuration = clip.frameDuration * clip.frames.size();

        timer = std::fmod(timer, totalDuration);
    }

    // При большом dt за одно обновление могут смениться несколько кадров.
    while (timer >= clip.frameDuration) {
        timer -= clip.frameDuration;

        if (currentFrame + 1 < clip.frames.size()) {
            ++currentFrame;
        } else if (clip.loop) {
            currentFrame = 0;
        } else {
            finished = true;
            timer = 0.0f;
            break;
        }
    }
}

// Возвращает прямоугольник текущего кадра.
SDL_Rect Animator::GetCurrentFrame() const {
    auto it = animations.find(currentAnimation);

    if (it == animations.end()) {
        return {0, 0, 0, 0};
    }

    return it->second.frames[currentFrame];
}

// Возвращает дополнительную текстуру текущего клипа.
SDL_Texture* Animator::GetCurrentTexture() const {
    auto it = animations.find(currentAnimation);

    if (it == animations.end()) {
        return nullptr;
    }

    return it->second.texture;
}

// Возвращает имя активного клипа.
const std::string& Animator::GetCurrentAnimation() const {
    return currentAnimation;
}

// Проверяет завершение конечной анимации.
bool Animator::IsFinished() const {
    return finished;
}
