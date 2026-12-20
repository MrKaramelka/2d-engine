#include "EntityFactory.h"
#include "AnimatedGameObject.h"
#include "Interactable.h"
#include "Pickup.h"

EntityFactory::EntityFactory(TextureManager& textureManager) : textureManager(textureManager) {}

std::unique_ptr<GameObject> EntityFactory::Create(const EntityConfig& config) {

    SDL_Texture* texture =
        textureManager.Get(config.textureKey);

    std::unique_ptr<GameObject> object;

    switch (config.type) {

        case ObjectSpawnType::Static:

            object = std::make_unique<GameObject>(
                config.position.x,
                config.position.y,
                texture
            );

            break;

        case ObjectSpawnType::Interactable:

            object = std::make_unique<Interactable>(
                config.position.x,
                config.position.y,
                texture,
                config.interaction
            );

            break;

        case ObjectSpawnType::Pickup:

            object = std::make_unique<Pickup>(
                config.position.x,
                config.position.y,
                config.pickupId,
                texture
            );

            break;

        case ObjectSpawnType::Animated: {

            int frameWidth = config.animation.frameWidth;
            int frameHeight = config.animation.frameHeight;

            int frameCount = config.animation.frameCount;

            // Автоматическое определение размеров кадров
            if (frameWidth == 0 &&
                frameHeight == 0 &&
                texture &&
                frameCount > 0) {

                int sheetWidth = 0;
                int sheetHeight = 0;

                if (SDL_QueryTexture(texture,nullptr,nullptr,&sheetWidth,&sheetHeight) == 0 &&
                    sheetWidth > 0 &&
                    sheetHeight > 0 &&
                    sheetWidth % frameCount == 0 &&
                    sheetHeight % 4 == 0) {

                    frameWidth = sheetWidth / frameCount;
                    frameHeight = sheetHeight / 4;
                }
            }

            // Создание анимированного объекта
            if (frameWidth > 0 &&
                frameHeight > 0 &&
                frameCount > 0 &&
                config.animation.frameDuration > 0.0f) {

                object = std::make_unique<AnimatedGameObject>(
                    config.position.x,
                    config.position.y,
                    texture,
                    frameWidth,
                    frameHeight,
                    frameCount,
                    config.animation.frameDuration
                );
            }
            else {

                // Используем запасную текстуру
                if (!config.fallbackTextureKey.empty()) {

                    texture = textureManager.Get(
                        config.fallbackTextureKey
                    );
                }

                object = std::make_unique<GameObject>(
                    config.position.x,
                    config.position.y,
                    texture
                );
            }

            break;
        }
    }

    // Устанавливаем общие свойства объекта
    object->isSolid =
        config.type != ObjectSpawnType::Pickup &&
        config.isSolid;

    object->collisionGroup = config.collisionGroup;

    if (config.width > 0) {
        object->width = config.width;
    }

    if (config.height > 0) {
        object->height = config.height;
    }

    // Устанавливаем пользовательский коллайдер
    if (config.collider.has_value()) {

        object->AddComponent<Collider>(
            config.collider.value()
        );
    }

    // Дополнительная настройка объекта
    if (config.configure) {
        config.configure(*object);
    }

    return object;
}