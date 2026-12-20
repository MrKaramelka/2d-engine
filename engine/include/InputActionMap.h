#pragma once
#include <SDL.h>
#include <array>
#include <string>
#include <unordered_map>
#include <vector>

// Привязывает физические клавиши к действиям конкретной игры.
class InputActionMap {
    std::unordered_map<std::string, std::vector<SDL_Scancode>> bindings;
    std::array<bool, SDL_NUM_SCANCODES> held{}, pressed{}, released{};
    bool Check(const std::string&, const std::array<bool, SDL_NUM_SCANCODES>&) const;
public:
    void Bind(std::string action, std::vector<SDL_Scancode> keys);
    void Unbind(const std::string& action);
    void BeginFrame();
    void HandleEvent(const SDL_Event& event);
    bool Held(const std::string& action) const { return Check(action, held); }
    bool Pressed(const std::string& action) const { return Check(action, pressed); }
    bool Released(const std::string& action) const { return Check(action, released); }
};

