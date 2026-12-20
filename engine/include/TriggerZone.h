#pragma once

#include <SDL.h>

class TriggerZone {
public:
    explicit TriggerZone(SDL_Rect area);

    bool CheckEnter(const SDL_Rect& actor);
    void SetEnabled(bool value);
    bool IsEnabled() const;
    void ResetContact();
    const SDL_Rect& GetArea() const;

private:
    SDL_Rect area;
    bool enabled = true;
    bool wasInside = false;
};