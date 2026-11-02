#pragma once
#include "GameObject.h"

class AnimatedGameObject : public GameObject {
private:
    int frameWidth;
    int frameHeight;
    int numFrames; // кадры в одном ряду
    int currentFrame = 0; // Текущий кадр в ряду
    int currentRow = 0; // тукущий кадр в столбце
    float frameDuration; // Сколько секунд длится один кадр
    float timer = 0.0f; // Таймер для переключения
public:
    AnimatedGameObject(float x, float y, SDL_Texture* tex, int frameWidth, int frameHeight, int numFrames, float frameDuration);

    void Update(float dt) override; // override - позволяет переопределить метод исключая ошибки
    void Draw(Renderer* renderer, const Camera2D* camera = nullptr) override;
};