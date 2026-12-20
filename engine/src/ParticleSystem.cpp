#include "ParticleSystem.h"

#include <algorithm>
#include <cmath>

ParticleSystem::ParticleSystem(std::size_t maxParticles)
    : maxParticles(maxParticles) {

    particles.reserve(maxParticles);
}

void ParticleSystem::AddParticle(const Particle& particle) {
    // Ограничиваем максимальное количество частиц
    if (particles.size() >= maxParticles) {
        return;
    }

    if (particle.lifetime <= 0.0f ||
        particle.remainingLife <= 0.0f ||
        particle.size <= 0.0f) {
        return;
    }

    particles.push_back(particle);
}

void ParticleSystem::Update(float dt) {
    if (dt <= 0.0f) return;

    for (auto& particle : particles) {
        float step = std::min(dt, particle.remainingLife);

        // Изменяем скорость частицы
        particle.velocity += particle.acceleration * step;

        // Перемещаем частицу
        particle.position += particle.velocity * step;

        // Уменьшаем оставшееся время жизни
        particle.remainingLife -= step;
    }

    // Удаляем частицы, время жизни которых закончилось
    particles.erase(
        std::remove_if(
            particles.begin(),
            particles.end(),
            [](const Particle& particle) {
                return particle.remainingLife <= 0.0f;
            }
        ),
        particles.end()
    );
}

void ParticleSystem::Draw(
    Renderer* renderer,
    const Camera2D* camera
) const {
    if (!renderer) return;

    for (const auto& particle : particles) {

        float lifeRatio = std::clamp(
            particle.remainingLife / particle.lifetime,
            0.0f,
            1.0f
        );

        // Постепенно уменьшаем непрозрачность
        Uint8 alpha = static_cast<Uint8>(
            particle.color.a * lifeRatio
        );

        int size = std::max(
            1,
            static_cast<int>(particle.size)
        );

        int x = static_cast<int>(
            particle.position.x - size / 2.0f
        );

        int y = static_cast<int>(
            particle.position.y - size / 2.0f
        );

        // Переводим мировые координаты в экранные
        if (camera) {
            auto r=camera->WorldToScreen(SDL_Rect{x,y,size,size});
            x=r.x; y=r.y; size=std::max(1,r.w);
        }

        renderer->DrawRect(
            x,
            y,
            size,
            size,
            particle.color.r,
            particle.color.g,
            particle.color.b,
            alpha
        );
    }
}

void ParticleSystem::Clear() {
    particles.clear();
}

std::size_t ParticleSystem::GetCount() const {
    return particles.size();
}

ParticleEmitter::ParticleEmitter(
    const ParticleEmitterConfig& config
) : config(config) {}

float ParticleEmitter::RandomRange(float min, float max) {
    std::uniform_real_distribution<float> distribution(
        std::min(min, max),
        std::max(min, max)
    );

    return distribution(randomEngine);
}

void ParticleEmitter::Emit(
    ParticleSystem& system,
    const Vec2& position,
    int count
) {
    constexpr float PI = 3.14159265f;

    for (int i = 0; i < count; ++i) {
        Particle particle;

        // Случайное направление
        float angle = RandomRange(0.0f, 2.0f * PI);

        // Случайная скорость
        float speed = RandomRange(
            config.minSpeed,
            config.maxSpeed
        );

        particle.position = position;

        particle.velocity = {
            std::cos(angle) * speed,
            std::sin(angle) * speed
        };

        particle.acceleration = config.acceleration;
        particle.color = config.color;

        particle.size = RandomRange(
            config.minSize,
            config.maxSize
        );

        particle.lifetime = RandomRange(
            config.minLifetime,
            config.maxLifetime
        );

        particle.remainingLife = particle.lifetime;

        system.AddParticle(particle);
    }
}