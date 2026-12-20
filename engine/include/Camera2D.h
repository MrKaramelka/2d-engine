#pragma once
#include "Vec2.h"
#include <SDL.h>

enum class CameraMode {
    LockedToPoint,
    DirectFollow,
    SmothFollow
};

class Camera2D {
private:
    CameraMode mode = CameraMode::DirectFollow;

    // цель для слежения
    const Vec2* targetPosition = nullptr;
    int targetWidth = 0;
    int targetHeight = 0;

    Vec2 lockedPoint{0.0f, 0.0f};

    float smoothness = 5.0f;

    //границы карты
    bool hasBounds = false;
    float boundMinX = 0.0f;
    float boundMinY = 0.0f;
    float boundMaxX = 0.0f;
    float boundMaxY = 0.0f;

    float zoom = 1.0f;
    float shakeRemaining = 0, shakeDuration = 0, shakeStrength = 0;
    Vec2 shakeOffset;
    void ClampPosition(); // перемещение камеры относитьло игрового поля

public:
    Camera2D(int screenWidth, int screenHeight);

    // режим
    void SetMode(CameraMode newMode);

    // приязка к карте
    void LockAt(const Vec2& point);

    //привязка к объекту
    void SetTarget(const Vec2* targetPos, int targetW, int targetH);

    // настройка плавности 
    void SetSmooth(float value);
    // установление границ карты
    void SetBounds(float minX, float minY, float maxX, float maxY);
    void DisableBounds(); // включает и отключает свободное перемещение камеры

    void Update(float dt);
    void SetZoom(float value);
    float GetZoom() const { return zoom; }
    void Shake(float strength, float seconds);
    Vec2 WorldToScreen(Vec2 world) const;
    Vec2 ScreenToWorld(Vec2 screen) const;
    SDL_Rect WorldToScreen(SDL_Rect rect) const;
    SDL_FRect ViewBounds() const;

    Vec2 position; // левый верхний угол камеры
    int viewportWidth;
    int viewportHeight;
};