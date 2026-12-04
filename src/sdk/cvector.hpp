#pragma once
#include <numbers>
#include <cmath>

struct CVector2D {
    constexpr CVector2D(const float x = 0.0f, const float y = 0.0f) : x(x), y(y) {
    }

    [[nodiscard]] bool IsZero() const {
        // @note: to make this implementation right, we should use fpclassify here, but game aren't doing same, probably it's better to keep this same, just ensure that it will be compiled same
        return (this->x == 0.0f && this->y == 0.0f);
    }

    float x = 0.0f, y = 0.0f;
};

class CVector3D {
public:
    constexpr CVector3D operator+(const CVector3D& other) const {
        return {x + other.x, y + other.y, z + other.z};
    }

    constexpr CVector3D operator-(const CVector3D& other) const {
        return {x - other.x, y - other.y, z - other.z};
    }

    constexpr CVector3D operator*(const CVector3D& other) const {
        return {x * other.x, y * other.y, z * other.z};
    }

    constexpr CVector3D operator/(const CVector3D& other) const {
        return {x / other.x, y / other.y, z / other.z};
    }

    constexpr CVector3D Scale(float factor) const {
        return {x * factor, y * factor, z * factor};
    }

    inline CVector3D ToAngle() const {
        return {std::atan2(-z, std::hypot(x, y)) * (180.0f / std::numbers::pi_v<float>),
                std::atan2(y, x) * (180.0f / std::numbers::pi_v<float>),
                0.0f};
    }

    float x{}, y{}, z{};
};

__declspec(align(16)) class CVectorAligned : public CVector3D {
public:
    constexpr CVectorAligned operator-(const CVectorAligned& other) const {
        return {
            {x - other.x, y - other.y, z - other.z},
            w - other.w
        };
    }

    float w{};
};
