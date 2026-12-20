#pragma once
#include "Window.h"
#include "Renderer.h"
#include "ResourceManager.h"
#include "AudioManager.h"
#include "EventManager.h"
#include "SceneManager.h"
#include "SystemManager.h"
#include "InputActionMap.h"
#include "EngineTime.h"
#include "Logger.h"
#include "Profiler.h"
#include "PrefabManager.h"
#include "TimerManager.h"
#include "TweenSystem.h"
#include "UIManager.h"
#include <memory>

// Сервисы существуют в течение одного приложения, без глобальных экземпляров.
class EngineContext {
public:
    Window& window;
    Renderer& renderer;
    ResourceManager resources;
    std::unique_ptr<AudioManager> audio;
    EventManager events;
    SystemManager systems;
    InputActionMap input;
    Time time;
    Logger logger;
    Profiler profiler;
    PrefabManager prefabs;
    TimerManager timers;
    TweenSystem tweens;
    UIManager ui;
    SceneManager scenes;
    EngineContext(Window& window, Renderer& renderer, std::filesystem::path root, bool enableAudio);
};

