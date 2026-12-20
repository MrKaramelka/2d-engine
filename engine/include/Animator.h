#pragma once

#include <SDL.h>
#include <string>
#include <vector>
#include <unordered_map>
#include <cstddef>

struct AnimationClip {
    // Координаты кадров на спрайтшите
    std::vector<SDL_Rect> frames;

    // Продолжительность одного кадра
    float frameDuration = 0.1f;

    // Повторяется ли анимация
    bool loop = true;

    // Дополнительная текстура анимации
    SDL_Texture* texture = nullptr;
};

class Animator {
private:
    std::unordered_map<std::string, AnimationClip> animations;

    std::string currentAnimation;

    std::size_t currentFrame = 0;

    float timer = 0.0f;

    bool finished = false;

public:
    bool AddAnimation(
        const std::string& name,
        const AnimationClip& clip
    );

    bool Play(
        const std::string& name,
        bool restart = false
    );

    void Update(float dt);

    SDL_Rect GetCurrentFrame() const;

    SDL_Texture* GetCurrentTexture() const;

    const std::string& GetCurrentAnimation() const;

    bool IsFinished() const;
};