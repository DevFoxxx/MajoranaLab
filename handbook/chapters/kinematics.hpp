#pragma once
#include "../Topic.hpp"
#include <vector>

namespace majorana::handbook {

inline std::vector<Topic> kinematicsTopics() {
    return {
        {
            "projectile_motion",
            "Projectile Motion",
            "🎯",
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
                    "Trajectory is a parabola."
                },
                {
                    "Range and height",
                    "R = v₀²·sin(2θ) / g\n"
                    "H = v₀²·sin²(θ) / (2g)\n"
                    "T = 2·v₀·sin(θ) / g",
                    "[R,H] = m, [T] = s",
                    "Max range at θ = 45°: R_max = v₀²/g\n"
                    "R(θ) = R(90°-θ)  — symmetry around 45°"
                }
            },
            {"uniform_circular_motion", "uniformly_accelerated_motion"}
        },
        {
            "uniformly_accelerated_motion",
            "Uniformly Accelerated Motion",
            "⚡",
            "Motion with constant acceleration vector a. "
            "Special case: free fall with a = -g ĵ.",
            {
                {
                    "Equations",
                    "v(t) = v₀ + a·t\n"
                    "r(t) = r₀ + v₀·t + ½·a·t²",
                    "[r]=m, [v]=m/s, [a]=m/s²",
                    "Derived by integrating a = const twice."
                },
                {
                    "Speed-displacement (no time)",
                    "v² = v₀² + 2·a·Δr",
                    "—",
                    "Eliminate t between the two equations above."
                }
            },
            {"projectile_motion"}
        },
        {
            "uniform_circular_motion",
            "Uniform Circular Motion",
            "⭕",
            "Constant speed on a circle of radius R. "
            "Speed is constant but direction changes — "
            "so acceleration is NOT zero.",
            {
                {
                    "Kinematics",
                    "θ(t) = θ₀ + ω·t\n"
                    "|v|  = R·ω = const\n"
                    "T    = 2π / ω",
                    "[ω]=rad/s, [v]=m/s, [T]=s",
                    "v is always tangent to the circle.\n"
                    "v ⊥ r at every instant."
                },
                {
                    "Centripetal acceleration",
                    "aₙ = v²/R = ω²·R\n"
                    "direction: toward the center",
                    "[aₙ] = m/s²",
                    "aₜ = 0 (speed constant)\n"
                    "All acceleration is centripetal."
                }
            },
            {"projectile_motion", "uniformly_accelerated_circular_motion"}
        },
        {
            "uniformly_accelerated_circular_motion",
            "Uniformly Accelerated Circular Motion",
            "🌀",
            "Circular motion with constant angular acceleration α. "
            "Both tangential and centripetal acceleration are present.",
            {
                {
                    "Angular equations",
                    "ω(t) = ω₀ + α·t\n"
                    "θ(t) = θ₀ + ω₀·t + ½·α·t²",
                    "[α]=rad/s², [ω]=rad/s",
                    "Angular analogues of UAM equations:\n"
                    "  θ↔x,  ω↔v,  α↔a"
                },
                {
                    "Acceleration components",
                    "aₜ = R·α\n"
                    "aₙ = ω²·R\n"
                    "|a| = sqrt(aₜ² + aₙ²)",
                    "[a] = m/s²",
                    "aₜ changes speed, aₙ changes direction.\n"
                    "They are perpendicular → |a|² = aₜ² + aₙ²"
                }
            },
            {"uniform_circular_motion"}
        },
        {
            "velocity_acceleration_2d",
            "Velocity and Acceleration in 2D",
            "📐",
            "In the plane, velocity and acceleration are vectors. "
            "Acceleration decomposes into tangential (changes speed) "
            "and centripetal (changes direction) components.",
            {
                {
                    "Velocity",
                    "v(t) = dr/dt = (ẋ, ẏ)\n"
                    "|v|  = sqrt(vx² + vy²)",
                    "[v] = m/s",
                    "Always tangent to the trajectory."
                },
                {
                    "Acceleration decomposition",
                    "a = aₜ·v̂ + aₙ·n̂\n"
                    "aₜ = d|v|/dt\n"
                    "aₙ = v²/R",
                    "[a] = m/s²",
                    "v̂ = unit tangent,  n̂ = unit normal (toward center)\n"
                    "v̂ ⊥ n̂  always"
                }
            },
            {"uniform_circular_motion", "uniformly_accelerated_motion"}
        }
    };
}

} // namespace majorana::handbook
