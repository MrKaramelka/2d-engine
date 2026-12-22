#include "Parallax.h"
#include <cmath>

// Рисует повторяющийся фон со смещением относительно камеры.
void ParallaxLayer::Draw(Renderer& renderer, const Camera2D& camera) const {
    if (!texture || tileWidth <= 0 || height <= 0 || !std::isfinite(factor))
        return;
    int offset = int(std::fmod(camera.position.x * factor, float(tileWidth)));
    if (offset < 0)
        offset += tileWidth;
    for (int x = -offset; x < camera.viewportWidth; x += tileWidth)
        renderer.DrawTexture(texture, x, y, tileWidth, height);
}
