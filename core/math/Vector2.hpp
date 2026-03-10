#pragma once
// ─────────────────────────────────────────────────────────────
//  MajoranaLab :: core/math/Vec2.hpp
//  Two-dimensional floating-point vector (double precision)
// ─────────────────────────────────────────────────────────────

#include <cmath>
#include <ostream>
#include <stdexcept>
#include <string>

namespace majorana {

struct Vec2 {
    double x{0.0};
    double y{0.0};

    // ── Constructors ──────────────────────────────────────────
    constexpr Vec2() = default;
    constexpr Vec2(double x, double y) : x(x), y(y) {}

    // ── Arithmetic Operators ─────────────────────────────────
    constexpr Vec2 operator+(const Vec2& v) const { return {x + v.x, y + v.y}; }
    constexpr Vec2 operator-(const Vec2& v) const { return {x - v.x, y - v.y}; }
    constexpr Vec2 operator*(double s)      const { return {x * s,   y * s};   }
    constexpr Vec2 operator/(double s)      const { return {x / s,   y / s};   }
    constexpr Vec2 operator-()              const { return {-x, -y};            }

    constexpr Vec2& operator+=(const Vec2& v) { x += v.x; y += v.y; return *this; }
    constexpr Vec2& operator-=(const Vec2& v) { x -= v.x; y -= v.y; return *this; }
    constexpr Vec2& operator*=(double s)      { x *= s;   y *= s;   return *this; }
    constexpr Vec2& operator/=(double s)      { x /= s;   y /= s;   return *this; }

    constexpr bool operator==(const Vec2& v) const { return x == v.x && y == v.y; }
    constexpr bool operator!=(const Vec2& v) const { return !(*this == v); }

    // ── Dot Product ──────────────────────────────────────────
    //  A·B = |A||B|cosθ = Ax·Bx + Ay·By
    constexpr double dot(const Vec2& v) const { return x * v.x + y * v.y; }

    // ── Cross Product (z-component) ──────────────────────────
    //  |A×B| = Ax·By - Ay·Bx (scalar in 2D, representing z-direction)
    constexpr double cross(const Vec2& v) const { return x * v.y - y * v.x; }

    // ── Magnitude (Length) ───────────────────────────────────
    //  |A| = sqrt(Ax² + Ay²) Pythagorean Theorem
    double magnitude()  const { return std::sqrt(x * x + y * y); }
    constexpr double magnitudeSquared() const { return x * x + y * y; }

    // ── Unit Vector (Normalized) ─────────────────────────────
    //  Â = A / |A|
    Vec2 normalized() const {
        double mag = magnitude();
        if (mag < 1e-12)
            throw std::runtime_error("Vec2::normalized() — Null vector");
        return {x / mag, y / mag};
    }

    // ── Angle relative to x-axis (radians) ───────────────────
    double angle() const { return std::atan2(y, x); }

    // ── Rotation by angle theta (radians) ────────────────────
    Vec2 rotated(double theta) const {
        double c = std::cos(theta);
        double s = std::sin(theta);
        return {x * c - y * s, x * s + y * c};
    }

    // ── Projection onto vector u ─────────────────────────────
    //  proj_u(A) = (A·u / |u|²) · u
    Vec2 projectedOnto(const Vec2& u) const {
        double denom = u.magnitudeSquared();
        if (denom < 1e-12)
            throw std::runtime_error("Vec2::projectedOnto() — Null vector");
        return u * (dot(u) / denom);
    }

    // ── Distance between two points ──────────────────────────
    double distanceTo(const Vec2& v) const { return (*this - v).magnitude(); }

    // ── Special Vectors ──────────────────────────────────────
    static constexpr Vec2 zero()  { return {0.0, 0.0}; }
    static constexpr Vec2 unitX() { return {1.0, 0.0}; }
    static constexpr Vec2 unitY() { return {0.0, 1.0}; }

    // ── Printing ─────────────────────────────────────────────
    std::string toString() const {
        return "Vec2(" + std::to_string(x) + ", " + std::to_string(y) + ")";
    }

    friend std::ostream& operator<<(std::ostream& os, const Vec2& v) {
        return os << "Vec2(" << v.x << ", " << v.y << ")";
    }
};

// Scalar * Vector multiplication (s * v)
constexpr Vec2 operator*(double s, const Vec2& v) { return v * s; }

} // namespace majorana