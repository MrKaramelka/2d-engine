#pragma once

#include <memory>
#include "EntityConfig.h"
#include "TextureManager.h"
#include "GameObject.h"

class EntityFactory {
private:
    TextureManager& textureManager;

public:
    explicit EntityFactory(TextureManager& textureManager);

    std::unique_ptr<GameObject> Create(
        const EntityConfig& config
    );
};