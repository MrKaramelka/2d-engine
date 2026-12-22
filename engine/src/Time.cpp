#include "EngineTime.h"
#include <algorithm>
#include <cmath>

// Обновляет время кадра и накопитель фиксированных шагов.
void Time::Advance(float seconds) {
    realDelta = std::isfinite(seconds) ? std::max(0.0f, seconds) : 0.0f;
    realElapsed += realDelta;
    delta = std::min(realDelta, 0.25f) * scale;
    elapsed += delta;
    // Ограничиваем число догоняющих шагов после задержки кадра.
    accumulator = std::min(accumulator + delta, fixedStep * 8);
    fpsElapsed += realDelta;
    ++frames;
    if (fpsElapsed >= 0.5f) {
        fps = frames / fpsElapsed;
        fpsElapsed = 0;
        frames = 0;
    }
}

// Проверяет наличие и расходует один фиксированный шаг.
bool Time::ConsumeFixedStep() {
    if (accumulator < fixedStep)
        return false;
    accumulator -= fixedStep;
    return true;
}

// Задаёт масштаб игрового времени.
void Time::SetScale(float value) {
    if (std::isfinite(value))
        scale = std::clamp(value, 0.0f, 4.0f);
    if (scale == 0)
        accumulator = 0;
}

// Настраивает длительность фиксированного шага.
void Time::SetFixedStep(float seconds) {
    if (std::isfinite(seconds) && seconds >= 0.0001f) {
        fixedStep = seconds;
        accumulator = 0;
    }
}
