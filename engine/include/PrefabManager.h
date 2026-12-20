#pragma once
#include "EntityFactory.h"
#include "Scene.h"
#include <functional>
#include <unordered_map>
#include <filesystem>

// Шаблон хранит настройки, каждый вызов Spawn создаёт новый объект.
class PrefabManager {
    EntityFactory factory;
    using Builder = std::function<std::unique_ptr<GameObject>(Vec2)>;
    std::unordered_map<std::string, EntityConfig> configs;
    std::unordered_map<std::string, Builder> builders;
public:
    explicit PrefabManager(TextureManager& textures) : factory(textures) {}
    bool Register(std::string name, EntityConfig config);
    bool RegisterFactory(std::string name, Builder builder);
    std::unique_ptr<GameObject> Create(const std::string& name, Vec2 position);
    GameObject* Spawn(Scene& scene, const std::string& name, Vec2 position);
    bool LoadJSON(const std::filesystem::path& path, std::string* error = nullptr);
    // Загружает набор размещений по именам шаблонов, не очищая существующую сцену.
    bool SpawnJSON(Scene& scene,const std::filesystem::path& path,std::string* error=nullptr);
};

