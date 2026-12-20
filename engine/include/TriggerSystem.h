#pragma once

#include <vector>
#include <functional>

class GameObject;
class Tilemap;
class TriggerZone;

struct TileCell;

// Универсальная система обработки игровых триггеров
class TriggerSystem {
public:

    // Функция проверки соответствия тайла условию
    using TilePredicate =
        std::function<bool(const TileCell&)>;

    // Функция, вызываемая при входе на тайл
    using TileHandler =
        std::function<void(GameObject&, const TileCell&)>;

    // Функция, вызываемая при входе в триггерную зону
    using ZoneHandler =
        std::function<void(GameObject&)>;

private:

    // Правило срабатывания интерактивного тайла
    struct TileRule {
        TilePredicate predicate;
        TileHandler handler;
    };

    // Настройки зарегистрированной триггерной зоны
    struct ZoneBinding {
        TriggerZone* zone;

        int levelIndex;

        ZoneHandler handler;
    };

    // Зарегистрированные правила интерактивных тайлов
    std::vector<TileRule> tileRules;

    // Зарегистрированные триггерные зоны
    std::vector<ZoneBinding> zones;

public:

    // Регистрирует пользовательское правило срабатывания тайла
    void RegisterTileRule(
        TilePredicate predicate,
        TileHandler handler
    );

    // Регистрирует действие для конкретного ID тайла
    void RegisterTileHandler(
        int tileID,
        TileHandler handler
    );

    // Регистрирует триггерную зону на указанном уровне
    void RegisterZone(
        TriggerZone& zone,
        int levelIndex,
        ZoneHandler handler
    );

    // Определяет тайл, на котором находится сущность
    TileCell GetCell(
        const Tilemap& tilemap,
        const GameObject& actor
    ) const;

    // Проверяет вход сущности на новый тайл
    bool UpdateTile(
        GameObject& actor,
        const Tilemap& tilemap,
        const TileCell& previousCell
    ) const;

    // Проверяет вход сущности в зарегистрированные зоны
    void UpdateZones(
        GameObject& actor,
        int currentLevelIndex
    ) const;

    // Сбрасывает состояние контакта со всеми зонами
    void ResetContacts();
};