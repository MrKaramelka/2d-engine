#include "AnimatedGameObject.h"

AnimatedGameObject::AnimatedGameObject(float x, float y, SDL_Texture* tex, int frameWidth, int frameHeight, int numFrames, float frameDuration) :
    GameObject(x, y, tex), frameWidth(frameWidth), frameHeight(frameHeight), numFrames(numFrames), frameDuration(frameDuration) {
    // Размеры самого объекта на экране приравниваем к размеру одного кадра
    width = frameWidth;
    height = frameHeight;
}

void AnimatedGameObject::Update(float dt) {
    // Вызываем Update из базового класса, чтобы работало движение (position += velocity)
    GameObject::Update(dt);

    //проверка персонаж двгаеться
    if (velocity.x != 0.0f || velocity.y != 0.0f) {

        if (velocity.x > 0) {
            currentRow = 3; // вправо
        }
        else if (velocity.x < 0) {
            currentRow = 2; // влево
        }
        else if (velocity.y > 0) {
            currentRow = 0; // вниз
        }
        else if (velocity.y < 0) {
            currentRow = 1; // вверх
        }

        // Считаем время для анимации анимируем
        timer += dt;
        if (timer >= frameDuration) {
            timer -= frameDuration; // Сбрасываем таймер, сохраняя остаток для точности
            currentFrame = (currentFrame + 1) % numFrames;
        }
    }
    else {
        //возращаем в стандартную позу
        currentFrame = 0;
        timer = 0.0f;
    }
}

void AnimatedGameObject::Draw(Renderer* renderer, const Camera2D* camera) {
    if (texture && renderer) {
        // Вычисляем координату X на спрайтшите, где начинается текущий кадр
        int srcX = currentFrame * frameWidth;
        int srcY = currentRow * frameHeight; // кадры зависят от ряда

        renderer->DrawTexture(texture, srcX, srcY, frameWidth, frameHeight, static_cast<int>(position.x), static_cast<int>(position.y), width, height, camera);
    }
}