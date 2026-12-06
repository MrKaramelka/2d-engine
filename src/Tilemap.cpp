#include "Tilemap.h"
#include "GameObject.h"
#include <algorithm>
#include <iostream>
#include <fstream>
#include <sstream>

Tilemap::Tilemap(int worldTileSize, SDL_Texture* tileset, int sourceTileWidth = 64, int sourceTileHeight = 64) : worldTileSize(worldTileSize), tileset(tileset), srcTileW(sourceTileWidth), srcTileH(sourceTileHeight) {
    if (tileset && srcTileW > 0) {
        int texW = 0, texH = 0;
        // запршиваем реальное разрешение текстуры
        if (SDL_QueryTexture(tileset, nullptr, nullptr, &texW, &texH) == 0) {
            tilesetColumns = texW / srcTileW;
            if (tilesetColumns <= 0) tilesetColumns = 1;
        }
        else {
            std::cout << "Tilemap Warning: Failed to query texture dimensions: " << SDL_GetError() << "\n";
        }
    }
}

void Tilemap::LoadMap(const std::vector<std::vector<int>>& mapData) {
    map = mapData;
    rows = static_cast<int>(map.size());
    cols = rows > 0 ? static_cast<int>(map[0].size()) : 0;
}

bool Tilemap::LoadFromFile(const std::string& filepath) {
    std::fstream file(filepath);
    if (!file.is_open()) {
        std::cerr << "Tile Error: Could bot open file: " << filepath << "\n";
        return false;
    }

    std::vector<std::vector<int>> newMap;
    std::string line;

    while(getline(file, line)) {
        if (line.empty()) continue;

        std::vector<int> row;
        std::stringstream ss(line);
        std::string value;

        while(getline(ss, value, ',')) {
            
            value.erase(std::remove_if(value.begin(), value.end(), ::isspace), value.end());
            if (!value.empty()) {
                row.push_back(std::stoi(value));
            }
        }

        if (!row.empty()) {
            newMap.push_back(row);
        }
    }

    if(newMap.empty()) {
        std::cerr << "Tile Error: File was empty or corrupt: " << filepath << "\n";
        return false;
    }

    LoadMap(newMap);
    return true;
}

void Tilemap::PopulateColliders(Scene& scene, int solidTileID) {
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < cols; ++c) {

            // примим что ID = 1 те [r][c] == 1 то это стена
            if (map[r][c] == 1) {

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

void Tilemap::ApplyBoundsToCamera(Camera2D& camera) const {
    float mapPixelWidth = static_cast<float>(cols * worldTileSize);
    float mapPixelHeight = static_cast<float>(rows * worldTileSize);
    camera.SetBounds(0.0f, 0.0f, mapPixelWidth, mapPixelHeight);
}

void Tilemap::Draw(Renderer* renderer, const Camera2D* camera) {
    if (!renderer || cols == 0 || rows == 0) return;

    int startCols = 0;
    int endCols = cols;
    int startRows = 0;
    int endRows = rows;

    if (camera) {
        startCols = std::max(0, static_cast<int>(camera->position.x) / worldTileSize);
        endCols = std::min(cols, static_cast<int>((camera->position.x + camera->viewportWidth) / worldTileSize) + 1);

        startRows = std::max(0, static_cast<int>(camera->position.y) / worldTileSize);
        endRows = std::min(rows, static_cast<int>((camera->position.y + camera->viewportHeight) / worldTileSize) + 1);
    }

    if (startCols >= endCols || startRows >= endRows) {
        startCols = 0;
        endCols = cols;
        startRows = 0;
        endRows = rows;
    }

    for (int r = startRows; r < endRows; ++r) {
        for (int c = startCols; c < endCols; ++c) {

            int tileID = map[r][c];
            if (tileID < 0) continue; // -1 прозрачный

            int destX = c * worldTileSize;
            int destY = r * worldTileSize;

            int tileCol = tileID % tilesetColumns;
            int tileRow = tileID / tilesetColumns;

            int srcX = tileCol * srcTileW;
            int srcY = tileRow * srcTileH;

            renderer->DrawTexture(tileset, srcX, srcY, srcTileW, srcTileH, destX, destY, worldTileSize, worldTileSize, camera);
        }
    }
}

TileCell Tilemap::GetCellAt(float worldX, float worldY) const {
    if (worldX < 0.0f || worldY < 0.0f || worldTileSize <= 0) {
        return {};
    }

    int row = static_cast<int>(worldY) / worldTileSize;
    int col = static_cast<int>(worldX) / worldTileSize;

    if (row >= rows  || col >= cols) {
        return {};
    }

    return {row, col, map[row][col]};
}

int Tilemap::GetTileAt(float worldX, float worldY) const {
    return GetCellAt(worldX, worldY).id;
}