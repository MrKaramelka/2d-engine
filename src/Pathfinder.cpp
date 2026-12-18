#include "Pathfinder.h"
#include "Scene.h"

#include <algorithm>
#include <cmath>
#include <limits>
#include <queue>

namespace {
    constexpr int gridStep = 16;

    struct OpenNode {
        int index;
        float cost;
        float estimatedTotal;

        bool operator<(const OpenNode& other) const {
            return estimatedTotal > other.estimatedTotal;
        }
    };
}

std::vector<Vec2> Pathfinder::FindPath(
    const Scene& scene,
    const GameObject& mover,
    const GameObject& target,
    int worldWidth,
    int worldHeight,
    float stopDistance
) {
    if (mover.width <= 0 || mover.height <= 0 ||
        mover.position.x < 0.0f || mover.position.y < 0.0f ||
        mover.position.x + mover.width > worldWidth ||
        mover.position.y + mover.height > worldHeight) {
        return {};
    }

    // Сдвигаем сетку так, чтобы стартовый узел совпал с позицией врага.
    const int startCol = static_cast<int>(mover.position.x / gridStep);
    const int startRow = static_cast<int>(mover.position.y / gridStep);
    const float originX = mover.position.x - startCol * gridStep;
    const float originY = mover.position.y - startRow * gridStep;

    const int cols = static_cast<int>((worldWidth - mover.width - originX) / gridStep) + 1;
    const int rows = static_cast<int>((worldHeight - mover.height - originY) / gridStep) + 1;
    const int start = startRow * cols + startCol;

    const Vec2 targetCenter{
        target.position.x + target.width / 2.0f,
        target.position.y + target.height / 2.0f
    };

    auto positionAt = [&](int index) -> Vec2 {
        return {
            originX + (index % cols) * gridStep,
            originY + (index / cols) * gridStep
        };
    };

    auto centerAt = [&](int index) -> Vec2 {
        const Vec2 position = positionAt(index);
        return {
            position.x + mover.width / 2.0f,
            position.y + mover.height / 2.0f
        };
    };

    auto distanceToTarget = [&](const Vec2& center) {
        return std::hypot(targetCenter.x - center.x, targetCenter.y - center.y);
    };

    stopDistance = std::max(0.0f, stopDistance);

    std::vector<float> costs(cols * rows, std::numeric_limits<float>::infinity());
    std::vector<int> parents(cols * rows, -1);
    std::priority_queue<OpenNode> open;

    costs[start] = 0.0f;
    open.push({start, 0.0f, std::max(0.0f, distanceToTarget(centerAt(start)) - stopDistance)});

    constexpr int directions[][2] = {
        {1, 0}, {-1, 0}, {0, 1}, {0, -1},
        {1, 1}, {-1, 1}, {1, -1}, {-1, -1}
    };

    while (!open.empty()) {
        const OpenNode current = open.top();
        open.pop();

        if (current.cost > costs[current.index]) {
            continue;
        }

        const Vec2 center = centerAt(current.index);

        if (distanceToTarget(center) <= stopDistance &&
            scene.HasClearLine(center, targetCenter, &mover, &target)) {
            std::vector<Vec2> path;

            for (int index = current.index; index != start; index = parents[index]) {
                path.push_back(centerAt(index));
            }

            std::reverse(path.begin(), path.end());
            return path;
        }

        const Vec2 from = positionAt(current.index);

        for (const auto& direction : directions) {
            const int col = current.index % cols + direction[0];
            const int row = current.index / cols + direction[1];

            if (col < 0 || col >= cols || row < 0 || row >= rows) {
                continue;
            }

            const int next = row * cols + col;
            const Vec2 to = positionAt(next);
            const float cost = current.cost + std::hypot(to.x - from.x, to.y - from.y);

            if (cost >= costs[next]) {
                continue;
            }

            const int fromX = static_cast<int>(from.x);
            const int fromY = static_cast<int>(from.y);
            const int toX = static_cast<int>(to.x);
            const int toY = static_cast<int>(to.y);

            // Проверяем всю область, которую займёт враг при этом шаге.
            const SDL_Rect sweptArea{
                std::min(fromX, toX),
                std::min(fromY, toY),
                mover.width + std::abs(toX - fromX),
                mover.height + std::abs(toY - fromY)
            };

            if (scene.CheckCollision(sweptArea, &mover)) {
                continue;
            }

            costs[next] = cost;
            parents[next] = current.index;

            const float remaining = std::max(
                0.0f, distanceToTarget(centerAt(next)) - stopDistance
            );

            open.push({next, cost, cost + remaining});
        }
    }

    return {};
}