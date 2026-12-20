#pragma once
#include <SDL.h>
#include <cstdint>
#include <map>
#include <vector>

class Scene;
// Пространственный индекс снимка сцены. Перестраивать после изменения позиций.
class SpatialGrid {
    int cellSize;
    using Cell=std::pair<int,int>;
    std::map<Cell,std::vector<std::uint64_t>> cells;
    std::vector<std::uint64_t> large;
public:
    explicit SpatialGrid(int cellSize = 128);
    void Rebuild(Scene& scene);
    std::vector<std::uint64_t> Query(SDL_Rect area) const;
};

