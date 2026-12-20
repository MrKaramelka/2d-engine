#pragma once
#include "Renderer.h"

// Горизонтально повторяемый дальний фон. factor=0 статичен, factor=1 движется с камерой.
struct ParallaxLayer {
    SDL_Texture* texture=nullptr;
    int tileWidth=0,height=0,y=0;
    float factor=0.5f;
    void Draw(Renderer& renderer,const Camera2D& camera) const;
};

