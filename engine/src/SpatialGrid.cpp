#include "SpatialGrid.h"
#include "Scene.h"
#include <algorithm>
#include <cmath>
#include <set>
namespace {
// Вычисляет индекс пространственной клетки, включая отрицательные координаты.
int CellIndex(int n, int size) {
    return static_cast<int>(std::floor(double(n) / size));
}
}

// Устанавливает размер клетки пространственной сетки.
SpatialGrid::SpatialGrid(int size) : cellSize(std::max(1, size)) {
}

// Заново распределяет коллайдеры объектов по клеткам. пространственная сетка
void SpatialGrid::Rebuild(Scene& scene) {
    cells.clear();
    large.clear();
    for (auto* obj : scene.GetObjects()) {
        auto r = obj->GetCollider();
        if (r.w <= 0 || r.h <= 0)
            continue;
        int x0 = CellIndex(r.x, cellSize), x1 = CellIndex(r.x + r.w - 1, cellSize);
        int y0 = CellIndex(r.y, cellSize), y1 = CellIndex(r.y + r.h - 1, cellSize);
        if (double(x1 - x0 + 1) * (y1 - y0 + 1) > 4096) {
            large.push_back(obj->GetID());
            continue;
        }

        for (int x = x0; x <= x1; ++x)
            for (int y = y0; y <= y1; ++y)
                cells[{x, y}].push_back(obj->GetID());
    }
}

// Возвращает идентификаторы объектов в клетках заданной области.
std::vector<std::uint64_t> SpatialGrid::Query(SDL_Rect r) const {
    if (r.w <= 0 || r.h <= 0)
        return {};
    int x0 = CellIndex(r.x, cellSize), x1 = CellIndex(r.x + r.w - 1, cellSize);
    int y0 = CellIndex(r.y, cellSize), y1 = CellIndex(r.y + r.h - 1, cellSize);
    std::set<std::uint64_t> ids(large.begin(), large.end());
    if (double(x1 - x0 + 1) * (y1 - y0 + 1) > 4096) {
        for (auto& [cell, items] : cells)
            if (cell.first >= x0 && cell.first <= x1 && cell.second >= y0 && cell.second <= y1)
                ids.insert(items.begin(), items.end());
    } else
        for (int x = x0; x <= x1; ++x)
            for (int y = y0; y <= y1; ++y) {
                auto it = cells.find({x, y});
                if (it != cells.end())
                    ids.insert(it->second.begin(), it->second.end());
            }
    return {ids.begin(), ids.end()};
}
