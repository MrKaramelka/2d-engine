#include "Rigidbody2D.h"
#include "GameObject.h"
void Rigidbody2D::AddImpulse(GameObject& object,Vec2 deltaVelocity){object.velocity+=deltaVelocity;}

