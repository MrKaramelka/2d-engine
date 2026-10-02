#include "GameObject.h"

GameObject::GameObject(float x, float y, SDL_Texture* tex) {
    position.x = x;
    position.y = y;
    texture = tex;
}

// Базовое обновление логики (простое движение)
void GameObject::Updata(float dt) {
    position += velocity * dt;
}

// Базовая отрисовка
void GameObject::Draw(Renderer* renderer) {
    if (texture && renderer) {
        // Кастуем float координаты в int для рендера
        renderer->DrawTexture(texture, static_cast<int>(position.x), static_cast<int>(position.y), width, height);
    }
}