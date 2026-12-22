#include "Rigidbody2D.h"
#include "GameObject.h"

// Мгновенно добавляет переданное изменение скорости объекту.
void Rigidbody2D::AddImpulse(GameObject& object, Vec2 deltaVelocity) {
    object.velocity += deltaVelocity;
}
