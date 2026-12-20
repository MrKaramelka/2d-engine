#pragma once
#include <SDL.h>

class GameObject;

class Physics {
public:
    static bool CheckAABB(const SDL_Rect& a, const SDL_Rect& b);
    static bool IsCircle(const GameObject& object);
    static bool CheckColliders(SDL_Rect a,const GameObject* first,SDL_Rect b,const GameObject* second);
};