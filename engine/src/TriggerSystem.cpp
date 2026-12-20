#include "TriggerSystem.h"
#include "GameObject.h"
#include "Tilemap.h"
#include "TriggerZone.h"
#include <utility>

// Добавляет правило срабатывания интерактивного тайла
void TriggerSystem::RegisterTileRule(TilePredicate predicate,TileHandler handler) {

    tileRules.push_back({
        std::move(predicate),
        std::move(handler)
    });
}

// Назначает действие тайлу с указанным идентификатором
void TriggerSystem::RegisterTileHandler(int tileID,TileHandler handler) {

    RegisterTileRule(

        [tileID](const TileCell& cell) {

            return cell.id == tileID;
        },

        std::move(handler)
    );
}

// Регистрирует зону и действие при входе в неё
void TriggerSystem::RegisterZone(TriggerZone& zone,int levelIndex,ZoneHandler handler) {

    zones.push_back({
        &zone,
        levelIndex,
        std::move(handler)
    });
}

// Определяет текущий тайл по центру коллайдера сущности
TileCell TriggerSystem::GetCell(const Tilemap& tilemap,const GameObject& actor) const {

    // Получаем реальные границы коллайдера
    SDL_Rect collider = actor.GetCollider();

    // Вычисляем координаты центра коллайдера
    float centerX =
        collider.x + collider.w / 2.0f;

    float centerY =
        collider.y + collider.h / 2.0f;

    return tilemap.GetCellAt(
        centerX,
        centerY
    );
}

// Проверяет вход сущности на новый интерактивный тайл
bool TriggerSystem::UpdateTile(GameObject& actor,const Tilemap& tilemap,const TileCell& previousCell) const {

    // Определяем текущий тайл сущности
    TileCell currentCell = GetCell(
        tilemap,
        actor
    );

    // Проверяем выход за границы карты
    if (currentCell.id < 0) {
        return false;
    }

    // Если сущность осталась на прежнем тайле
    if (previousCell.row == currentCell.row &&
        previousCell.col == currentCell.col) {

        return false;
    }

    // Перебираем зарегистрированные правила
    for (const auto& rule : tileRules) {

        if (!rule.predicate || !rule.handler) {
            continue;
        }

        // Проверяем соответствие текущего тайла правилу
        if (rule.predicate(currentCell)) {

            // Выполняем зарегистрированное действие
            rule.handler(actor, currentCell);

            return true;
        }
    }

    return false;
}

// Проверяет вход сущности в зарегистрированные зоны
void TriggerSystem::UpdateZones(GameObject& actor,int currentLevelIndex) const {

    for (const auto& binding : zones) {

        if (!binding.zone || !binding.handler) {
            continue;
        }

        // Пропускаем зоны других уровней
        if (binding.levelIndex != -1 &&
            binding.levelIndex != currentLevelIndex) {

            continue;
        }

        // Проверяем вход сущности в зону
        if (binding.zone->CheckEnter(
            actor.GetCollider()
        )) {

            binding.handler(actor);
        }
    }
}

// Сбрасывает состояние контакта при загрузке уровня
void TriggerSystem::ResetContacts() {

    for (const auto& binding : zones) {

        if (binding.zone) {

            binding.zone->ResetContact();
        }
    }
}