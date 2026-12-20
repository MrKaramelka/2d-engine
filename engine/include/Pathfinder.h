#pragma once

#include "Vec2.h"
#include <vector>

class GameObject;
class Scene;

namespace Pathfinder {
    std::vector<Vec2> FindPath(
        const Scene& scene,
        const GameObject& mover,
        const GameObject& target,
        int worldWidth,
        int worldHeight,
        float stopDistance
    );
}