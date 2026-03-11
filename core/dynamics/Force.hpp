#pragma once
// =============================================================
//  MajoranaLab :: core/dynamics/Force.hpp
//
//  Represents a physical force as a 2D vector with a label.
//
//  A force is any interaction that can change the state of motion
//  of a body. Forces are vectors: they have magnitude and direction.
//  Multiple forces acting on a body are summed vectorially.
// =============================================================

#include "../math/Vector2.hpp"
#include <string>
#include <vector>
#include <numeric>

namespace majorana {

// ── Force type enum ──────────────────────────────────────────
enum class ForceType {
    Generic,
    Weight,         // F = m·g  (downward)
    Normal,         // N ⊥ surface
    Friction,       // kinetic or static
    Spring,         // Hooke: F = -k·x
    Applied,        // arbitrary external force
    Tension,        // string/rope tension
    Drag,           // air resistance (future)
    Contact,        // generic contact force
};

// ── Force struct ─────────────────────────────────────────────
struct Force {
    Vec2        vector;             // components in world frame [N]
    ForceType   type  = ForceType::Generic;
    std::string label = "F";

    // Magnitude
    double magnitude() const { return vector.magnitude(); }

    // Unit vector (direction)
    Vec2 direction() const { return vector.normalized(); }

    // ── Constructors ─────────────────────────────────────────
    Force() = default;

    Force(Vec2 v, ForceType t = ForceType::Generic,
          std::string lbl = "F")
        : vector(v), type(t), label(std::move(lbl)) {}

    Force(double fx, double fy, ForceType t = ForceType::Generic,
          std::string lbl = "F")
        : vector{fx, fy}, type(t), label(std::move(lbl)) {}
};

// ── Net force (vector sum of all applied forces) ─────────────
//
//   ΣF = F₁ + F₂ + ... + Fₙ
//
//   This is the key quantity in Newton's second law: ΣF = m·a
//
inline Vec2 netForce(const std::vector<Force>& forces) {
    Vec2 sum = Vec2::zero();
    for (const auto& f : forces)
        sum = sum + f.vector;
    return sum;
}

// ── Force decomposition along a direction ────────────────────
//
//   F_parallel = (F · û) · û       (component along û)
//   F_perp     = F - F_parallel    (component ⊥ û)
//
inline Vec2 parallelComponent(const Force& f, Vec2 unit_dir) {
    double proj = f.vector.dot(unit_dir);
    return unit_dir * proj;
}

inline Vec2 perpendicularComponent(const Force& f, Vec2 unit_dir) {
    return f.vector - parallelComponent(f, unit_dir);
}

} // namespace majorana
