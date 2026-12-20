#include "MovementSystem.h"
#include "GameObject.h"
#include "Scene.h"

// Перемещение объекта с проверкой столкновения
void MovementSystem::MoveAxis(GameObject& object, const Scene& scene, const Vec2& displacement) const {

    // Если движение отсутствует, проверка не нужна
    if (displacement.x == 0.0f &&
        displacement.y == 0.0f) {

        return;
    }

    // Вычисляем предполагаемую новую позицию
    Vec2 nextPosition =
        object.position + displacement;

    // Получаем коллайдер в новой позиции
    SDL_Rect nextCollider =
        object.GetColliderAt(nextPosition);

    // Проверяем наличие препятствий
    if (scene.CheckCollision(
        nextCollider,
        &object
    )) {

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

        // Рассчитываем смещение за текущий кадр
        float moveX = object->velocity.x * dt;
        float moveY = object->velocity.y * dt;

        // Перемещаем объект по горизонтальной оси
        MoveAxis(
            *object,
            scene,
            Vec2{moveX, 0.0f}
        );

        // Перемещаем объект по вертикальной оси
        MoveAxis(
            *object,
            scene,
            Vec2{0.0f, moveY}
        );
    }
}
