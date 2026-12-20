#include "GameObject.h"
#include "Collider.h"

GameObject::GameObject(float x, float y, SDL_Texture* tex) {
    position.x = x;
    position.y = y;
    texture = tex;
}

// Базовое обновление логики (простое движение)
void GameObject::Update(float dt) {
    // Управление перемещением осуществляется в MovementSystem
    for (auto& pair : components) {
        pair.second->OnUpdate(*this, dt);
    }
}

// Базовая отрисовка
void GameObject::Draw(Renderer* renderer, const Camera2D* camera) {
    if (texture && renderer) {
        // Кастуем float координаты в int для рендера
        renderer->DrawTexture(texture, static_cast<int>(position.x), static_cast<int>(position.y), width, height, camera);
    }
}

SDL_Rect GameObject::GetCollider() const {
    return GetColliderAt(position);
}

bool GameObject::CanCollideWith(const GameObject& other) const {
    // Сохраняем существующие группы коллизий
    if (collisionGroup != 0 &&
        collisionGroup == other.collisionGroup) {

        return false;
    }

    const auto* first =
        GetComponent<Collider>();

    const auto* second =
        other.GetComponent<Collider>();

    std::uint32_t firstLayer = first
        ? first->GetConfig().layer
        : CollisionLayer::Default;

    std::uint32_t firstMask = first
        ? first->GetConfig().mask
        : CollisionLayer::All;

    std::uint32_t secondLayer = second
        ? second->GetConfig().layer
        : CollisionLayer::Default;

    std::uint32_t secondMask = second
        ? second->GetConfig().mask
        : CollisionLayer::All;

    // Проверяем разрешение столкновения
    // в обе стороны
    return (firstMask & secondLayer) != 0 && (secondMask & firstLayer) != 0;
}

SDL_Rect GameObject::GetLocalCollider() const {

    const auto* collider = GetComponent<Collider>();

    // Если компонент не установлен,
    // используем стандартные размеры объекта
    if (!collider) {
        return {
            0,
            0,
            width,
            height
        };
    }

    const ColliderConfig& config =
        collider->GetConfig();

    return {
        config.offsetX,
        config.offsetY,

        config.width > 0
            ? config.width
            : width,

        config.height > 0
            ? config.height
            : height
    };
}

SDL_Rect GameObject::GetColliderAt(
    const Vec2& worldPosition
) const {

    SDL_Rect rect = GetLocalCollider();

    rect.x = static_cast<int>(
        worldPosition.x + rect.x
    );

    rect.y = static_cast<int>(
        worldPosition.y + rect.y
    );

    return rect;
}

