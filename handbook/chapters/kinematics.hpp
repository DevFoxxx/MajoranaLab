#pragma once
// =============================================================
//  MajoranaLab :: handbook/chapters/kinematics.hpp
//
//  Chapter — Kinematics: The Geometry of Motion
//
//  Topics:
//    1. Projectile Motion
//    2. Uniformly Accelerated Motion (UAM)
//    3. Uniform Circular Motion (UCM)
//    4. Uniformly Accelerated Circular Motion (UACM)
//    5. Velocity and Acceleration in 2D
// =============================================================

#include "../Topic.hpp"
#include <vector>

namespace majorana::handbook {

inline std::vector<Topic> kinematicsTopics() {
    
    std::vector<Topic> topics;

    // =========================================================
    //  1. PROJECTILE MOTION
    // =========================================================
    topics.push_back({
        "projectile_motion",
        "Projectile Motion",
        "",  // no emoji
        "A body launched with speed v₀ at angle θ. "
        "Horizontal motion is uniform (no air resistance), "
        "vertical is free fall. The two components are independent.",
        {
            {
                "Position",
                "x(t) = v₀·cos(θ)·t\n"
                "y(t) = v₀·sin(θ)·t - ½·g·t²",
                "[x,y] = m",
                "Horizontal: URM (aₓ = 0)\n"
                "Vertical:   UAM (aᵧ = -g)\n"
                "The trajectory is a parabola independent of mass."
            },
            {
                "Range and height",
                "R = v₀²·sin(2θ) / g\n"
                "H = v₀²·sin²(θ) / (2g)\n"
                "T = 2·v₀·sin(θ) / g",
                "[R,H] = m, [T] = s",
                "Max range at θ = 45°.\n"
                "Range symmetry: θ and (90°-θ) yield the same R."
            }
        },
        { "uniform_circular_motion", "uniformly_accelerated_motion" },
        "demos/ProjectileMotion/projectile_demo"
    });

    // =========================================================
    //  2. UNIFORMLY ACCELERATED MOTION (UAM)
    // =========================================================
    topics.push_back({
        "uniformly_accelerated_motion",
        "Uniformly Accelerated Motion",
        "",
        "Motion with a constant acceleration vector 'a'. "
        "The velocity vector changes linearly over time.",
        {
            {
                "Equations",
                "v(t) = v₀ + a·t\n"
                "r(t) = r₀ + v₀·t + ½·a·t²",
                "[r]=m, [v]=m/s, [a]=m/s²",
                "Derived by integrating the constant acceleration vector."
            },
            {
                "Speed-displacement (Torricelli)",
                "v² = v₀² + 2·a·Δr",
                "—",
                "Connects final speed and displacement without the time variable."
            }
        },
        { "projectile_motion" },
        "demos/UAM/uam_demo"
    });

    // =========================================================
    //  3. UNIFORM CIRCULAR MOTION (UCM)
    // =========================================================
    topics.push_back({
        "uniform_circular_motion",
        "Uniform Circular Motion",
        "",
        "Constant speed on a circle of radius R. "
        "Acceleration is purely centripetal (changing direction only).",
        {
            {
                "Kinematics",
                "θ(t) = θ₀ + ω·t\n"
                "|v|  = R·ω = const\n"
                "T    = 2π / ω",
                "[ω]=rad/s, [v]=m/s, [T]=s",
                "Velocity is always tangent to the circle (v ⊥ r)."
            },
            {
                "Centripetal acceleration",
                "aₙ = v²/R = ω²·R\n"
                "direction: toward the center",
                "[aₙ] = m/s²",
                "No tangential acceleration (aₜ = 0) since speed is constant."
            }
        },
        { "projectile_motion", "uniformly_accelerated_circular_motion" },
        "demos/UniformCircularMotion/ucm_demo"
    });

    // =========================================================
    //  4. UNIFORMLY ACCELERATED CIRCULAR MOTION (UACM)
    // =========================================================
    topics.push_back({
        "uniformly_accelerated_circular_motion",
        "Uniformly Accelerated Circular Motion",
        "",
        "Circular motion with constant angular acceleration α. "
        "The object changes both its rotation speed and direction.",
        {
            {
                "Angular equations",
                "ω(t) = ω₀ + α·t\n"
                "θ(t) = θ₀ + ω₀·t + ½·α·t²",
                "[α]=rad/s², [ω]=rad/s",
                "Perfect analogues to linear UAM equations."
            },
            {
                "Acceleration components",
                "aₜ = R·α\n"
                "aₙ = ω²·R\n"
                "|a| = sqrt(aₜ² + aₙ²)",
                "[a] = m/s²",
                "aₜ changes magnitude of v; aₙ changes direction."
            }
        },
        { "uniform_circular_motion" },
        "demos/UACM/uacm_demo"
    });

    // =========================================================
    //  5. VELOCITY AND ACCELERATION IN 2D
    // =========================================================
    topics.push_back({
        "velocity_acceleration_2d",
        "Velocity and Acceleration in 2D",
        "",
        "General motion in the plane. Acceleration is decomposed "
        "into tangential and centripetal components along the path.",
        {
            {
                "Velocity",
                "v(t) = dr/dt = (ẋ, ẏ)\n"
                "|v|  = sqrt(vx² + vy²)",
                "[v] = m/s",
                "Always tangent to the trajectory at every point."
            },
            {
                "Intrinsic Decomposition",
                "a = aₜ·v̂ + aₙ·n̂\n"
                "aₜ = d|v|/dt\n"
                "aₙ = v²/R",
                "[a] = m/s²",
                "v̂: unit tangent; n̂: unit normal (pointing to curvature center)."
            }
        },
        { "uniform_circular_motion", "uniformly_accelerated_motion" },
        ""  // No demo: Conceptual Topic
    });

    return topics;
}

} // namespace majorana::handbook