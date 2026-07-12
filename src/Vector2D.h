#pragma once
#include <iostream>
#include <cmath>

struct Vector2D {
    float x;
    float y;

    Vector2D() : x(0.0f), y(0.0f) {}

    Vector2D(float x_in, float y_in) : x(x_in), y(y_in) {}
    
    Vector2D operator+(const Vector2D& RightSide) const {
        return Vector2D(x + RightSide.x, y + RightSide.y);
    }

    Vector2D operator-(const Vector2D& RightSide) const {
        return Vector2D(x - RightSide.x, y - RightSide.y);
    }

    Vector2D operator*(float scalar) const {
        return Vector2D(x * scalar, y * scalar);
    }
};
