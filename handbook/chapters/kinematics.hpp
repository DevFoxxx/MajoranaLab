#pragma once
// =============================================================
//  MajoranaLab :: handbook/chapters/kinematics.hpp
//
//  Chapter I — Kinematics: The Geometry of Motion
// =============================================================

#include "../Topic.hpp"
#include <vector>

namespace majorana::handbook {

inline std::vector<Topic> kinematicsTopics() {
    std::vector<Topic> topics;

    // ── Describing motion in a chosen frame ───────────────────
    topics.push_back({
        "velocity_acceleration_2d",
        "Velocity and Acceleration in 2D",
        "v",
        "A tracking camera records a position vector r(t) = (x, y) in fixed Cartesian axes. "
        "To reconstruct motion, first choose the origin, the positive directions and a time zero. "
        "A path gives the geometry. Its timing determines the velocity v and acceleration a.",
        {
            {
                "Displacement and distance",
                "Δr = r(t₂) − r(t₁),   s = ∫ |v| dt",
                "m",
                "Subtract the endpoints for the vector displacement. Sum the lengths of many "
                "short steps and take the limit to obtain the distance s traveled over the same "
                "interval. The triangle inequality gives |Δr| ≤ s. A full lap has Δr = 0."
            },
            {
                "Instantaneous rates",
                "v = dr/dt,   a = dv/dt,   |v| = √(vx² + vy²)",
                "v in m/s, a in m/s²",
                "Average velocity is Δr/Δt. As the interval shrinks, the secant approaches "
                "the tangent wherever v is nonzero. Taking a second derivative component by "
                "component gives a. A change of direction alone can produce acceleration."
            },
            {
                "Tangential component",
                "aₜ = d|v|/dt = (v · a)/|v|",
                "m/s²",
                "Differentiate |v|² = v · v to obtain 2|v| d|v|/dt = 2v · a. For |v| > 0, "
                "the projection on the unit tangent v/|v| is positive while speeding up and "
                "negative while slowing down. At a stop, use Cartesian components directly."
            },
            {
                "Normal component and local radius of curvature",
                "aₙ = √(|a|² − aₜ²) = |v|²/R",
                "aₙ in m/s², R in m",
                "The remaining acceleration points toward the local center of curvature. "
                "On a short arc ds the tangent turns by dθ = ds/R radians. Multiplying its "
                "turning rate |v|/R by speed gives aₙ. On a straight segment aₙ vanishes."
            }
        },
        {"uniformly_accelerated_motion", "uniform_circular_motion",
         "uniformly_accelerated_circular_motion"},
        "demos/UACM/uacm_demo",
        "A car takes a bend of radius 40 m at 16 m/s, gaining 8 m/s each second. "
        "The inward component is 16²/40 = 6.40 m/s². The accelerometer magnitude in the "
        "plane is √(8² + 6.4²) = 10.25 m/s². Compare the two perpendicular arrows in the lab.",
        "OpenStax, University Physics Volume 1, §§4.1–4.2 and 4.4."
    });

    topics.push_back({
        "uniformly_accelerated_motion",
        "Uniformly Accelerated Motion",
        "a",
        "Specify r₀ and v₀ at t = 0. If the acceleration vector a stays constant, each "
        "velocity component changes linearly. Near a planet's surface this describes a short "
        "fall when drag and spatial variations of gravity are negligible. The free-fall "
        "laboratory measures y downward from the release point.",
        {
            {
                "Velocity and position",
                "v = v₀ + at,   r = r₀ + v₀t + ½at²",
                "m/s and m",
                "Integrate dv/dt = a from 0 to t. Integrate again using dr/dt = v. The "
                "area under each velocity graph consists of a signed rectangle v₀t and "
                "triangle at²/2. For a = 0 the graph is horizontal and position is linear."
            },
            {
                "Eliminating elapsed time",
                "|v|² − |v₀|² = 2a · (r − r₀)",
                "m²/s²",
                "Take the dot product of v − v₀ = at with v + v₀. Since constant acceleration "
                "makes (v + v₀)/2 the average velocity, the right side equals twice a dotted "
                "with displacement. The squared speed contains no information about direction."
            },
            {
                "Time to a lower level",
                "t = (√(v₀² + 2gh) − v₀)/g",
                "s",
                "Let h > 0 be the downward drop, g > 0 the local acceleration and v₀ the "
                "signed initial downward velocity. Solve h = v₀t + gt²/2. Only the positive "
                "root is a future impact. A drop from rest takes √(2h/g) seconds in SI units."
            }
        },
        {"velocity_acceleration_2d", "projectile_motion", "numerical_motion", "weight_normal"},
        "demos/UAM/uam_demo",
        "Release a sensor from rest 130 m above the ground. On Earth, g = 9.81 m/s² "
        "gives t = 5.148 s and final speed gt = 50.50 m/s. At lunar gravity, "
        "g = 1.62 m/s², the same fall takes 12.67 s. Compare the landing times.",
        "OpenStax, University Physics Volume 1, §§3.4–3.6."
    });

    topics.push_back({
        "projectile_motion",
        "Projectile Motion",
        "R",
        "Launch a point mass from the origin with speed v₀ at elevation θ above the horizontal. "
        "Take x forward and y upward. Assume uniform downward gravity g > 0, flat terrain and "
        "negligible air resistance. The two axes share a single clock and evolve independently.",
        {
            {
                "Two independent components",
                "x = v₀ cos(θ)t,   y = v₀ sin(θ)t − gt²/2",
                "m",
                "Project the launch velocity on the axes. Integrating a = (0, −g) gives "
                "vx = v₀ cos(θ) and vy = v₀ sin(θ) − gt. Integrating these velocities gives "
                "the coordinates. Mass cancels from the gravitational acceleration."
            },
            {
                "Trajectory through space",
                "y = x tan(θ) − gx²/(2v₀² cos²(θ))",
                "m",
                "When vx is nonzero, replace t in y(t) by x/vx. The quadratic term bends "
                "the path down. A vertical launch has x = 0 throughout and must be solved "
                "in time. At the top only the vertical velocity vanishes in an oblique shot."
            },
            {
                "Apex and return to launch height",
                "H = v₀² sin²(θ)/(2g),   T = 2v₀ sin(θ)/g",
                "H in m, T in s",
                "For a positive initial vertical velocity, set vy = 0 to get the ascent time "
                "v₀ sin(θ)/g. Substitution gives H. Solving y(T) = 0 gives the later root "
                "at twice that time. A different landing elevation breaks this symmetry."
            },
            {
                "Level-ground range",
                "R = v₀² sin(2θ)/g",
                "m",
                "Multiply vx by T and use 2 sin(θ) cos(θ) = sin(2θ). Angles θ and 90° − θ "
                "give the same range. At fixed speed the maximum is v₀²/g at 45°. Drag or "
                "unequal endpoint heights generally change the optimum."
            }
        },
        {"uniformly_accelerated_motion", "numerical_motion", "work_energy"},
        "demos/ProjectileMotion/projectile_demo",
        "A ball leaves a launcher at 20 m/s and 30° in g = 9.81 m/s². Its vertical speed "
        "starts at 10 m/s, so T = 20/9.81 = 2.039 s, H = 5.10 m and R = 35.31 m. "
        "At 60° the same range requires 3.531 s and the ball rises 15.29 m.",
        "OpenStax, University Physics Volume 1, §4.3."
    });

    // ── Rotation about a fixed center ─────────────────────────
    topics.push_back({
        "uniform_circular_motion",
        "Uniform Circular Motion",
        "ω",
        "A point travels around a circle of fixed radius R > 0 with constant angular "
        "velocity ω. Take counterclockwise angles as positive, measured from the x axis. "
        "Use radians for differentiation. A negative ω reverses the traversal direction.",
        {
            {
                "Position and phase",
                "θ = θ₀ + ωt,   r = R(cos θ, sin θ)",
                "θ in rad, r in m",
                "Place the origin at the center. Integrate dθ/dt = ω, then project the "
                "radius onto each axis. Each coordinate alone executes simple harmonic motion."
            },
            {
                "Velocity and period",
                "|v| = R|ω|,   T = 2π/|ω|,   f = 1/T",
                "m/s, s and Hz",
                "Differentiation gives v = Rω(−sin θ, cos θ), perpendicular to r. One turn "
                "changes phase by 2π in magnitude. At ω = 0 the point is stationary, with "
                "zero frequency and no finite period of revolution."
            },
            {
                "Centripetal acceleration",
                "a = −ω²r,   aₙ = Rω² = |v|²/R",
                "m/s²",
                "Differentiate v once more. The minus sign puts a toward the center. The "
                "tangential component vanishes because v · a = 0. In dynamics, a real force "
                "such as tension must supply this inward acceleration."
            }
        },
        {"velocity_acceleration_2d", "uniformly_accelerated_circular_motion", "shm_intro", "gravity"},
        "demos/UniformCircularMotion/ucm_demo",
        "At the rim of a wheel of radius 5 m turning at 0.4 rad/s, speed is 2 m/s, "
        "period is 15.71 s and inward acceleration is 0.80 m/s². At twice the angular "
        "speed the acceleration reaches 3.20 m/s² while the period halves.",
        "OpenStax, University Physics Volume 1, §§4.4, 6.3 and 15.3."
    });

    topics.push_back({
        "uniformly_accelerated_circular_motion",
        "Uniformly Accelerated Circular Motion",
        "α",
        "A rotating platform speeds up or slows down at constant angular acceleration α. "
        "The radius R stays fixed. Positive tangential components point in the direction "
        "of increasing angle. The inward direction rotates with the particle.",
        {
            {
                "Angular velocity and angle",
                "ω = ω₀ + αt,   θ = θ₀ + ω₀t + ½αt²",
                "ω in rad/s, θ in rad, α in rad/s²",
                "Integrate α twice using the initial phase and angular velocity. If α changes "
                "during a run, take the current θ and ω as initial values for the next interval."
            },
            {
                "Rotation without an explicit time variable",
                "ω² − ω₀² = 2α(θ − θ₀)",
                "rad²/s²",
                "Multiply ω − ω₀ = αt by ω + ω₀ and use the mean angular velocity. Count "
                "complete turns in θ − θ₀. Reducing the angle modulo 2π loses that information."
            },
            {
                "Perpendicular accelerations",
                "aₜ = Rα,   aₙ = Rω²,   |a| = √(aₜ² + aₙ²)",
                "m/s²",
                "Differentiate Rω along the positive tangent. The changing magnitude contributes "
                "Rα along that axis. Rotation of the axis at rate ω contributes Rω² inward. "
                "At a reversal ω = 0, only the tangential component can remain."
            }
        },
        {"uniform_circular_motion", "velocity_acceleration_2d", "newton_second"},
        "demos/UACM/uacm_demo",
        "A platform starts from rest with α = 0.20 rad/s². After 2 s it has turned "
        "0.40 rad and reached ω = 0.40 rad/s. At R = 40 m the tangential acceleration "
        "is 8 m/s² and the inward component is 6.40 m/s². They become equal after 2.24 s.",
        "OpenStax, University Physics Volume 1, §§10.1–10.3."
    });

    topics.push_back({
        "numerical_motion",
        "Numerical Motion and Step Error",
        "h",
        "Use an exact trajectory to test a numerical solver. Let h > 0 be a time step, "
        "v the signed vertical velocity, y the height and a = −g a constant acceleration. "
        "Compare heights at the same physical time, before enforcing any floor constraint.",
        {
            {
                "Explicit Euler",
                "v₁ = v₀ + ah,   y₁ = y₀ + v₀h",
                "v in m/s, y in m",
                "Replace the integral of velocity by a rectangle at the initial velocity. "
                "The exact displacement is v₀h + ah²/2. For downward gravity the missing term "
                "leaves the numerical height too high by gh²/2 in one step."
            },
            {
                "Velocity-first symplectic Euler",
                "v₁ = v₀ + ah,   y₁ = y₀ + v₁h",
                "v in m/s, y in m",
                "Use the final velocity for the rectangle. This adds ah² instead of ah²/2, "
                "so the height is too low by gh²/2. For conservative separable Hamiltonian "
                "systems the scheme preserves phase space area in one degree of freedom. "
                "It generally changes the energy slightly at each step."
            },
            {
                "Accumulated error for a constant force",
                "|y_numeric − y_exact| = g Σ(hᵢ²)/2",
                "m",
                "Both Euler schemes give the exact velocity here apart from rounding. Add "
                "their per-step position errors with the appropriate sign. For equal steps "
                "this gives gth/2 in magnitude. Include any shorter final step separately."
            },
            {
                "Fourth-order Runge–Kutta",
                "Δy = h(v₁ + 2v₂ + 2v₃ + v₄)/6",
                "m",
                "Here the four velocities are stage values at the start, two midpoint "
                "estimates and the end. For constant a their weighted mean is exactly "
                "v_start + ah/2. With smooth variable forces, evaluate each stage's force "
                "at its predicted state for fourth-order convergence on a fixed time interval."
            }
        },
        {"uniformly_accelerated_motion", "projectile_motion", "damped_oscillations", "nbody"},
        "demos/ProjectileMotion/projectile_demo",
        "At t = 2 s, with g = 9.81 m/s² and h = 1/60 s, explicit Euler overshoots by "
        "0.1635 m and velocity-first Euler undershoots by the same amount. Halving h halves "
        "these errors. Compare both against RK4 at the predicted return time in the lab.",
        "R. L. Burden and J. D. Faires, Numerical Analysis, 9th ed., ch. 5. "
        "E. Hairer, C. Lubich and G. Wanner, Geometric Numerical Integration, 2nd ed., ch. VI."
    });

    return topics;
}

} // namespace majorana::handbook
