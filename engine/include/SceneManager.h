#pragma once
#include <SDL.h>
#include <functional>
#include <memory>
#include <string>
#include <unordered_map>
#include "Scene.h"

class EngineContext;

// Независимый экран/игровой мир. При переходе создаётся новый экземпляр.
class GameScene {
public:
    Scene world;
    virtual ~GameScene() = default;
    virtual void OnEnter(EngineContext&) {}
    virtual void OnExit(EngineContext&) {}
    virtual void OnEvent(EngineContext&, const SDL_Event&) {}
    virtual void OnFixedUpdate(EngineContext&, float) {}
    virtual void OnUpdate(EngineContext&, float dt) { world.Update(dt); }
    virtual void OnRender(EngineContext&);
};

class SceneManager {
    using Factory = std::function<std::unique_ptr<GameScene>()>;
    std::unordered_map<std::string, Factory> factories;
    std::unique_ptr<GameScene> current;
    std::string currentName, pending;
public:
    bool Register(std::string name, Factory factory);
    // Переход откладывается до безопасной границы кадра.
    bool Request(const std::string& name);
    bool Reload();
    bool ApplyPending(EngineContext& context);
    void Shutdown(EngineContext& context);
    GameScene* Current() const { return current.get(); }
    const std::string& CurrentName() const { return currentName; }
};

