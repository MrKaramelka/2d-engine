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

//где отрисовываеться слой
enum class TileLayerType {
    Background,
    Foreground
};

// Хранит путь к csv файлу и тип слоя
struct TileLayerConfig {
    std::string mapPath;
    TileLayerType type = TileLayerType::Background;
};

// хранит уже загруженные тайлы слоя
struct TileLayer {
    std::vector<std::vector<int>> tiles;
    TileLayerType type = TileLayerType::Background;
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

    std::vector<TileLayer> layers;

    // Чтение сетки тайлов из CSV
    static bool ReadCSV(const std::string& filepath, std::vector<std::vector<int>>& result);

    // Отрисовка отдельной сетки тайлов
    void DrawGrid(const std::vector<std::vector<int>>& grid, Renderer* renderer, const Camera2D* camera);

public:
    Tilemap(int worldTileSize, SDL_Texture* tileset, int sourceTileWidth, int sourceTileHeight);

    //загрузка уровня из числовых сеток (в памяти)
    void LoadMap(const std::vector<std::vector<int>>& mapData);

    //загрузка уровня из числовых сеток (CSV)
    bool LoadFromFile(const std::string& filepath, const std::vector<TileLayerConfig>& layerConfigs = {});

    // генерирует твердые колайдеры для стн и кладет их в сцену
    void PopulateColliders(Scene& scene, int solidTileID = 1);

    //автоматически ограничевает камеру границами текущей тайловой карты
    void ApplyBoundsToCamera(Camera2D& camera) const;

    // отрисовка видимых тайлов с отсечением за пределами камеры
    void Draw(Renderer* renderer, const Camera2D* camera);

    // Отрисовка слоев поверх игровых объектов
    void DrawForeground(Renderer* renderer, const Camera2D* camera);

    // Возвращает ID тайла по мировым координатам (или -1, если за пределами карты)
    int GetTileAt(float worldX, float worldY) const;

    //возращает row, col, id  тайла
    TileCell GetCellAt(float worldX, float worldY) const;

    int GetWorldWidth() const { return cols * worldTileSize; }
    int GetWorldHeight() const { return rows * worldTileSize; }
};