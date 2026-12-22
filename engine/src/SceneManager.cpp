#include "SceneManager.h"
#include "EngineContext.h"
#include <utility>

// Отрисовывает игровой мир текущей сцены.
void GameScene::OnRender(EngineContext& context) {
    world.Draw(&context.renderer);
}

// Регистрирует фабрику сцены по имени.
bool SceneManager::Register(std::string name, Factory factory) {
    if (name.empty() || !factory)
        return false;
    return factories.emplace(std::move(name), std::move(factory)).second;
}

// Запоминает запрос на переключение сцены.
bool SceneManager::Request(const std::string& name) {
    if (!factories.count(name))
        return false;
    pending = name;
    return true;
}

// Запрашивает повторное создание текущей сцены.
bool SceneManager::Reload() {
    return Request(currentName);
}

// Выполняет отложенный переход между сценами.
bool SceneManager::ApplyPending(EngineContext& context) {
    if (pending.empty())
        return false;
    auto name = std::exchange(pending, {});
    auto next = factories.at(name)();
    if (!next)
        return false;
    if (current)
        current->OnExit(context);
    current = std::move(next);
    currentName = std::move(name);
    current->OnEnter(context);
    return true;
}

// Завершает текущую сцену и освобождает её.
void SceneManager::Shutdown(EngineContext& context) {
    if (current)
        current->OnExit(context);
    current.reset();
    currentName.clear();
    pending.clear();
}
