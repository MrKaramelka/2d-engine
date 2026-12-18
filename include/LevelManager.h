#pragma once
#include <vector>
#include <string>
#include "Scene.h"
#include "Tilemap.h"
#include "Camera2D.h"
#include "Vec2.h"
#include "TextureManager.h"
#include "Interactable.h"

enum class ObjectSpawnType {
    Static,
    Interactable,
    Pickup
};

struct ObjectSpawn {
    std::string textureKey; // ключ текстуры
    Vec2 position;
    bool isSolid = true;
    ObjectSpawnType type = ObjectSpawnType::Static;
    std::string pickupId{}; // поле обектов для подбора
    InteractionConfig interaction{}; // поле обектов для взаимодействия
};

struct LevelConfig {
    std::string mapPath;
    Vec2 playerSpawn;
    int solidTileID = 1;
    int  exitTileID = 10; // ID тайла перехода
    std::vector<ObjectSpawn> objects; // список обектов для уровня
    std::vector<TileLayerConfig> layers{}; // слои тайлов
};


class LevelManager {
private:
    Scene& scene;
    Tilemap& tilemap;
    Camera2D& camera;
    TextureManager& texManager;

    std::vector<LevelConfig> levels;
    int currentLevelIndex = -1;
public:
    LevelManager(Scene& scene, Tilemap& tilemap, Camera2D& camera, TextureManager& texManager);

    // Зарегистрировать уровень в списке
    void AddLevel(const LevelConfig& config);

    // Загрузить уровень по индексу (0, 1, 2...)
    bool LoadLevel(int index);

    // Переключиться на следующий уровень по кругу
    bool LoadNextLevel();

    //перезагрузить уровень
    bool ReloadCurrentLevel();

    int GetCurrentLevelIndex() const {return currentLevelIndex; }
    Vec2 GetCurrentSpawnPoint() const;

    int GetCurrentExitTileID() const;
};