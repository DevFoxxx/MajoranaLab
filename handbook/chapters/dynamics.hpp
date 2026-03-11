#pragma once
// =============================================================
//  MajoranaLab :: handbook/chapters/dynamics.hpp
//
//  Chapter — Dynamics: Forces and Newton's Laws
//
//  Topics:
//    1. Newton's First Law  (Inertia)
//    2. Newton's Second Law (F = m·a)
//    3. Newton's Third Law  (Action–Reaction)
//    4. Linear Momentum & Impulse
//    5. Weight & Normal Force
//    6. Static & Kinetic Friction
//    7. Inclined Plane
//    8. Hooke's Law & Springs
//    9. Work & Kinetic Energy
//   10. Simple Harmonic Motion (intro)
// =============================================================

#include "../Topic.hpp"

namespace majorana::handbook {

inline std::vector<Topic> dynamicsTopics() {

    std::vector<Topic> topics;

    // =========================================================
    //  1. NEWTON'S FIRST LAW — Inertia
    // =========================================================
    topics.push_back({
        "newton_first",
        "Newton's First Law — Inertia",
        "",
        "A body remains at rest or in uniform rectilinear motion "
        "unless acted upon by a net external force. "
        "Inertia is the tendency of matter to resist changes in its state of motion.",
        {
            {
                "First Law (Law of Inertia)",
                "ΣF = 0  ⟺  a = 0  ⟺  v = const",
                "—",
                "Originally stated by Galileo, formalized by Newton (1687).\n"
                "An isolated body (no net force) never spontaneously changes speed or direction.\n\n"
                "Inertial reference frames:\n"
                "  Newton's laws hold only in frames that are themselves\n"
                "  not accelerating — called inertial frames.\n"
                "  The Earth is approximately inertial for most problems.\n\n"
                "Consequence:\n"
                "  If ΣF = 0, the body is in mechanical equilibrium.\n"
                "  It may be at rest OR moving at constant velocity.\n"
                "  Both are equivalent — motion is relative."
            },
            {
                "Inertia and Mass",
                "Inertia ∝ mass m   [kg]",
                "[m] = kg",
                "Mass quantifies inertia: a more massive body is harder to accelerate.\n"
                "  → Same force on 2 kg vs 10 kg: the 10 kg accelerates 5× less.\n\n"
                "Mass is an intrinsic scalar property of matter.\n"
                "It is NOT the same as weight (which depends on g)."
            }
        },
        { "newton_second", "newton_third" },
        ""
    });

    // =========================================================
    //  2. NEWTON'S SECOND LAW — F = m·a
    // =========================================================
    topics.push_back({
        "newton_second",
        "Newton's Second Law — F = m·a",
        "",
        "The acceleration of a body is directly proportional to the net force "
        "acting on it and inversely proportional to its mass. "
        "This is the fundamental equation of classical dynamics.",
        {
            {
                "Second Law",
                "ΣF = m · a\n"
                "a  = ΣF / m",
                "[F] = N = kg·m/s²",
                "ΣF: vector sum of ALL forces acting on the body.\n"
                "m:  inertial mass (scalar, always positive).\n"
                "a:  resulting acceleration (vector, same direction as ΣF).\n\n"
                "Key points:\n"
                "  → a is INSTANTANEOUS: it reflects the force at that moment.\n"
                "  → If ΣF changes over time, so does a.\n"
                "  → Only external forces count: internal forces cancel (3rd law).\n\n"
                "Momentum form (more general):\n"
                "  ΣF = dp/dt = d(mv)/dt\n"
                "  Reduces to F=ma when mass is constant."
            },
            {
                "Superposition of Forces",
                "ΣF = F₁ + F₂ + ... + Fₙ",
                "[F] = N",
                "Forces are vectors — they add geometrically (head-to-tail).\n"
                "Each force is independent: knowing one doesn't tell you the others.\n\n"
                "Free body diagram (FBD):\n"
                "  Draw the body in isolation. Draw ALL forces as arrows.\n"
                "  The net arrow gives you ΣF → then apply a = ΣF/m.\n"
                "  Never include forces the body exerts ON others."
            },
            {
                "1 Newton defined",
                "1 N = 1 kg · m/s²",
                "[F] = N",
                "The force needed to accelerate 1 kg by 1 m/s² in 1 second.\n"
                "Reference values:\n"
                "  Weight of ~100g apple : ≈ 1 N\n"
                "  Weight of adult (70kg): ≈ 686 N\n"
                "  Thrust of space rocket: ~ 10⁷ N"
            }
        },
        { "newton_first", "newton_third", "weight_normal", "linear_momentum" },
        ""
    });

    // =========================================================
    //  3. NEWTON'S THIRD LAW — Action–Reaction
    // =========================================================
    topics.push_back({
        "newton_third",
        "Newton's Third Law — Action & Reaction",
        "",
        "For every force that body A exerts on body B, body B exerts "
        "an equal and opposite force on body A. "
        "Forces always come in pairs — but they act on DIFFERENT bodies.",
        {
            {
                "Third Law",
                "F_AB = -F_BA\n"
                "|F_AB| = |F_BA|",
                "[F] = N",
                "F_AB: force exerted BY body A ON body B.\n"
                "F_BA: force exerted BY body B ON body A (reaction).\n\n"
                "The two forces:\n"
                "  → Are equal in magnitude\n"
                "  → Are opposite in direction\n"
                "  → Act on DIFFERENT bodies (never cancel each other)\n"
                "  → Are of the same type (both contact, both gravitational...)\n"
                "  → Act simultaneously — there is no delay\n\n"
                "Common mistake: thinking action and reaction cancel.\n"
                "They don't — they're on different bodies, so they\n"
                "appear in DIFFERENT free body diagrams."
            },
            {
                "Classic examples",
                "Rocket: gas pushed back → rocket pushed forward\n"
                "Walk:  foot pushes Earth back → Earth pushes foot forward\n"
                "Book on table: W = -N  (different types! not 3rd law pair)",
                "—",
                "The book-table example is a common confusion:\n"
                "  W (gravity on book, by Earth) and N (contact, by table)\n"
                "  are NOT a Newton's 3rd law pair — they're on the SAME body.\n"
                "  The real pairs are:\n"
                "    W_book↓  ↔  W_Earth↑  (gravitational, book↔Earth)\n"
                "    N_table↑ ↔  N_book↓   (contact, table↔book)"
            }
        },
        { "newton_second", "weight_normal" },
        ""
    });

    // =========================================================
    //  4. LINEAR MOMENTUM & IMPULSE
    // =========================================================
    topics.push_back({
        "linear_momentum",
        "Linear Momentum & Impulse",
        "",
        "Linear momentum p = m·v is the quantity of motion. "
        "Impulse J = F·Δt changes momentum. "
        "When net force is zero, momentum is conserved — one of the most powerful laws in physics.",
        {
            {
                "Linear momentum",
                "p = m · v",
                "[p] = kg·m/s",
                "Momentum is a vector: same direction as velocity.\n"
                "A slow massive body can have the same momentum as a fast light one.\n\n"
                "Newton's 2nd law in momentum form:\n"
                "  ΣF = dp/dt\n"
                "  This is the original formulation — more general than F=ma.\n"
                "  Applies even when mass varies (rockets, rain falling on cart)."
            },
            {
                "Impulse",
                "J = F · Δt   (constant force)\n"
                "J = ∫F dt    (general)",
                "[J] = N·s = kg·m/s",
                "Impulse measures the effect of a force over time.\n\n"
                "Impulse-Momentum Theorem:\n"
                "  J = ΔP = m·(v_f - v_i)\n\n"
                "Practical use — collisions and impacts:\n"
                "  In a car crash: J = Δp is fixed (car stops from 100 km/h).\n"
                "  Airbag increases Δt → reduces peak force F = J/Δt.\n"
                "  Same ΔP, much less peak force."
            },
            {
                "Conservation of momentum",
                "If ΣF_ext = 0  →  p_total = const\n"
                "m₁·v₁ + m₂·v₂ = const",
                "[p] = kg·m/s",
                "In an isolated system (no external forces), total momentum is conserved.\n\n"
                "Applies in:\n"
                "  → Collisions (elastic and inelastic)\n"
                "  → Explosions\n"
                "  → Rocket propulsion\n\n"
                "Note: momentum conservation is more fundamental than energy conservation\n"
                "— it holds even in perfectly inelastic collisions where KE is lost."
            }
        },
        { "newton_second", "newton_third" },
        "demos/NewtonsCradle/newtons_cradle_demo"
    });

    // =========================================================
    //  5. WEIGHT & NORMAL FORCE
    // =========================================================
    topics.push_back({
        "weight_normal",
        "Weight & Normal Force",
        "",
        "Weight is the gravitational force on a body near a planet's surface. "
        "The normal force is the surface's perpendicular reaction. "
        "They are NOT a Newton's 3rd law pair.",
        {
            {
                "Weight",
                "W = m · g   (downward)\n"
                "|W| = m · g",
                "[W] = N",
                "g = gravitational field strength [m/s²]\n"
                "  Earth surface: g ≈ 9.81 m/s²\n"
                "  Moon surface:  g ≈ 1.62 m/s²\n"
                "  Mars surface:  g ≈ 3.71 m/s²\n\n"
                "Weight vs Mass:\n"
                "  Mass m: intrinsic, scalar, same everywhere [kg]\n"
                "  Weight W: force, vector, depends on g [N]\n"
                "  Same mass weighs 6× less on the Moon."
            },
            {
                "Normal force — flat surface",
                "N = m · g          (no vertical acceleration)\n"
                "N = m · (g + ay)   (in elevator)",
                "[N] = N",
                "The normal force adjusts to prevent penetration into the surface.\n\n"
                "Elevator scenarios (ay = vertical acceleration of elevator):\n"
                "  ay > 0 (accelerating up)   → N > mg  (feel heavier)\n"
                "  ay = 0 (constant speed)     → N = mg\n"
                "  ay < 0 (accelerating down)  → N < mg  (feel lighter)\n"
                "  ay = -g (free fall)          → N = 0   (weightlessness)\n\n"
                "Weightlessness is NOT the absence of gravity —\n"
                "it's the absence of a normal force (nothing pushes back)."
            },
            {
                "Normal force — inclined plane",
                "N = m · g · cos(θ)\n"
                "W_∥ = m · g · sin(θ)   (along slope, downhill)\n"
                "W_⊥ = m · g · cos(θ)   (into surface)",
                "[N] = N, [θ] = rad",
                "Decompose weight into components parallel and perpendicular to slope:\n"
                "  W_⊥ = m·g·cos θ → balanced by N (no penetration)\n"
                "  W_∥ = m·g·sin θ → causes acceleration down the slope\n\n"
                "At θ=0°: W_∥=0, N=mg (flat surface)\n"
                "At θ=90°: W_∥=mg, N=0 (vertical wall — free fall)"
            }
        },
        { "newton_second", "friction", "inclined_plane" },
        ""
    });

    // =========================================================
    //  6. FRICTION
    // =========================================================
    topics.push_back({
        "friction",
        "Static & Kinetic Friction",
        "",
        "Friction is the tangential force between surfaces in contact. "
        "Static friction prevents motion; kinetic friction opposes sliding. "
        "It always acts parallel to the surface, opposing relative motion (or tendency of motion).",
        {
            {
                "Kinetic friction",
                "fk = μk · N",
                "[fk] = N",
                "Acts when surfaces are sliding against each other.\n"
                "Direction: always opposite to velocity (opposes motion).\n\n"
                "μk = kinetic friction coefficient (dimensionless, 0–1 typically)\n"
                "N  = normal force\n\n"
                "Amontons' laws (empirical, approximate):\n"
                "  1. fk is proportional to N\n"
                "  2. fk is independent of contact area\n"
                "  3. fk is (approximately) independent of sliding speed\n\n"
                "Typical values of μk:\n"
                "  Ice on ice: 0.02    Wood on wood: 0.2\n"
                "  Rubber on dry road: 0.7    Steel on steel: 0.1–0.5"
            },
            {
                "Static friction",
                "fs ≤ μs · N\n"
                "fs_max = μs · N   (threshold of motion)",
                "[fs] = N",
                "Acts when surfaces are at rest relative to each other.\n"
                "Adjusts to exactly balance the applied tangential force,\n"
                "up to its maximum value fs_max = μs·N.\n\n"
                "Always: μk < μs   (harder to START than to keep moving)\n\n"
                "When F_applied > μs·N:\n"
                "  → body starts sliding\n"
                "  → friction drops from μs·N to μk·N  (discontinuous jump)"
            },
            {
                "Angle of repose",
                "tan(θ_max) = μs\n"
                "θ_max = arctan(μs)",
                "[θ] = rad",
                "The critical slope angle at which a body just begins to slide.\n\n"
                "For θ < θ_max: body remains at rest (static friction)\n"
                "For θ ≥ θ_max: body slides (kinetic friction)\n\n"
                "Practical use: measuring μs without force gauges — just tilt\n"
                "a surface until the object starts to slide and measure the angle."
            }
        },
        { "weight_normal", "inclined_plane", "newton_second" },
        ""
    });

    // =========================================================
    //  7. INCLINED PLANE
    // =========================================================
    topics.push_back({
        "inclined_plane",
        "Inclined Plane",
        "",
        "The inclined plane combines weight decomposition, normal force, "
        "and friction in the archetypal dynamics problem. "
        "It bridges Newton's laws and real-world motion on slopes.",
        {
            {
                "Force decomposition",
                "N     = m · g · cos(θ)\n"
                "W_∥  = m · g · sin(θ)    [downhill]\n"
                "fk    = μk · N = μk · m · g · cos(θ)",
                "[θ] = rad",
                "Choose axes along and perpendicular to the slope:\n"
                "  y-axis: ⊥ to slope → N - W_⊥ = 0 → N = m·g·cos θ\n"
                "  x-axis: along slope → ΣF = W_∥ - fk = m·a\n\n"
                "This is why choosing smart axes matters in dynamics:\n"
                "the problem reduces to 1D along the slope."
            },
            {
                "Acceleration down the slope",
                "a = g · (sin θ - μk · cos θ)     [sliding down]\n"
                "a = g · (sin θ + μk · cos θ)     [pushed up, decelerating]",
                "[a] = m/s²",
                "Frictionless (μk=0):  a = g·sin θ  (independent of mass!)\n"
                "With friction:        a = g·(sin θ - μk·cos θ)\n\n"
                "Condition to slide: tan θ > μk  (kinetic) or tan θ > μs (static)\n\n"
                "When pushed uphill:\n"
                "  Both gravity component AND friction oppose upward motion\n"
                "  → deceleration is stronger going up than acceleration going down."
            },
            {
                "Useful derived quantities",
                "v at bottom:  v = sqrt(2·a·L)\n"
                "Time to slide: t = sqrt(2·L/a)\n"
                "Angle of repose: θ_max = arctan(μs)",
                "[v]=m/s, [t]=s, [L]=m",
                "Starting from rest at top of slope length L:\n"
                "  v² = 2·a·L  (from v² = v₀² + 2·a·Δx)\n"
                "  t  = sqrt(2L/a)  (from L = ½·a·t²)\n\n"
                "Note: all quantities are independent of mass m\n"
                "(mass cancels in F_net = m·a when only gravity and friction act)."
            }
        },
        { "weight_normal", "friction", "newton_second" },
        "demos/InclinedPlane/inclined_plane_demo"
    });

    // =========================================================
    //  8. HOOKE'S LAW & SPRINGS
    // =========================================================
    topics.push_back({
        "spring_hooke",
        "Hooke's Law & Springs",
        "",
        "Elastic forces follow Hooke's Law: F = -k·x. "
        "The spring always pushes/pulls toward equilibrium. "
        "This restoring force is the origin of oscillatory motion.",
        {
            {
                "Hooke's Law",
                "F = -k · x",
                "[k] = N/m",
                "k = spring constant (stiffness): larger k → stiffer spring\n"
                "x = displacement from natural/equilibrium length\n"
                "F = restoring force (always opposes displacement)\n\n"
                "x > 0 (stretched): F < 0 (pulls back)\n"
                "x < 0 (compressed): F > 0 (pushes forward)\n\n"
                "Valid only within the elastic limit (Hooke's regime).\n"
                "Beyond it, the material deforms plastically."
            },
            {
                "Elastic potential energy",
                "Ep = ½ · k · x²",
                "[Ep] = J",
                "Always non-negative (parabola in x).\n"
                "Minimum (zero) at equilibrium x=0.\n"
                "Maximum at maximum displacement (amplitude A).\n\n"
                "From Ep = ∫₀ˣ k·x dx = ½·k·x²\n\n"
                "Energy conservation in spring-mass system:\n"
                "  E_total = ½·m·v² + ½·k·x² = ½·k·A² = const\n"
                "  At x=0: all KE (v = v_max = A·ω₀)\n"
                "  At x=A: all PE (v = 0)"
            },
            {
                "Springs in series and parallel",
                "Series:   1/k_eq = 1/k₁ + 1/k₂\n"
                "Parallel: k_eq   = k₁  + k₂",
                "[k] = N/m",
                "Series: same force through each spring → elongations add\n"
                "  k_eq = k₁·k₂/(k₁+k₂)   (always < both k₁, k₂)\n\n"
                "Parallel: same elongation, forces add\n"
                "  k_eq = k₁+k₂   (always > both k₁, k₂)\n\n"
                "Analogy with resistors: springs in series ↔ resistors in parallel\n"
                "(and vice versa) — same mathematical structure."
            }
        },
        { "newton_second", "shm_intro", "work_energy" },
        "demos/SpringOscillator/spring_oscillator_demo"
    });

    // =========================================================
    //  9. WORK & KINETIC ENERGY
    // =========================================================
    topics.push_back({
        "work_energy",
        "Work & Kinetic Energy",
        "",
        "Work is the energy transferred by a force over a displacement. "
        "The work-energy theorem connects dynamics (forces) with energetics (energy): "
        "W_net = ΔEk. This is often the fastest path to solving dynamics problems.",
        {
            {
                "Work",
                "W = F · Δr = |F|·|Δr|·cos(α)\n"
                "W = ∫F·dr   (general)",
                "[W] = J = N·m",
                "α = angle between force and displacement vectors.\n\n"
                "W > 0: force and displacement in same direction (force does work ON body)\n"
                "W = 0: force perpendicular to displacement (e.g. normal force, centripetal)\n"
                "W < 0: force opposes displacement (e.g. friction, drag)\n\n"
                "Work is a scalar — not a vector."
            },
            {
                "Kinetic energy",
                "Ek = ½ · m · v²",
                "[Ek] = J",
                "Energy associated with motion.\n"
                "Always ≥ 0 (quadratic in v).\n\n"
                "Ek depends on the reference frame — different observers\n"
                "measure different speeds and thus different kinetic energies."
            },
            {
                "Work-Energy Theorem",
                "W_net = ΔEk = ½·m·vf² - ½·m·vi²",
                "[W] = J",
                "The net work done on a body equals its change in kinetic energy.\n\n"
                "Proof: W = ∫F·dr = ∫m·a·v dt = m·∫v dv = ½m(vf²-vi²)\n\n"
                "Power:\n"
                "  P = dW/dt = F · v   [W = J/s]\n"
                "  Instantaneous power = dot product of force and velocity.\n\n"
                "Strategic advantage:\n"
                "  No need to know how forces vary over time — just need\n"
                "  initial and final speeds. Much faster than integrating F=ma."
            }
        },
        { "newton_second", "spring_hooke", "friction" },
        "demos/WorkEnergy/work_energy_demo"
    });

    // =========================================================
    //  10. SIMPLE HARMONIC MOTION (intro)
    // =========================================================
    topics.push_back({
        "shm_intro",
        "Simple Harmonic Motion (intro)",
        "",
        "When the net force is always proportional and opposite to displacement "
        "(like a spring: F = -k·x), the result is Simple Harmonic Motion. "
        "This is the most important type of oscillation in physics.",
        {
            {
                "Origin of SHM",
                "F = -k·x  →  m·ẍ = -k·x\n"
                "Solution: x(t) = A·cos(ω₀·t + φ₀)",
                "—",
                "Any system with a linear restoring force oscillates as SHM.\n"
                "The ODE m·ẍ + k·x = 0 has the solution:\n"
                "  x(t) = A·cos(ω₀t + φ₀)\n\n"
                "where:\n"
                "  A  = amplitude (max displacement)    [m]\n"
                "  ω₀ = angular frequency = sqrt(k/m)   [rad/s]\n"
                "  φ₀ = initial phase                   [rad]"
            },
            {
                "Key quantities",
                "ω₀ = sqrt(k/m)\n"
                "T  = 2π/ω₀ = 2π·sqrt(m/k)\n"
                "f  = 1/T = (1/2π)·sqrt(k/m)",
                "[ω₀]=rad/s, [T]=s, [f]=Hz",
                "Isochronism: T is INDEPENDENT of amplitude A.\n"
                "  Doubling the amplitude doesn't change the period.\n"
                "  (Valid while Hooke's law holds)\n\n"
                "Increasing k (stiffer spring) → higher ω₀ → shorter T\n"
                "Increasing m (heavier body) → lower ω₀ → longer T"
            },
            {
                "Velocity and acceleration in SHM",
                "x(t) = A·cos(ω₀t + φ₀)\n"
                "v(t) = -A·ω₀·sin(ω₀t + φ₀)\n"
                "a(t) = -A·ω₀²·cos(ω₀t + φ₀) = -ω₀²·x(t)",
                "[x]=m, [v]=m/s, [a]=m/s²",
                "Note: a(t) = -ω₀²·x(t)  — acceleration is always proportional\n"
                "to and opposite to displacement. This is the defining property of SHM.\n\n"
                "Extremes:\n"
                "  At x = ±A: v = 0, |a| = A·ω₀² (max)\n"
                "  At x = 0:  |v| = A·ω₀ (max), a = 0\n\n"
                "Energy:\n"
                "  E = ½·k·A² = ½·m·(A·ω₀)² = const"
            }
        },
        { "spring_hooke", "work_energy", "newton_second" },
        "demos/SpringOscillator/spring_oscillator_demo"
    });

    return topics;
}

} // namespace majorana::handbook