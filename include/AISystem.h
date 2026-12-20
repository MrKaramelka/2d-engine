#pragma once

class Scene;
class GameObject;
class FactionManager;

// Система управления искусственным интеллектом сущностей
class AISystem {
public:
    // Обновляет поведение всех объектов с компонентом AIController
    void Update(
        Scene& scene,
        const FactionManager& factionManager,
        int worldWidth,
        int worldHeight,
        float dt,
        const GameObject* excludedObject = nullptr
    ) const;
};