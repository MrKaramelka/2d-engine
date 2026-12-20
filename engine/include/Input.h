#pragma once
#include <SDL.h>

class Input {
public:
    //возращает true если кнопка зажата
    static bool IsKeyHeld(SDL_Scancode key);
};