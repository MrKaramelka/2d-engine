#include <Camera2D.h>
#include <algorithm>

Camera2D::Camera2D(int screenWidth, int screenHeight) : position(0.0f, 0.0f), viewportWidth(screenWidth), viewportHeight(screenHeight) {}

void Camera2D::SetMode(CameraMode newMode) {
    mode = newMode;
}

void Camera2D::LockAt(const Vec2& point) {
    mode = CameraMode::LockedToPoint;
    lockedPoint = point;
    //центрируем экран
    position.x = lockedPoint.x - (viewportWidth / 2.0f);
    position.y = lockedPoint.y - (viewportHeight / 2.0f);
}

void Camera2D::SetTarget(const Vec2* targetPos, int targetW, int targetH) {
    targetPosition = targetPos;
    targetWidth = targetW;
    targetHeight = targetH;
}

void Camera2D::SetSmooth(float value) {
    smoothness = value;
}

void Camera2D::SetBounds(float minX, float minY, float maxX, float maxY) {
    hasBounds = true;
    boundMinX = minX;
    boundMinY = minY;
    boundMaxX = maxX - viewportWidth;
    boundMaxY = maxY - viewportHeight;

    // если размер карты меньше размера окна фиксируем каиеру на минимуме
    if (boundMaxX < boundMinX) boundMaxX = boundMinX;
    if (boundMaxY < boundMinY) boundMaxY = boundMinY;
}

void Camera2D::DisableBounds() {
    hasBounds = false;
}

void Camera2D::ClampPosition() {
    if (!hasBounds) return;

    position.x = std::clamp(position.x, boundMinX, boundMaxX);
    position.y = std::clamp(position.y, boundMinY, boundMaxY);
}

void Camera2D::Update(float dt) {
    switch (mode) {
        case CameraMode::LockedToPoint: {
            position.x = lockedPoint.x - (viewportWidth / 2.0f);
            position.y = lockedPoint.y - (viewportHeight / 2.0f);
            break;
        }
        case CameraMode::DirectFollow: {
            position.x = targetPosition->x - (viewportWidth / 2.0f) + (targetWidth / 2.0f);
            position.y = targetPosition->y - (viewportHeight / 2.0f) + (targetHeight / 2.0f);
            break;
        }
        case CameraMode::SmothFollow: {
            if (targetPosition) {
                float targetX = targetPosition->x - (viewportWidth / 2.0f) + (targetWidth / 2.0f);
                float targetY = targetPosition->y - (viewportHeight / 2.0f) + (targetHeight / 2.0f);

                // Плавное приближение камеры к игроку через Lerp
                position.x += (targetX - position.x) * smoothness * dt;
                position.y += (targetY - position.y) * smoothness * dt;
            }
            break;
        }
    }

    // после вычисления новой позиции
    ClampPosition();
}