#pragma once
#include <cstddef>

// Время кадра и накопитель фиксированных шагов симуляции.
class Time {
    float realDelta = 0, delta = 0, scale = 1, fixedStep = 1.0f / 60.0f;
    float accumulator = 0, fps = 0, fpsElapsed = 0;
    double elapsed = 0, realElapsed = 0;
    std::size_t frames = 0;
public:
    void Advance(float seconds);
    bool ConsumeFixedStep();
    void SetScale(float value);
    void SetFixedStep(float seconds);
    float Delta() const { return delta; }
    float UnscaledDelta() const { return realDelta; }
    float FixedDelta() const { return fixedStep; }
    float FPS() const { return fps; }
    double Elapsed() const { return elapsed; }
    double RealElapsed() const { return realElapsed; }
    float Scale() const { return scale; }
};

