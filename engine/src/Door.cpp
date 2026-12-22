#include "Door.h"
#include "Physics.h"

// Создаёт дверь с исходными параметрами.
Door::Door(float x, float y, SDL_Texture* texture) : GameObject(x, y, texture) {
    width = 128;
    height = 128;
    isSolid = true;
}

// Обрабатывает попытку взаимодействия с дверью.
bool Door::TryInteract(const GameObject& actor) {
    if (!isSolid) {
        return false;
    }

    constexpr int interactRange = 16;
    SDL_Rect area = GetCollider();
    area.x -= interactRange;
    area.y -= interactRange;
    area.w += interactRange * 2;
    area.h += interactRange * 2;

    if (!Physics::CheckAABB(area, actor.GetCollider())) {
        return false;
    }

    isSolid = false;
    return true;
}

// Отрисовывает дверь в её текущем состоянии.
void Door::Draw(Renderer* renderer, const Camera2D* camera) {
    if (isSolid) {
        GameObject::Draw(renderer, camera);
    }
}
