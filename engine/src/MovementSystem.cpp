#include "MovementSystem.h"
#include "GameObject.h"
#include "Scene.h"
#include "Rigidbody2D.h"
#include <cmath>
#include <algorithm>

// Перемещение объекта с проверкой столкновения
void MovementSystem::MoveAxis(GameObject& object, const Scene& scene, const Vec2& displacement) const {

    // Если движение отсутствует, проверка не нужна
    if (displacement.x == 0.0f && displacement.y == 0.0f) {

        return;
    }

    if (continuous) {
        float length = std::abs(displacement.x) + std::abs(displacement.y);
        if (!std::isfinite(length))
            return;
        // Ограничиваем аварийно большой шаг; лучше потерять движение, чем пройти стену.
        if (length > 10000) {
            object.movementBlocked = true;
            return;
        }

        int steps = std::max(1, int(std::ceil(length)));
        Vec2 start = object.position;
        for (int i = 1; i <= steps; ++i) {
            auto next = start + displacement * (float(i) / steps);
            if (scene.CheckCollision(object.GetColliderAt(next), &object)) {
                object.movementBlocked = true;
                return;
            }

            object.position = next;
        }

        return;
    }
    // Вычисляем предполагаемую новую позицию
    Vec2 nextPosition = object.position + displacement;

    // Получаем коллайдер в новой позиции
    SDL_Rect nextCollider = object.GetColliderAt(nextPosition);

    // Проверяем наличие препятствий
    if (scene.CheckCollision(nextCollider, &object)) {

        object.movementBlocked = true;

        return;
    }

    // Если препятствий нет, перемещаем объект
    object.position = nextPosition;
}

// Обновление физического перемещения объектов сцены
void MovementSystem::Update(Scene& scene, float dt) const {

    // Получаем все игровые объекты
    for (GameObject* object : scene.GetObjects()) {

        // Сбрасываем состояние блокировки движения
        object->movementBlocked = false;

        // Не перемещаем объекты при отсутствии времени кадра
        if (dt <= 0.0f) {
            continue;
        }

        auto* body = object->GetComponent<Rigidbody2D>();
        if (body && body->enabled) {
            body->grounded = false;
            object->velocity += (body->gravity + body->acceleration) * dt;
            object->velocity = object->velocity * std::exp(-std::max(0.0f, body->damping) * dt);
            body->acceleration = {};
        }
        // Рассчитываем смещение за текущий кадр
        float moveX = object->velocity.x * dt;
        float moveY = object->velocity.y * dt;

        // Перемещаем объект по горизонтальной оси
        MoveAxis(*object, scene, Vec2{moveX, 0.0f});

        bool horizontalBlocked = object->movementBlocked;
        if (body && body->enabled && horizontalBlocked)
            object->velocity.x = 0;
        object->movementBlocked = false;
        // Перемещаем объект по вертикальной оси
        MoveAxis(*object, scene, Vec2{0.0f, moveY});
        if (body && body->enabled && object->movementBlocked) {
            body->grounded = moveY > 0;
            object->velocity.y = 0;
        }

        object->movementBlocked = horizontalBlocked || object->movementBlocked;
    }
}
