#include "TriggerZone.h"
#include "Physics.h"

// Создаёт прямоугольную область триггера.
TriggerZone::TriggerZone(SDL_Rect area) : area(area) {
}

// Проверяет начало контакта объекта с зоной.
bool TriggerZone::CheckEnter(const SDL_Rect& actor) {
    const bool inside = Physics::CheckAABB(area, actor);
    const bool entered = inside && !wasInside;

    wasInside = inside;
    return enabled && entered;
}

// Включает или отключает триггер.
void TriggerZone::SetEnabled(bool value) {
    enabled = value;
}

// Возвращает состояние активности триггера.
bool TriggerZone::IsEnabled() const {
    return enabled;
}

// Сбрасывает сохранённое состояние контакта.
void TriggerZone::ResetContact() {
    wasInside = false;
}

// Возвращает прямоугольную область триггера.
const SDL_Rect& TriggerZone::GetArea() const {
    return area;
}
