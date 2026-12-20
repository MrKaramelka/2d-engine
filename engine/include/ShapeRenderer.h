#pragma once
#include "Component.h"
#include <SDL.h>
class Renderer;
class Camera2D;
enum class ShapeType { Rectangle, Circle, Outline };
class ShapeRenderer : public Component {
public:
    ShapeType type = ShapeType::Rectangle;
    SDL_Color color{255,255,255,255};
    ShapeRenderer() = default;
    ShapeRenderer(ShapeType type, SDL_Color color) : type(type), color(color) {}
    void Draw(const GameObject& object, Renderer& renderer, const Camera2D* camera) const;
};

