#pragma once

#include "GameObject.h"
#include "Physics.h"
#include <functional>

class Interactable;

struct InteractionConfig {
    SDL_Scancode key = SDL_SCANCODE_E;
    int range = 16;
    int width = 100;
    int height = 100;

    std::function<bool(Interactable&, const GameObject&)> onInteract;
};

class Interactable : public GameObject {
private:
    InteractionConfig config;
public:
    bool visible = true;
    bool interactionEnabled = true;

    Interactable(float x, float y, SDL_Texture* texture, const InteractionConfig& config) : GameObject(x, y, texture), config(config) {
        width = config.width;
        height = config.height;
    }

    void Setkey(SDL_Scancode newKey) {
        config.key = newKey;
    }

    bool TryInteract(const GameObject& actor, SDL_Scancode key) override {
        if (!interactionEnabled || key != config.key || !config.onInteract) {
            return false;
        }

        SDL_Rect area = GetCollider();

        area.x -= config.range;
        area.y -= config.range;
        area.w += config.range * 2;
        area.h += config.range * 2;

        if (!Physics::CheckAABB(area, actor.GetCollider())) {
            return false;
        }

        return config.onInteract(*this, actor);
    }

    void Draw(Renderer* renderer, const Camera2D* camera = nullptr) override {
        if (visible) {
            GameObject::Draw(renderer, camera);
        }
    }
};