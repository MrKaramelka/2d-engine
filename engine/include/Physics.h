#pragma once
#include <SDL.h>

class Physics {
public:
    static bool CheckAABB(const SDL_Rect& a, const SDL_Rect& b);
};