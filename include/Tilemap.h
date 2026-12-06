#pragma once
#include <vector>
#include <SDL.h>
#include "Renderer.h"
#include "Camera2D.h"
#include "Scene.h"

struct TileCell {
    int row = -1;
    int col = -1;
    int id = -1;
};

class Tilemap {
private:
    int worldTileSize; // размер тайла в мире
    SDL_Texture* tileset = nullptr; // текстура

    int srcTileW; // ширина одного тайла
    int srcTileH; // высота одного тайла
    int tilesetColumns = 1; //сколько тайлов в одном ряду

    int cols = 0;
    int rows = 0;
    std::vector<std::vector<int>> map;

public:
    Tilemap(int worldTileSize, SDL_Texture* tileset, int sourceTileWidth, int sourceTileHeight);

    //загрузка уровня из числовых сеток (в памяти)
    void LoadMap(const std::vector<std::vector<int>>& mapData);

    //загрузка уровня из числовых сеток (CSV)
    bool LoadFromFile(const std::string& filepath);

    // генерирует твердые колайдеры для стн и кладет их в сцену
    void PopulateColliders(Scene& scene, int solidTileID = 1);

    //автоматически ограничевает камеру границами текущей тайловой карты
    void ApplyBoundsToCamera(Camera2D& camera) const;

    // отрисовка видимых тайлов с отсечением за пределами камеры
    void Draw(Renderer* renderer, const Camera2D* camera);

    // Возвращает ID тайла по мировым координатам (или -1, если за пределами карты)
    int GetTileAt(float worldX, float worldY) const;

    //возращает row, col, id  тайла
    TileCell GetCellAt(float worldX, float worldY) const;
};