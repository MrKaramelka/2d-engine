#include "GameObject.h"

GameObject::GameObject(float x, float y, SDL_Texture* tex) {
    position.x = x;
    position.y = y;
    texture = tex;
}

// Базовое обновление логики (простое движение)
void GameObject::Update(float dt) {
    // управление по осям x и y происходит в Scene::Update
}

// Базовая отрисовка
void GameObject::Draw(Renderer* renderer, const Camera2D* camera) {
    if (texture && renderer) {
        // Кастуем float координаты в int для рендера
        renderer->DrawTexture(texture, static_cast<int>(position.x), static_cast<int>(position.y), width, height, camera);
    }
}

SDL_Rect GameObject::GetCollider() const {
    return {
        static_cast<int>(position.x),
        static_cast<int>(position.y),
        width,
        height
    };
}