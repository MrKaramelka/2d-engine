#pragma once
#include "Vec2.h"
#include <optional>
#include <cstdint>
class Scene;
struct RaycastHit { std::uint64_t objectId; Vec2 point; float distance; };
// Ближайшее пересечение отрезка с коллайдером.
std::optional<RaycastHit> Raycast(Scene& scene,Vec2 from,Vec2 to,
                                 std::uint64_t ignore=0,bool solidsOnly=true);

