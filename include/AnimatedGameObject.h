#pragma once
#include "GameObject.h"
#include "Animator.h"

class AnimatedGameObject : public GameObject {
private:
    Animator animator;

    std::string direction = "down";

    bool automaticMovement = true;
    bool returnToMovement = false;
public:
    AnimatedGameObject(float x, float y, SDL_Texture* tex, int frameWidth, int frameHeight, int numFrames, float frameDuration);

    void Update(float dt) override; // override - позволяет переопределить метод исключая ошибки
    void Draw(Renderer* renderer, const Camera2D* camera = nullptr) override;
    // менеджер анимации
    Animator& GetAnimator();
    // направление (атаки)
    const std::string& GetDirection() const {
        return direction;
    }

    bool PlayAnimation(
        const std::string& name,
        bool resumeMovement = false
    );

    void UseMovementAnimations();
};