#pragma once

class GameObject;

class Component {
public:
    virtual ~Component() = default;

    virtual void OnUpdate(GameObject& owner, float dt) {}
};