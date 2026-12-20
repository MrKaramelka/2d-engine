#pragma once

#include <cstdint>
#include "Component.h"

// Стандартные настройки слоёв коллизий
namespace CollisionLayer {
    constexpr std::uint32_t Default = 1u;

    constexpr std::uint32_t All = ~std::uint32_t{0};
}

// Настройки коллайдера
enum class ColliderShape { Box, Circle };

struct ColliderConfig {

    // Смещение относительно позиции объекта
    int offsetX = 0;
    int offsetY = 0;

    // Размеры коллайдера
    int width = 0;
    int height = 0;

    // Слой коллизий
    std::uint32_t layer = CollisionLayer::Default;

    // Слои, с которыми разрешено столкновение
    std::uint32_t mask = CollisionLayer::All;
    bool isTrigger = false;
    ColliderShape shape = ColliderShape::Box;
};

class Collider : public Component {
private:
    ColliderConfig config;

public:
    explicit Collider(const ColliderConfig& config)
        : config(config) {}

    const ColliderConfig& GetConfig() const {
        return config;
    }

    void SetConfig(const ColliderConfig& newConfig) {
        config = newConfig;
    }
};