#include "AIController.h"
#include "Pathfinder.h"
#include <algorithm>
#include <cmath>

// Сохраняет настройки поведения сущности.
AIController::AIController(const AIConfig& config) : config(config) {
}

// Вычисляет центр игрового объекта.
Vec2 AIController::GetCenter(const GameObject& obj) {
    return {obj.position.x + obj.width / 2.0f, obj.position.y + obj.height / 2.0f};
}

// Вычисляет евклидово расстояние между точками.
float AIController::Distance(const Vec2& a, const Vec2& b) {
    return std::hypot(b.x - a.x, b.y - a.y);
}

// движение  целе
void AIController::MoveTowards(GameObject& obj, const Vec2& destination, float speed, float dt,
                               float stopDistance) {
    Vec2 center = GetCenter(obj);

    float dx = destination.x - center.x;
    float dy = destination.y - center.y;
    float distance = std::hypot(dx, dy);

    if (distance <= stopDistance || speed <= 0.0f) {
        return;
    }

    float moveSpeed = std::min(speed, (distance - stopDistance) / dt);

    obj.velocity = {dx / distance * moveSpeed, dy / distance * moveSpeed};
}

// Возвращает текущее состояние ИИ.
AIState AIController::GetState() const {
    return state;
}

// Сбрасывает состояние, маршрут и таймер пересчёта.
void AIController::Reset() {
    patrolIndex = 0;
    state = AIState::Idle;
    chasePath.clear();
    nextWaypoint = 0;
    replanIn = 0.0f;
}

// Выбирает преследование, патруль или ожидание.
void AIController::Update(GameObject& obj, const GameObject* target, const Scene& scene, int worldWidth,
                          int worldHeight, float dt) {
    obj.velocity = {};

    if (dt <= 0.0f) {
        return;
    }

    Vec2 center = GetCenter(obj);

    //Преследование цели
    // В погоне разрешаем врагу отойти дальше, пока он обходит препятствие.
    const float chaseRange = GetSearchRange();

    if (target && Distance(center, GetCenter(*target)) <= chaseRange) {
        state = AIState::Chase;
        replanIn -= dt;

        if (replanIn <= 0.0f) {
            chasePath =
                Pathfinder::FindPath(scene, obj, *target, worldWidth, worldHeight, config.stopDistance);

            nextWaypoint = 0;
            replanIn = config.replanInterval;
        }

        while (nextWaypoint < chasePath.size() && Distance(center, chasePath[nextWaypoint]) <= 0.01f) {
            ++nextWaypoint;
        }

        if (nextWaypoint < chasePath.size()) {
            MoveTowards(obj, chasePath[nextWaypoint], config.chaseSpeed, dt, 0.0f);
        }

        return;
    }

    if (state == AIState::Chase) {
        chasePath.clear();
        nextWaypoint = 0;
        replanIn = 0.0f;
    }

    //Ожидание
    if (config.patrolPoints.empty()) {
        state = AIState::Idle;
        return;
    }

    //Патрулирование
    state = AIState::Patrol;

    if (Distance(center, config.patrolPoints[patrolIndex]) <= 1.0f) {
        patrolIndex = (patrolIndex + 1) % config.patrolPoints.size();
    }

    MoveTowards(obj, config.patrolPoints[patrolIndex], config.patrolSpeed, dt, 0.0f);
}

// Определяет радиус поиска в зависимости от состояния ИИ.
float AIController::GetSearchRange() const {

    if (state == AIState::Chase) {
        return std::max(config.detectionRange, config.loseRange);
    }

    return config.detectionRange;
}
