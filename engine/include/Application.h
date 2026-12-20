#pragma once
#include "EngineContext.h"

struct ApplicationConfig {
    std::string title = "Engine2D";
    int width = 1280;
    int height = 720;
    std::filesystem::path resourceRoot;
    bool enableAudio = true;
};

// Оборачивает существующие Window и Renderer, не заменяя их интерфейсы.
class Application {
    ApplicationConfig config;
    EngineContext* context = nullptr;
    bool running = false;
protected:
    EngineContext& Context();
    virtual void OnStart() {}
    virtual void OnEvent(const SDL_Event&) {}
    virtual void OnFixedUpdate(float) {}
    virtual void OnUpdate(float) {}
    virtual void OnRender() {}
    virtual void OnShutdown() {}
public:
    explicit Application(ApplicationConfig config = {});
    virtual ~Application() = default;
    int Run();
    void Quit();
};

