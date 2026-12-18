#pragma once
// =============================================================
//  MajoranaLab :: handbook/chapters/dynamics.hpp
//
//  Chapter II — Dynamics: Forces and Newton's Laws
// =============================================================

#include "../Topic.hpp"
#include <vector>

namespace majorana::handbook {

inline std::vector<Topic> dynamicsTopics() {
    std::vector<Topic> topics;
    constexpr auto track = "demos/WorkEnergy/work_energy_demo";
    constexpr auto cradle = "demos/NewtonsCradle/newtons_cradle_demo";
    constexpr auto ramp = "demos/InclinedPlane/inclined_plane_demo";
    constexpr auto oscillator = "demos/SpringOscillator/spring_oscillator_demo";

    // ── Inertial frames, forces and systems ───────────────────
    topics.push_back({
        "newton_first",
        "Newton's First Law — Inertia",
        "I",
        "An inertial frame is one in which every free particle moves at constant velocity. "
        "Newton's first law asserts that such frames exist. For short laboratory experiments "
        "the ground is often a useful approximation. On a rotating platform, even a free "
        "particle can trace a curved path relative to the observer.",
        {
            {
                "Translational equilibrium",
                "ΣF = 0  ⇒  v = constant,   r = r₀ + vt",
                "F in N, v in m/s, r in m",
                "For a particle subject to balanced forces, acceleration vanishes. Integrate "
                "twice to get the straight trajectory, including rest as v = 0. For an extended "
                "body this predicts center-of-mass motion. Rotation requires a separate torque balance."
            },
            {
                "Comparing two inertial observers",
                "r′ = r − ut,   v′ = v − u,   a′ = a",
                "m, m/s and m/s²",
                "Let parallel axes coincide at t = 0 and move the second origin at constant "
                "velocity u. Differentiate the relative position twice. The common acceleration "
                "explains why both observers agree on whether a force is needed. This Galilean "
                "transformation assumes a common time and speeds small compared with light."
            },
            {
                "Inertial mass",
                "m₁/m₂ = |a₂|/|a₁|",
                "dimensionless",
                "Compare the response of two particles to the same nonzero net force using "
                "the second law. The less responsive particle has the greater inertial mass. "
                "Its weight also depends on the local gravitational field."
            }
        },
        {"velocity_acceleration_2d", "newton_second", "weight_normal"},
        track,
        "Disable friction and the spring. Give a 2 kg cart an impulse of 6 N·s from rest "
        "and remove the drive. It coasts at 3 m/s, covering 12 m in 4 s. An observer "
        "moving alongside at 3 m/s records zero displacement over the same interval.",
        "OpenStax, University Physics Volume 1, §§4.5 and 5.2–5.3."
    });

    topics.push_back({
        "newton_second",
        "Newton's Second Law — Force and Acceleration",
        "II",
        "Choose a particle or a fixed collection of particles, specify an inertial frame "
        "and draw only the forces that outside bodies exert on that system. The resultant "
        "determines how momentum changes. Velocity and force can point in different directions.",
        {
            {
                "Momentum balance",
                "ΣF_ext = dP/dt = M a_cm",
                "N = kg·m/s²",
                "For constant total mass M, sum particle momenta to obtain P = M v_cm. "
                "Differentiate and cancel internal action–reaction pairs. For a rocket losing "
                "fuel, account for momentum flowing out with the exhaust before applying a "
                "balance to the rocket alone."
            },
            {
                "Constructing a free-body diagram",
                "ax = ΣFx/m,   ay = ΣFy/m",
                "m/s²",
                "Resolve each force along fixed perpendicular axes. Sum the signed components "
                "and divide by the positive mass. One newton is the net force that gives "
                "1 kg an acceleration of 1 m/s². Forces may depend on the position or velocity."
            },
            {
                "A turn at constant speed",
                "ΣF_inward = m |v|²/R",
                "N",
                "Project the vector equation onto the instantaneous inward normal of a circle. "
                "The term centripetal describes the required resultant. Count each physical "
                "force once, including any component of gravity or contact force along that normal."
            }
        },
        {"newton_first", "newton_third", "linear_momentum", "uniform_circular_motion"},
        track,
        "On a frictionless level track a 10 N drive accelerates a 2 kg cart at 5 m/s². "
        "For a 10 kg cart the same drive gives 1 m/s². Remove the drive and both keep "
        "their acquired velocities. Compare the net force and the velocity change in the same time interval.",
        "OpenStax, University Physics Volume 1, §§5.3, 5.7, 6.3 and 9.6–9.7."
    });

    topics.push_back({
        "newton_third",
        "Newton's Third Law — Action and Reaction",
        "III",
        "Two colliding balls press on each other. Each force belongs on the diagram of "
        "the body receiving it. In this Newtonian contact model the pair acts simultaneously "
        "and the two forces have equal magnitudes and opposite directions.",
        {
            {
                "Identify the interaction",
                "F(A on B) = −F(B on A)",
                "N",
                "Exchange the names of the bodies while keeping the interaction the same. "
                "A book pushes down on a table and the table pushes up on the book. The "
                "book's weight is a separate interaction with Earth. Its partner is the "
                "book's gravitational attraction on Earth."
            },
            {
                "Separate accelerations",
                "mA aA = −mB aB",
                "N",
                "When the pair provides the only forces, apply the second law separately. "
                "The lighter partner has the larger acceleration. Walking and rocket propulsion "
                "also transfer momentum to a partner, the ground or the ejected gas."
            },
            {
                "Combine the bodies",
                "d(pA + pB)/dt = ΣF_ext",
                "N",
                "Add the two momentum equations. Internal forces cancel in the sum. During "
                "a short collision, external impulses along the impact axis can often be "
                "neglected. For electromagnetic systems, the fields themselves may also "
                "carry momentum."
            }
        },
        {"newton_second", "weight_normal", "linear_momentum", "collisions"},
        cradle,
        "Two carts of masses 1 kg and 3 kg repel each other with 6 N on a frictionless "
        "track. Their accelerations are +6 m/s² and −2 m/s². The center-of-mass acceleration "
        "is (1 × 6 − 3 × 2)/4 = 0 m/s². In the cradle, compare opposite momentum changes at contact.",
        "OpenStax, University Physics Volume 1, §§5.5 and 9.3."
    });

    topics.push_back({
        "linear_momentum",
        "Linear Momentum and Impulse",
        "p",
        "The momentum p of a particle is its mass times its velocity. Its sign along a chosen "
        "axis matters. An impulse describes the cumulative effect of force during a finite "
        "time interval, even when the peak force during impact is hard to measure.",
        {
            {
                "Momentum and center of mass",
                "p = mv,   P = Σpᵢ = M v_cm",
                "kg·m/s",
                "For fixed masses the center of mass is the weighted mean r_cm = Σmᵢrᵢ/M. "
                "Differentiate in time. Particles with opposite momenta can give zero total "
                "momentum while each has positive kinetic energy."
            },
            {
                "Impulse–momentum theorem",
                "J = ∫ ΣF_ext dt = P_final − P_initial",
                "N·s = kg·m/s",
                "Integrate dP/dt over the interaction. Each impulse component is the signed "
                "area under the corresponding force–time graph. The product F Δt gives "
                "the exact impulse for constant force or the time-averaged force."
            },
            {
                "An isolated direction",
                "Σmᵢ vᵢx(final) = Σmᵢ vᵢx(initial)",
                "kg·m/s",
                "If the total external impulse projected on x vanishes, this component of "
                "momentum has the same value at both endpoints. In a cradle near its lowest "
                "point this is a useful impact approximation. Tension can change horizontal "
                "momentum over a full swing."
            }
        },
        {"newton_second", "newton_third", "collisions", "work_energy"},
        cradle,
        "A 75 kg passenger slows from 20 m/s to rest. The impulse is −1500 N·s. "
        "Extending the stopping time from 0.05 s to 0.15 s reduces the magnitude of the "
        "mean force from 30 kN to 10 kN. The peak depends on the shape of the force pulse.",
        "OpenStax, University Physics Volume 1, §§9.1–9.3 and 9.6."
    });

    topics.push_back({
        "collisions",
        "Collisions and Newton's Cradle",
        "e",
        "Model two smooth balls during a brief central impact. Let u₁ > u₂ be the incoming "
        "velocities and v₁, v₂ the outgoing velocities along the line of centers. Neglect "
        "external impulse along this line. Gravity and the supporting strings govern the "
        "swings between contacts.",
        {
            {
                "Approach and separation",
                "e = (v₂ − v₁)/(u₁ − u₂)",
                "dimensionless",
                "The coefficient of restitution compares relative speeds after and before "
                "impact. In a passive collision 0 ≤ e ≤ 1. For e = 0 the balls leave with "
                "the same normal velocity. The elastic limit e = 1 reverses relative velocity."
            },
            {
                "Impulse on the second ball",
                "J = (1 + e) μ (u₁ − u₂),   μ = m₁m₂/(m₁ + m₂)",
                "J in N·s, reduced mass μ in kg",
                "The contact impulse gives v₁ = u₁ − J/m₁ and v₂ = u₂ + J/m₂. Substitute "
                "in the restitution law and solve for J. Equal masses in an elastic collision "
                "exchange velocities. A chain of successive pair impacts approximates a "
                "cradle, where real contacts can overlap in time."
            },
            {
                "Kinetic energy converted into internal energy",
                "K_before − K_after = ½μ(1 − e²)(u₁ − u₂)²",
                "J",
                "Split kinetic energy into center-of-mass translation and relative motion. "
                "The first part is unchanged. The second scales by e². Lost mechanical energy "
                "can appear as vibration, heat and sound, with total energy conserved."
            },
            {
                "Speed just before the first impact",
                "u = √(2gL(1 − cos θ₀))",
                "m/s",
                "A ball released from rest at angle θ₀ from the downward vertical falls by "
                "L(1 − cos θ₀) for pendulum length L. Equate mgh to mu²/2, assuming negligible "
                "drag and a taut, inextensible suspension. No small-angle approximation is needed."
            }
        },
        {"linear_momentum", "newton_third", "work_energy", "shm_intro"},
        cradle,
        "For two 1 kg balls approaching at 2 m/s and 0 m/s with e = 0.8, the impulse "
        "is 1.80 N·s. The outgoing velocities are 0.20 and 1.80 m/s. Total momentum stays "
        "at 2 kg·m/s while kinetic energy falls from 2.00 to 1.64 J.",
        "OpenStax, University Physics Volume 1, §§9.3–9.4 and 15.4. "
        "J. R. Taylor, Classical Mechanics, ch. 8."
    });

    topics.push_back({
        "weight_normal", "Weight and the normal reaction", "N",
        "Weight is the gravitational force on a body. The normal force is exerted by a surface "
        "in contact with it. Both act on the body. Their reaction partners act on the attracting "
        "mass and the supporting surface respectively. A scale measures the contact force.",
        {{"Local weight", "W = m g", "N",
          "At altitude h above a spherical nonrotating planet, g = GM/(R + h)². If h and the "
          "extent of the experiment are small compared with R, g is nearly constant and vertical."},
         {"Apparent weight", "N = m(g + a_y)", "N",
          "Take upward as positive in an inertial frame. For an elevator passenger with no other "
          "vertical forces, N − mg = m a_y. At a_y = −g the passenger loses support. A floor "
          "cannot supply a negative normal force."},
         {"Contact on a slope", "N = mg cos θ", "N",
          "Resolve weight perpendicular to a fixed straight incline of angle θ. Contact enforces "
          "zero normal acceleration. Curvature or additional applied forces change this balance."}},
        {"newton_second", "newton_third", "inclined_plane", "gravity"}, ramp,
        "A 5 kg package on a 30° ramp has weight 49.05 N but presses on the surface with only "
        "42.48 N. Increase the angle toward 90° and watch the normal component approach zero.",
        "OpenStax, University Physics Volume 1, §§5.4, 5.6 and 6.1."});

    topics.push_back({
        "friction", "Static and kinetic friction", "μ",
        "Dry friction is an empirical model for tangential contact. The coefficients describe a "
        "pair of surfaces and their condition. Treating them as constants ignores temperature, "
        "wear and speed dependence. Decide whether sticking is possible before assuming sliding.",
        {{"Static range", "|f_s| ≤ μ_s N", "N",
          "Set relative acceleration to zero and solve the force balance for the required friction. "
          "If it lies within this bound, contact can stick. The limiting value only applies at "
          "impending slip."},
         {"Kinetic force", "f_k = −μ_k N sign(v_rel)", "N",
          "With one tangential coordinate the sign opposes sliding relative to the other surface. "
          "For a stationary surface the power is −μ_k N |v|. Recheck sticking when v reaches zero."},
         {"Angle of repose", "θ_max = arctan μ_s", "rad",
          "At the threshold mg sin θ = μ_s mg cos θ. The ratio removes the dependence on mass "
          "and gravity for a rigid block on a plane without additional forces."}},
        {"weight_normal", "inclined_plane", "work_energy"}, ramp,
        "Take μ_s = 0.50 and μ_k = 0.30. At 25° the ratio tan θ = 0.466 allows sticking. At "
        "30° the same block slips and accelerates at 9.81(0.5 − 0.30 × 0.866) = 2.36 m/s².",
        "OpenStax, University Physics Volume 1, §6.2. J. R. Taylor, Classical Mechanics, ch. 1."});

    topics.push_back({
        "inclined_plane", "Motion on an inclined plane", "θ",
        "Take x along a straight fixed ramp, positive downhill. Release a point mass from rest at "
        "the top. Ignore air drag and rotation. The laboratory ends the trajectory at the foot "
        "of the ramp, before any impact with the floor.",
        {{"Resolve the weight", "W_parallel = mg sin θ,   N = mg cos θ", "N",
          "Rotating the axes through θ places the vertical at angle θ to the inward normal. "
          "The support force does no work along this straight path."},
         {"Sliding acceleration", "a = g (sin θ − μ_k cos θ)", "m/s²",
          "Subtract kinetic friction from the downhill component and divide by m. For a block "
          "already sliding uphill the friction term changes to a plus sign until it stops."},
         {"Travel over length L", "v_f = √(2aL),   t_f = √(2L/a)", "m/s, s",
          "For a release from rest above the static threshold with a positive, integrate twice to "
          "obtain x = at²/2. Alternatively use the loss of gravitational potential minus μ_k NL."}},
        {"uniformly_accelerated_motion", "friction", "work_energy"}, ramp,
        "A frictionless 10 m ramp at 30° drops 5 m. From rest, a = 4.905 m/s², t = 2.02 s "
        "and v = 9.90 m/s. Free fall through 5 m gives the same speed in half the time.",
        "OpenStax, University Physics Volume 1, §§6.1–6.2 and 8.3."});

    topics.push_back({
        "spring_hooke", "Elastic response and Hooke’s law", "k",
        "Measure displacement x from equilibrium. Around a stable minimum, a smooth potential "
        "has zero slope and positive curvature k. Keeping its quadratic term gives an ideal "
        "linear spring. Large deflections, hysteresis and permanent deformation require other models.",
        {{"Restoring force", "F = −kx", "N, with k in N/m",
          "Expand U about equilibrium. The leading nonconstant term is kx²/2. Taking −dU/dx "
          "gives a force directed back toward the minimum on either side."},
         {"Elastic energy", "U(x) − U(0) = kx²/2", "J",
          "Integrate the force required to extend the spring quasistatically. For a vertical "
          "spring, gravity shifts the static extension to mg/k but leaves the local curvature k."},
         {"Combining massless springs", "1/k_s = 1/k₁ + 1/k₂,   k_p = k₁ + k₂", "N/m for k",
          "Series springs carry equal forces, so their extensions add. Parallel springs have "
          "equal extension, so their forces add."}},
        {"newton_second", "work_energy", "shm_intro"}, oscillator,
        "Two 20 N/m springs provide 10 N/m in series or 40 N/m in parallel. At x = 0.10 m "
        "the parallel pair stores 0.20 J, four times the energy of the series pair.",
        "OpenStax, University Physics Volume 1, §§7.1, 8.1 and 15.1."});

    topics.push_back({
        "work_energy", "Work, energy and instantaneous power", "W",
        "Follow the displacement of a particle of constant mass in an inertial frame. Work is "
        "signed energy transfer along a path. Choosing the system boundary determines whether "
        "an interaction is counted as external work or stored potential energy.",
        {{"Work along a path", "W = ∫ F · dr", "J = N m",
          "Partition the path into short displacements and sum the force projections times "
          "distance. For a constant force over a straight segment this reduces to F d cos θ."},
         {"Work–energy theorem", "W_net = ΔK = m(v_f² − v_i²)/2", "J",
          "Dot m dv/dt = ΣF with v dt. Since v · dv = d(v²)/2, integration gives the kinetic "
          "energy change. For an instantaneous impulse J in one dimension use ΔK = J(v_i + v_f)/2."},
         {"Mechanical energy", "Δ(K + U) = W_nonconservative", "J",
          "For a spring ∫−kx dx = −ΔU. Move this contribution to the left. The track uses "
          "the same coefficient for static and sliding friction and splits the path at reversals."},
         {"Power", "P = dW/dt = F · v", "W = J/s",
          "Differentiate the path integral with respect to time. A braking force has negative "
          "power. A finite force acting at instantaneous rest has zero instantaneous power."}},
        {"linear_momentum", "friction", "spring_hooke", "ideal_gas"}, track,
        "Pull a 5 kg sled with 40 N over 3 m from rest, with μ = 0.20 and no spring. Friction "
        "removes 29.42 J. The remaining 90.58 J gives 6.02 m/s. At that speed the net power is "
        "about 182 W. Compare W_net with ΔK while coasting to a stop.",
        "OpenStax, University Physics Volume 1, §§7.1–7.4 and 8.2."});

    topics.push_back({
        "shm_intro", "Simple harmonic motion and phase space", "ω",
        "For one mass and a linear spring without drag, acceleration is proportional to the "
        "negative displacement. Phase specifies where the system is in a cycle. Two initial "
        "conditions fix both the amplitude and phase of the motion.",
        {{"Normal frequency", "ω₀ = √(k/m),   T = 2π/ω₀,   f = 1/T", "rad/s, s, Hz",
          "Substitute x = A cos(ωt + φ) into m x″ + kx = 0. Equating coefficients gives mω² = k. "
          "One cycle corresponds to an increase in phase of 2π."},
         {"Initial conditions", "x(t) = x₀ cos(ω₀t) + (v₀/ω₀) sin(ω₀t)", "m",
          "At t = 0 the cosine gives x₀. Differentiating gives v(0) = v₀. Thus A² = x₀² + "
          "(v₀/ω₀)², the peak speed is ω₀A and the peak acceleration is ω₀²A."},
         {"Phase ellipse", "x² + (v/ω₀)² = A²", "m²",
          "Multiply the equation of motion by v and integrate. Constant total energy kA²/2 "
          "defines an ellipse in the x,v plane. At equilibrium all energy is kinetic."}},
        {"spring_hooke", "uniform_circular_motion", "damped_oscillations", "foucault"}, oscillator,
        "With k = 16 N/m, m = 1 kg, A = 0.50 m and zero damping, T = 1.571 s and E = 2 J. "
        "At a quarter period after release from +A, x = 0 and v = −2 m/s.",
        "OpenStax, University Physics Volume 1, §§15.1–15.3."});

    topics.push_back({
        "damped_oscillations", "Viscous damping and critical response", "b",
        "A linear damper exerts −bv with b ≥ 0. The model describes a passive oscillator without "
        "external drive. In the lab a mass is released from x₀ with zero initial velocity. Vary b "
        "to explore the transition between oscillatory and nonoscillatory relaxation.",
        {{"Characteristic exponents", "s = −β ± √(β² − ω₀²),   β = b/(2m)", "1/s",
          "Insert exp(st) into m x″ + b x′ + kx = 0 and divide by m. Complex roots occur below "
          "b_c = 2√(mk). Above it the solution is a sum of two decaying exponentials."},
         {"Underdamped release", "x = x₀ exp(−βt) [cos(ωt) + β sin(ωt)/ω]", "m",
          "Here ω = √(ω₀² − β²). The sine term cancels the initial derivative of the decaying "
          "envelope. Taking β to zero recovers undamped harmonic motion."},
         {"Critical limit", "x = x₀ (1 + βt) exp(−βt)", "m",
          "As ω tends to zero, sin(ωt)/ω tends to t. The repeated root requires both exp(−βt) "
          "and t exp(−βt). A release from rest approaches equilibrium without crossing it."},
         {"Energy loss", "d(K + U)/dt = −b v²", "W",
          "Multiply the equation by v. Compare the exact displacement with the fourth-order "
          "Runge–Kutta trajectory. Numerical energy loss at b = 0 is an integration error."}},
        {"shm_intro", "numerical_motion", "work_energy"}, oscillator,
        "A 1 kg instrument with k = 16 N/m needs b = 8 N s/m for critical damping. At 0.5 s "
        "the displacement is 3 exp(−2) = 0.406 of its initial value. Compare all three presets.",
        "J. R. Taylor, Classical Mechanics, ch. 5. OpenStax, University Physics Volume 1, §15.5."});
    return topics;
}
} // namespace majorana::handbook
