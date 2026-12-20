#pragma once
#include "GameObject.h"

class Door: public GameObject {
public:
    Door(float x, float y, SDL_Texture* texture);

    bool TryInteract(const GameObject& actor) override;
    void Draw (Renderer* renderer, const Camera2D* camera = nullptr) override;
};