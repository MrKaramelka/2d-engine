#pragma once
#include "Vec2.h"
#include "Renderer.h"
#include <SDL.h>

class GameObject {
public:
    GameObject(float x, float y, SDL_Texture* tex = nullptr);

    // virtual позволяет нам в будущем создавать классы-наследники (например, Player или Enemy), 
    // которые будут менять поведение этих функций
    virtual ~GameObject() = default;
    virtual void Update(float dt);
    virtual void Draw(Renderer* renderer, const Camera2D* camera = nullptr);
    //взаимодействие с объектами
    virtual bool TryInteract(const GameObject&, SDL_Scancode) {return false;}

    SDL_Rect GetCollider() const; //колизии

    //Основные свойсвта объекта
    Vec2 position;
    Vec2 velocity;
    SDL_Texture* texture = nullptr;
    int width = 100;
    int height = 100;

    bool isSolid = false;
    bool movementBlocked = false;
};