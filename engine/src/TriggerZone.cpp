#include "TriggerZone.h"
#include "Physics.h"

TriggerZone::TriggerZone(SDL_Rect area) : area(area) {}

bool TriggerZone::CheckEnter(const SDL_Rect& actor) {
    const bool inside = Physics::CheckAABB(area, actor);
    const bool entered = inside && !wasInside;

    wasInside = inside;
    return enabled && entered;
}

void TriggerZone::SetEnabled(bool value) {
    enabled = value;
}

bool TriggerZone::IsEnabled() const {
    return enabled;
}

void TriggerZone::ResetContact() {
    wasInside = false;
}

const SDL_Rect& TriggerZone::GetArea() const {
    return area;
}