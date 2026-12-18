#pragma once

#include "Vec2.h"
#include "Renderer.h"
#include <vector>
#include <cstddef>
#include <random>

// Отдельная частица
struct Particle {
    Vec2 position;
    Vec2 velocity;
    Vec2 acceleration;

    SDL_Color color{255, 255, 255, 255};

    float size = 5.0f;

    float lifetime = 1.0f;
    float remainingLife = 1.0f;
};

// Настройки генерации частиц
struct ParticleEmitterConfig {
    SDL_Color color{255, 255, 255, 255};

    float minSpeed = 30.0f;
    float maxSpeed = 100.0f;

    float minLifetime = 0.3f;
    float maxLifetime = 0.8f;

    float minSize = 3.0f;
    float maxSize = 8.0f;

    Vec2 acceleration{};
};

//хранение, обовление, отрисовка и удаление частиц
class ParticleSystem {
private:
    std::vector<Particle> particles;

    std::size_t maxParticles;

public:
    explicit ParticleSystem(std::size_t maxParticles = 1000);

    void AddParticle(const Particle& particle);

    void Update(float dt);

    void Draw(
        Renderer* renderer,
        const Camera2D* camera = nullptr
    ) const;

    void Clear();

    std::size_t GetCount() const;
};

// создание частиц со случайным параметром
class ParticleEmitter {
private:
    ParticleEmitterConfig config;

    std::mt19937 randomEngine{std::random_device{}()};

    float RandomRange(float min, float max);

public:
    explicit ParticleEmitter(
        const ParticleEmitterConfig& config
    );

    void Emit(
        ParticleSystem& system,
        const Vec2& position,
        int count
    );
};