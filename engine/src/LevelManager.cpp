#include "LevelManager.h"
#include "Pickup.h"
#include <iostream>

// Сохраняет ссылки на сцену, карту, камеру и фабрику.
LevelManager::LevelManager(Scene& scene, Tilemap& tilemap, Camera2D& camera, TextureManager& texManager)
    : scene(scene), tilemap(tilemap), camera(camera), entityFactory(texManager) {
}

// Добавляет конфигурацию уровня.
void LevelManager::AddLevel(const LevelConfig& config) {
    levels.push_back(config);
}

// Загружает карту, коллайдеры и объекты выбранного уровня.
bool LevelManager::LoadLevel(int index) {
    if (index < 0 || index >= static_cast<int>(levels.size())) {
        std::cerr << "LevelManager Error: Invalid level index " << index << "\n";
        return false;
    }

    const LevelConfig& cfg = levels[index];

    // 1 загружаем сетку тайлов
    if (!tilemap.LoadFromFile(cfg.mapPath, cfg.layers)) {
        std::cerr << "LevelManager Error: Failed to load map " << cfg.mapPath << "\n";
        return false;
    }

    // 2 очищаем старые обекты и стены со сцены
    scene.Clear();

    // 3 генерируем коллайдеры для нового уроня
    tilemap.PopulateColliders(scene, cfg.solidTileID);

    // Создаём игровые объекты через фабрику
    for (const auto& objCfg : cfg.objects) {

        auto object = entityFactory.Create(objCfg);

        scene.AddObject(std::move(object));
    }

    tilemap.ApplyBoundsToCamera(camera);

    currentLevelIndex = index;
    return true;
}

// Пытается загрузить следующий уровень.
bool LevelManager::LoadNextLevel() {
    if (levels.empty()) {
        return false;
    }

    int nextIndex = (currentLevelIndex + 1) % static_cast<int>(levels.size());
    return LoadLevel(nextIndex);
}

// Перезагружает текущий уровень.
bool LevelManager::ReloadCurrentLevel() {
    if (currentLevelIndex < 0)
        return false;
    return LoadLevel(currentLevelIndex);
}

// Возвращает точку появления игрока.
Vec2 LevelManager::GetCurrentSpawnPoint() const {
    if (currentLevelIndex >= 0 && currentLevelIndex < static_cast<int>(levels.size())) {
        return levels[currentLevelIndex].playerSpawn;
    }

    return Vec2{100.0f, 100.0f};
}

// Возвращает идентификатор тайла выхода.
int LevelManager::GetCurrentExitTileID() const {
    if (currentLevelIndex >= 0 && currentLevelIndex < static_cast<int>(levels.size())) {
        return levels[currentLevelIndex].exitTileID;
    }

    return -1;
}
