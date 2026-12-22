#pragma once

#include "GameObject.h"
#include "Component.h"
#include <cstddef>
#include <vector>

class Scene;

enum class AIState {
    Idle, //Пучтой
    Patrol, // Патруль
    Chase // Погоня
};

struct AIConfig {
    std::vector<Vec2> patrolPoints;

    float patrolSpeed = 90.0f;
    float chaseSpeed = 140.0f; //преследование
    float detectionRange = 240.0f;
    float stopDistance = 90.0f;  
    float loseRange = 480.0f;
    float replanInterval = 0.25f; //интервал пересроения маршрута
};

class AIController: public Component {
private:
    AIConfig config;
    std::size_t patrolIndex = 0;
    AIState state = AIState::Idle;
    std::vector<Vec2> chasePath;
    std::size_t nextWaypoint = 0;
    float replanIn = 0.0f;

    static Vec2 GetCenter(const GameObject& obj);
    static float Distance(const Vec2& a, const Vec2& b);
    static void MoveTowards(GameObject& obj, const Vec2& destination, float speed, float dt, float stopDistance);
public:
    explicit AIController(const AIConfig& config);

    AIState GetState() const;
    void Reset();
    void Update(
    GameObject& obj, const GameObject* target,
    const Scene& scene, int worldWidth, int worldHeight, float dt
    );

    float GetSearchRange() const;
};

