#include "Input.h"

bool Input::IsKeyHeld(SDL_Scancode key) {
    const Uint8* keyboardState = SDL_GetKeyboardState(nullptr);
    return keyboardState[key];
}