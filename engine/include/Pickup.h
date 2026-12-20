#pragma once

#include "GameObject.h"
#include <string>

class Pickup : public GameObject {
private:
    std::string id;
public:
    Pickup(float x, float y, const std::string& id, SDL_Texture* texture) : GameObject(x, y, texture), id(id) {
        width = 44;
        height = 36;
    }

    const std::string& GetId() const {
        return id;
    }

    void Draw(Renderer* renderer, const Camera2D* camera = nullptr) override {
        if (texture) {
            GameObject::Draw(renderer, camera);
            return;
        }

        int x = static_cast<int>(position.x);
        int y = static_cast<int>(position.y);

        if (camera) {
            x -= static_cast<int>(camera->position.x);
            y -= static_cast<int>(camera->position.y);
        }

        renderer->DrawRect(x, y, width, height, 38, 140, 80);
    }
};