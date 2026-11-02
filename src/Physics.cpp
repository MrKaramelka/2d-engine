#include "Physics.h"

bool Physics::CheckAABB(const SDL_Rect& a, const SDL_Rect& b) {
    //a левее b
    if (a.x + a.w <= b.x) return false;
    //a правее b
    if (a.x >= b.x + b.w) return false;
    //a выше b
    if (a.y + a.h <= b.y) return false;
    //a нижк b
    if (a.y >= b.y + b.h) return false;

    return true;
}