#pragma once
#include "Tilemap.h"

enum class TileAction {
    None,
    NextLevel,
    Spikes
};

inline constexpr int SPIKE_TILE_ID = 6;

inline TileAction GetTileEnterAction(const TileCell& previousCell, const TileCell& currentCell, int exitTileID) {
    if (currentCell.id < 0) {
        return TileAction::None;
    }

    if (previousCell.row == currentCell.row && previousCell.col == currentCell.col) {
        return TileAction::None;
    }

    if (currentCell.id == exitTileID) {
        return TileAction::NextLevel;
    }

    if (currentCell.id == SPIKE_TILE_ID) {
        return TileAction::Spikes;
    }

    return TileAction::None;
}