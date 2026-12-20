#pragma once

struct Vec2 {
    float x = 0.0f;
    float y = 0.0f;

    //Конструктор
    Vec2() = default;
    Vec2(float x, float y): x(x), y(y) {}

    //Сложение
    Vec2 operator+(const Vec2& rhs) const {
        return Vec2(x + rhs.x, y + rhs.y);
    }

    //Прибавление к текущем вектору
    void operator+=(const Vec2& rhs) {
        x += rhs.x;
        y += rhs.y;
    }

    //Умножение на число
    Vec2 operator*(float scalar) const {
        return Vec2(x * scalar, y * scalar);
    }
};