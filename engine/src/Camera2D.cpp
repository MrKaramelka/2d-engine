#include <Camera2D.h>
#include <algorithm>
#include <cmath>

// Создаёт камеру с заданным размером области просмотра.
Camera2D::Camera2D(int screenWidth, int screenHeight)
    : position(0.0f, 0.0f), viewportWidth(screenWidth), viewportHeight(screenHeight) {
}

// Выбирает режим движения камеры.
void Camera2D::SetMode(CameraMode newMode) {
    mode = newMode;
}

// Фиксирует камеру в переданной позиции.
void Camera2D::LockAt(const Vec2& point) {
    mode = CameraMode::LockedToPoint;
    lockedPoint = point;
    //центрируем экран
    position.x = lockedPoint.x - (viewportWidth / (2.0f * zoom));
    position.y = lockedPoint.y - (viewportHeight / (2.0f * zoom));
}

// Назначает объект, за которым следует камера.
void Camera2D::SetTarget(const Vec2* targetPos, int targetW, int targetH) {
    targetPosition = targetPos;
    targetWidth = targetW;
    targetHeight = targetH;
}

// Настраивает коэффициент плавного следования.
void Camera2D::SetSmooth(float value) {
    smoothness = value;
}

// Устанавливает границы перемещения камеры.
void Camera2D::SetBounds(float minX, float minY, float maxX, float maxY) {
    hasBounds = true;
    boundMinX = minX;
    boundMinY = minY;
    boundMaxX = maxX;
    boundMaxY = maxY;

    ClampPosition();
}

// Отключает ограничение границами.
void Camera2D::DisableBounds() {
    hasBounds = false;
}

// Ограничивает положение камеры границами мира.
void Camera2D::ClampPosition() {
    if (!hasBounds)
        return;

    position.x = std::clamp(position.x, boundMinX, std::max(boundMinX, boundMaxX - viewportWidth / zoom));
    position.y = std::clamp(position.y, boundMinY, std::max(boundMinY, boundMaxY - viewportHeight / zoom));
}

// Обновляет положение камеры и эффект встряхивания.
void Camera2D::Update(float dt) {
    switch (mode) {
    case CameraMode::LockedToPoint: {
        position.x = lockedPoint.x - (viewportWidth / (2.0f * zoom));
        position.y = lockedPoint.y - (viewportHeight / (2.0f * zoom));
        break;
    }

    case CameraMode::DirectFollow: {
        if (!targetPosition)
            break;
        position.x = targetPosition->x - (viewportWidth / (2.0f * zoom)) + (targetWidth / 2.0f);
        position.y = targetPosition->y - (viewportHeight / (2.0f * zoom)) + (targetHeight / 2.0f);
        break;
    }

    case CameraMode::SmothFollow: {
        if (targetPosition) {
            float targetX = targetPosition->x - (viewportWidth / (2.0f * zoom)) + (targetWidth / 2.0f);
            float targetY = targetPosition->y - (viewportHeight / (2.0f * zoom)) + (targetHeight / 2.0f);

            // Плавное приближение камеры к игроку через Lerp
            position.x += (targetX - position.x) * std::clamp(smoothness * dt, 0.0f, 1.0f);
            position.y += (targetY - position.y) * std::clamp(smoothness * dt, 0.0f, 1.0f);
        }

        break;
    }
    }

    shakeRemaining = std::max(0.0f, shakeRemaining - std::max(0.0f, dt));
    float amplitude = shakeDuration > 0 ? shakeStrength * shakeRemaining / shakeDuration : 0;
    shakeOffset = {std::sin(shakeRemaining * 97) * amplitude, std::cos(shakeRemaining * 83) * amplitude};

    // после вычисления новой позиции
    ClampPosition();
}

// Устанавливает масштаб камеры.
void Camera2D::SetZoom(float value) {
    if (!std::isfinite(value))
        return;
    auto center = position + Vec2(viewportWidth / (2 * zoom), viewportHeight / (2 * zoom));
    zoom = std::clamp(value, 0.1f, 8.0f);
    position = {center.x - viewportWidth / (2 * zoom), center.y - viewportHeight / (2 * zoom)};
    ClampPosition(); // глобальные ограничения камеры
}

// Запускает встряхивание изображения.
void Camera2D::Shake(float strength, float seconds) {
    shakeStrength = std::max(0.0f, strength);
    shakeRemaining = shakeDuration = std::max(0.0f, seconds);
}

// Переводит мировые координаты в экранные.
Vec2 Camera2D::WorldToScreen(Vec2 p) const {
    return {(p.x - position.x) * zoom + shakeOffset.x, (p.y - position.y) * zoom + shakeOffset.y};
}

// Переводит экранную точку в мировые координаты.
Vec2 Camera2D::ScreenToWorld(Vec2 p) const {
    return {(p.x - shakeOffset.x) / zoom + position.x, (p.y - shakeOffset.y) / zoom + position.y};
}

// Переводит мировые координаты в экранные.
SDL_Rect Camera2D::WorldToScreen(SDL_Rect r) const {
    // Округляем общие границы соседних тайлов одинаково, без щелей.
    auto a = WorldToScreen(Vec2(float(r.x), float(r.y)));
    auto b = WorldToScreen(Vec2(float(r.x + r.w), float(r.y + r.h)));
    int x = int(std::floor(a.x)), y = int(std::floor(a.y));
    return {x, y, int(std::floor(b.x)) - x, int(std::floor(b.y)) - y};
}

// Возвращает границы видимой области мира.
SDL_FRect Camera2D::ViewBounds() const {
    auto p = ScreenToWorld(Vec2{});
    return {p.x, p.y, viewportWidth / zoom, viewportHeight / zoom};
}
