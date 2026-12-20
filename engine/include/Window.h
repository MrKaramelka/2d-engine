#pragma once
#include <SDL.h>
#include <string>
#include <functional>

class Window {
private:
    SDL_Window* window = nullptr;
    bool isRunning = true;

    // Переменные для подсчета Delta Time
    Uint64 lastTime = 0;
    float deltaTime = 0.0f;
public:
    Window (const std::string& title, int width, int height);
    ~Window();
    Window(const Window&) = delete;
    Window& operator=(const Window&) = delete;

    bool ProcessEvents(const std::function<void(const SDL_Event&)>& onEvent = {}); // Обработка ввода (крестик, Escape)
    void Tick(); // Обновление окна и подсчет времени
    bool IsRunning() const {return isRunning;}

    float GetDeltaTime() const {return deltaTime;}

    // Позволяет другим классам (Render) получать сырой указатель SDL_Window*
    SDL_Window* GetNativeWindow() const {return window; }
};