#include "LevelManager.h"
#include "Pickup.h"
#include <iostream>

LevelManager::LevelManager(Scene& scene, Tilemap& tilemap, Camera2D& camera, TextureManager& texManager) :
    scene(scene), tilemap(tilemap), camera(camera), texManager(texManager) {}

void LevelManager::AddLevel(const LevelConfig& config) {
    levels.push_back(config);
}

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

    // создаем статические обекты
    for (const auto& objCfg : cfg.objects) {

        SDL_Texture* texture = texManager.Get(objCfg.textureKey);

        if (objCfg.type == ObjectSpawnType::Pickup) {
            scene.AddObject(std::make_unique<Pickup>(
                objCfg.position.x, objCfg.position.y, objCfg.pickupId, texture
            ));
            continue;
        }
        //
        if (objCfg.type == ObjectSpawnType::Interactable) {
            auto obj = std::make_unique<Interactable>(
                objCfg.position.x, 
                objCfg.position.y, 
                texture,
                objCfg.interaction
            );

            obj->isSolid = objCfg.isSolid;

            scene.AddObject(std::move(obj));
            continue;
        }

        auto obj = std::make_unique<GameObject>(
            objCfg.position.x, objCfg.position.y, texture
        );
        obj->isSolid = objCfg.isSolid;
        scene.AddObject(std::move(obj));
    }

    tilemap.ApplyBoundsToCamera(camera);

    currentLevelIndex = index;
    return true;
}

bool LevelManager::LoadNextLevel() {
    if (levels.empty()) {
        return false;
    }

    int nextIndex = (currentLevelIndex + 1) % static_cast<int>(levels.size());
    return LoadLevel(nextIndex);
}

bool LevelManager::ReloadCurrentLevel() {
    if (currentLevelIndex < 0) return false;
    return LoadLevel(currentLevelIndex);
}

Vec2 LevelManager::GetCurrentSpawnPoint() const {
    if (currentLevelIndex >= 0 && currentLevelIndex < static_cast<int>(levels.size())) {
        return levels[currentLevelIndex].playerSpawn;
    }
    return Vec2{100.0f, 100.0f};
}

int LevelManager::GetCurrentExitTileID() const {
    if (currentLevelIndex >= 0 && currentLevelIndex < static_cast<int>(levels.size())) {
        return levels[currentLevelIndex].exitTileID;
    }
    return -1;
}