#include "Tilemap.h"
#include "GameObject.h"
#include <algorithm>
#include <iostream>
#include <fstream>
#include <sstream>
#include <cctype>
#include <stdexcept>
#include <utility>
#include <cmath>

// Настраивает размеры тайлов и текстуру атласа.
Tilemap::Tilemap(int worldTileSize, SDL_Texture* tileset, int sourceTileWidth = 64, int sourceTileHeight = 64)
    : worldTileSize(worldTileSize), tileset(tileset), srcTileW(sourceTileWidth), srcTileH(sourceTileHeight) {
    if (tileset && srcTileW > 0) {
        int texW = 0, texH = 0;
        // запршиваем реальное разрешение текстуры
        if (SDL_QueryTexture(tileset, nullptr, nullptr, &texW, &texH) == 0) {
            tilesetColumns = texW / srcTileW;
            if (tilesetColumns <= 0)
                tilesetColumns = 1;
        } else {
            std::cout << "Tilemap Warning: Failed to query texture dimensions: " << SDL_GetError() << "\n";
        }
    }
}

// Заменяет данные карты переданной сеткой тайлов.
void Tilemap::LoadMap(const std::vector<std::vector<int>>& mapData) {
    map = mapData;

    rows = static_cast<int>(map.size());
    cols = rows > 0 ? static_cast<int>(map[0].size()) : 0;

    // Удаляем слои предыдущей карты
    layers.clear();
}

// универсальный метод чтения csv
bool Tilemap::ReadCSV(const std::string& filepath, std::vector<std::vector<int>>& result) {
    std::ifstream file(filepath);

    if (!file.is_open()) {
        std::cerr << "Could not open map: " << filepath << "\n";
        return false;
    }

    std::vector<std::vector<int>> newMap;
    std::string line;

    while (std::getline(file, line)) {
        if (line.empty())
            continue;

        std::vector<int> row;
        std::stringstream ss(line);
        std::string value;

        while (std::getline(ss, value, ',')) {
            value.erase(
                std::remove_if(value.begin(), value.end(), [](unsigned char ch) { return std::isspace(ch); }),
                value.end());

            if (value.empty()) {
                std::cerr << "Empty tile in: " << filepath << "\n";
                return false;
            }

            try {
                std::size_t parsed = 0;
                int tileID = std::stoi(value, &parsed);

                if (parsed != value.size()) {
                    std::cerr << "Invalid tile: " << value << "\n";
                    return false;
                }

                row.push_back(tileID);
            } catch (const std::exception&) {
                std::cerr << "Invalid tile: " << value << "\n";
                return false;
            }
        }

        // Проверяем одинаковую длину строк
        if (!newMap.empty() && row.size() != newMap[0].size()) {
            std::cerr << "Invalid map width: " << filepath << "\n";
            return false;
        }

        if (!row.empty()) {
            newMap.push_back(std::move(row));
        }
    }

    if (newMap.empty()) {
        std::cerr << "Map is empty: " << filepath << "\n";
        return false;
    }

    result = std::move(newMap);

    return true;
}

// Загружает слои карты из файлов CSV.
bool Tilemap::LoadFromFile(const std::string& filepath, const std::vector<TileLayerConfig>& layerConfigs) {
    std::vector<std::vector<int>> newMap;

    // Загружаем основную карту
    if (!ReadCSV(filepath, newMap)) {
        return false;
    }

    std::vector<TileLayer> newLayers;

    // Загружаем дополнительные слои
    for (const auto& config : layerConfigs) {
        TileLayer layer;
        layer.type = config.type;

        if (!ReadCSV(config.mapPath, layer.tiles)) {
            return false;
        }

        // Все слои должны иметь размер основной карты
        if (layer.tiles.size() != newMap.size() || layer.tiles[0].size() != newMap[0].size()) {

            std::cerr << "Layer size mismatch: " << config.mapPath << "\n";

            return false;
        }

        newLayers.push_back(std::move(layer));
    }

    // Применяем карту только после успешной загрузки
    LoadMap(newMap);
    layers = std::move(newLayers);

    return true;
}

// Создаёт коллайдеры для твёрдых тайлов.
void Tilemap::PopulateColliders(Scene& scene, int solidTileID) {
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < cols; ++c) {

            // примим что ID = 1 те [r][c] == 1 то это стена
            if (map[r][c] == solidTileID) {

                float PosX = static_cast<float>(c * worldTileSize);
                float PosY = static_cast<float>(r * worldTileSize);

                auto wall = std::make_unique<GameObject>(PosX, PosY, nullptr);
                wall->width = worldTileSize;
                wall->height = worldTileSize;
                wall->isSolid = true;

                scene.AddObject(std::move(wall));
            }
        }
    }
}

// Устанавливает границы камеры по размеру карты.
void Tilemap::ApplyBoundsToCamera(Camera2D& camera) const {
    float mapPixelWidth = static_cast<float>(cols * worldTileSize);
    float mapPixelHeight = static_cast<float>(rows * worldTileSize);
    camera.SetBounds(0.0f, 0.0f, mapPixelWidth, mapPixelHeight);
}

// Отрисовывает видимую часть сетки тайлов.
void Tilemap::DrawGrid(const std::vector<std::vector<int>>& grid, Renderer* renderer,
                       const Camera2D* camera) {
    if (!renderer || cols == 0 || rows == 0 || worldTileSize <= 0)
        return;

    int startCols = 0;
    int endCols = cols;
    int startRows = 0;
    int endRows = rows;

    if (camera) {
        auto view = camera->ViewBounds();
        startCols = std::max(0, int(std::floor(view.x / worldTileSize)));
        endCols = std::min(cols, int(std::ceil((view.x + view.w) / worldTileSize)));
        startRows = std::max(0, int(std::floor(view.y / worldTileSize)));
        endRows = std::min(rows, int(std::ceil((view.y + view.h) / worldTileSize)));
    }

    if (startCols >= endCols || startRows >= endRows)
        return;

    for (int r = startRows; r < endRows; ++r) {
        for (int c = startCols; c < endCols; ++c) {

            int tileID = grid[r][c];
            if (tileID < 0)
                continue; // -1 прозрачный

            int destX = c * worldTileSize;
            int destY = r * worldTileSize;

            int tileCol = tileID % tilesetColumns;
            int tileRow = tileID / tilesetColumns;

            int srcX = tileCol * srcTileW;
            int srcY = tileRow * srcTileH;

            renderer->DrawTexture(tileset, srcX, srcY, srcTileW, srcTileH, destX, destY, worldTileSize,
                                  worldTileSize, camera);
        }
    }
}

// Отрисовывает слои карты перед игровыми объектами.
void Tilemap::Draw(Renderer* renderer, const Camera2D* camera) {
    // Основная карта
    DrawGrid(map, renderer, camera);

    // Дополнительные нижние слои
    for (const auto& layer : layers) {
        if (layer.type == TileLayerType::Background) {
            DrawGrid(layer.tiles, renderer, camera);
        }
    }
}

// Отрисовывает передние слои поверх объектов.
void Tilemap::DrawForeground(Renderer* renderer, const Camera2D* camera) {
    for (const auto& layer : layers) {
        if (layer.type == TileLayerType::Foreground) {
            DrawGrid(layer.tiles, renderer, camera);
        }
    }
}

// Находит клетку по мировым координатам.
TileCell Tilemap::GetCellAt(float worldX, float worldY) const {
    if (worldX < 0.0f || worldY < 0.0f || worldTileSize <= 0) {
        return {};
    }

    int row = static_cast<int>(worldY) / worldTileSize;
    int col = static_cast<int>(worldX) / worldTileSize;

    if (row >= rows || col >= cols) {
        return {};
    }

    return {row, col, map[row][col]};
}

// Возвращает ID тайла по мировым координатам.
int Tilemap::GetTileAt(float worldX, float worldY) const {
    return GetCellAt(worldX, worldY).id;
}
