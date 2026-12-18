#pragma once
#include "../Topic.hpp"

namespace majorana::handbook {
inline Chapter experimentsChapter() {
    return {
        "Extra — Famous experiments",
        {{"young",
          "Young's double slit",
          "Y",
          "Can opening a second slit make a bright spot dark? Thomas Young used light from "
          "a common source to demonstrate interference. This modern version uses two equal "
          "rectangular apertures, shutters and a phase shifter. The screen keeps the same "
          "intensity reference as you change which paths are open.",
          {{"From paths to phase", "δ = 2π d sin θ / λ + φ,    θ = atan(y/L)", "radians",
            "Project the separation d onto the ray towards screen coordinate y. Each wavelength "
            "of extra path adds one full turn to the relative phase. Positive φ advances the "
            "second phasor in this convention. A half turn interchanges constructive and "
            "destructive interference."},
           {"Opening the shutters", "I/Iref = sinc²(β) [s₁ + s₂ + 2s₁s₂ cos δ] / 4",
            "relative intensity, β = π a sin θ / λ",
            "Each shutter transmits amplitude s = 0 or 1. Square the modulus of "
            "s₁ + s₂ exp(iδ). The reference has two unit amplitudes adding in phase on axis, "
            "so divide by four. A uniformly lit width a contributes sinc β = sin β / β with "
            "value one at zero. The scalar far field requires L much larger than (d + a)²/λ."},
           {"Losing coherence", "⟨I⟩/Iref = sinc²(β) (s₁ + s₂) / 4", "relative intensity",
            "Independent phases sample a full cycle during an exposure. The average cosine "
            "vanishes. Compare this with closing one slit, which removes one intensity as "
            "well as the interference term. At small angles the fringe pitch is λL/d."}},
          {"interference", "matter_waves", "stern_gerlach"},
          "demos/Labs/young_demo",
          "With λ = 500 nm, d = 50 µm and L = 1 m the central pitch is about 10 mm. At y = 0 "
          "one open slit gives 0.25. Two coherent slits give 1 at φ = 0 and zero at φ = π. "
          "Two mutually incoherent slits give 0.50 regardless of the added phase.",
          "T. Young, Experiments and Calculations Relative to Physical Optics, Phil. Trans. "
          "R. Soc. Lond. 94, 1–16 (1804). OpenStax, University Physics Vol. 3, §§3.1–3.3 and 4.3."},
         {"foucault",
          "Foucault's pendulum",
          "F",
          "In 1851 Léon Foucault demonstrated Earth's rotation with a long pendulum in Paris. "
          "An observer on the floor sees the line of swing turn over many hours. The lab separates "
          "the fast motion of the bob from the slow drift of the axis. Looking down, east is "
          "right and north is up.",
          {{"Horizontal motion", "x″ = −ω₀²x + 2f y′,    y″ = −ω₀²y − 2f x′", "m/s²",
            "For a small angle the restoring acceleration is −g/L times the horizontal offset, "
            "so ω₀² = g/L. Project the Coriolis term −2Ω × v onto the floor. Only the vertical "
            "rotation component f = Ω sin φ contributes for horizontal velocity. Take g as local "
            "effective gravity and neglect drag, anisotropy and finite-amplitude effects."},
           {"Separating the rotations", "x + iy = A exp(−ift) [cos(σt) + i(f/σ) sin(σt)]", "m",
            "Set x + iy = exp(−ift) u. The equations reduce to u″ + σ²u = 0 with σ² = ω₀² + f². "
            "Release from rest at x = A, y = 0. The transverse term sets u′(0) = ifA and cancels "
            "the initial velocity due to the rotating factor."},
           {"Drift on the floor", "Ωp = −Ω sin φ,    Tturn = 2π / |Ωp|", "rad/s, s",
            "At successive extrema the bracket is alternately +1 and −1. The axis turns by "
            "−ft relative to its starting direction. A full 360° turn takes one sidereal day "
            "at either pole. At the equator there is no drift and no finite turn period."}},
          {"shm_intro", "uniform_circular_motion", "gravity"},
          "demos/Labs/foucault_demo",
          "For a 67 m suspension, g = 9.81 m/s² and latitude 48.86° N, each swing takes "
          "16.42 s. The marked direction turns clockwise by 11.33° per hour, completing a full "
          "turn in about 31.78 h. Reversing latitude reverses the drift.",
          "L. Foucault, Démonstration physique du mouvement de rotation de la Terre au moyen "
          "du pendule, Comptes rendus 32, 135–138 (1851). J. R. Taylor, Classical Mechanics, ch. "
          "9."},
         {"rutherford",
          "Rutherford's gold foil",
          "α",
          "In 1909 Hans Geiger and Ernest Marsden observed a small fraction of alpha particles "
          "scattered backwards by thin metal foils. Rutherford explained large deflections by a "
          "concentrated positive charge. Follow one encounter with a stationary point nucleus. "
          "The model neglects recoil, electron screening, energy loss and multiple scattering.",
          {{"Turning radius", "a = k Z e²/E,    rmin = a + √(a² + b²)", "m",
            "A particle of charge +2e approaches at speed v with E = mv²/2 and angular momentum "
            "magnitude mv|b|. At closest approach the velocity is tangential. Dividing the "
            "energy balance by E gives 1 = b²/rmin² + 2a/rmin. Take the positive root."},
           {"Scattering angle", "|θ| = 2 atan2(a, |b|)", "radians",
            "The repulsive inverse-square orbit is a hyperbola. Its transverse semi-axis is "
            "|b| and its real semi-axis is a. The angle between the incoming and outgoing "
            "velocities is twice the complement of the asymptote angle atan(|b|/a). A head-on "
            "approach reverses direction. The sign of b selects the side of deflection."},
           {"Why large angles are rare", "dσ/dΩ = a² / [4 sin⁴(θ/2)]", "m²/sr",
            "For a uniform beam, an annulus 2π|b db| scatters into solid angle 2π sin θ |dθ| "
            "for 0 < θ < π. Substitute |b| = a cot(θ/2) and differentiate. This distribution "
            "describes independent encounters. Atomic screening limits the forward divergence."}},
          {"electrostatics", "linear_momentum", "work_energy"},
          "demos/Labs/rutherford_demo",
          "For a 5 MeV alpha particle and gold (Z = 79), a = 22.75 fm. At b = 30 fm the "
          "closest approach is 60.40 fm and the asymptotic deflection is 74.35°. At b = 0 "
          "all kinetic energy becomes potential energy at 45.50 fm. One fm is 10⁻¹⁵ m.",
          "H. Geiger and E. Marsden, Proc. R. Soc. A 82, 495–500 (1909). E. Rutherford, "
          "Philosophical Magazine 21, 669–688 (1911), doi:10.1080/14786440508637080."},
         {"stern_gerlach",
          "Stern–Gerlach spin filters",
          "S",
          "In 1922 Otto Stern and Walther Gerlach sent neutral silver atoms through an "
          "inhomogeneous magnetic field. The beam separated into two groups. Here an ideal "
          "spin-½ extension prepares +z, measures along a tilted axis n, then measures z again. "
          "Do the results change if you keep both measured paths?",
          {{"Separating projections", "Fz ≈ μz ∂Bz/∂z,    Sz = ±ℏ/2", "N, J s",
            "The interaction energy is −μ · B. Its negative gradient gives a force. Near an "
            "axis where the field points along z, opposite moment projections feel opposite "
            "forces. The diagram labels spin outcomes. It omits detailed magnet geometry, "
            "orbital dynamics and hyperfine structure."},
           {"A tilted analyser", "p = P(+n | +z) = cos²(θ/2),    q = 1 − p", "probability",
            "For n in the xz plane the normalized +n state has components cos(θ/2) and "
            "sin(θ/2) in the z basis. The Born rule squares the overlap with +z. A second "
            "measurement along the same axis repeats its first result."},
           {"Keeping the record", "P(+z) = p² + q²,    P(−z) = 2pq", "per prepared atom",
            "After a +n result the final +z probability is p. After −n it is q. Multiply by "
            "the corresponding path probability and add because the paths are distinguished. "
            "A filter discards one branch. Bypassing the intermediate measurement preserves +z."}},
          {"magnetostatics", "superposition", "young"},
          "demos/Labs/stern_gerlach_demo",
          "Prepare 1,000 atoms. At θ = 90° expect about 500 in each final channel. Passing "
          "only +n gives about 250 in each and blocks about 500. With the middle analyser "
          "removed, all 1,000 reach +z. Counts fluctuate between samples.",
          "W. Gerlach and O. Stern, Zeitschrift für Physik 9, 349–352 (1922). J. J. Sakurai "
          "and J. Napolitano, Modern Quantum Mechanics, 3rd ed., §1.1."}},
        true};
}
} // namespace majorana::handbook
