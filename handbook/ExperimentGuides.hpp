#pragma once
#include "Guide.hpp"

namespace majorana::study {
inline constexpr Guide young{
    "young_demo",
    "Young's double slit",
    {{"λ", "Wavelength in air", "nm"},
     {"d", "Slit centre separation", "µm"},
     {"a", "Width of each aperture", "µm"},
     {"L", "Distance to the screen", "m"},
     {"φ", "Phase added at slit 2", "degrees"}},
    "I(0) / Iref = (1 + cos φ) / 2     for two coherent slits",
    "The screen keeps a fixed brightness scale. One slit alone gives 25% at the centre. "
    "Two independent slits give 50%. Coherent waves can reinforce or cancel.",
    "Press 1 and 2 to operate the shutters. Open both, then press F four times to invert "
    "one wave. Switch coherence with C and watch the central minimum fill in."};

inline constexpr Guide foucault{
    "foucault_demo",
    "Foucault's pendulum",
    {{"φ", "Latitude, north positive", "degrees"},
     {"L", "Suspension length", "m"},
     {"A", "Initial eastward offset", "m"},
     {"T", "Local swing period", "s"},
     {"Ωp", "Precession viewed from above", "degrees / h"}},
    "Ωp = −ΩEarth sin φ      T ≈ 2π √(L/g)",
    "In the northern hemisphere the swing axis turns clockwise relative to the floor. "
    "The gold endpoint marks its orientation. Each faint line records an earlier axis.",
    "Press T to see individual swings. Return to the hourly view and use F2 to compare "
    "Paris, the equator and the southern hemisphere. Vary length at fixed latitude."};

inline constexpr Guide rutherford{
    "rutherford_demo",
    "Rutherford scattering",
    {{"b", "Signed impact parameter", "fm"},
     {"E", "Incident kinetic energy", "MeV"},
     {"Z", "Proton number of target", "integer"},
     {"θ", "Signed deflection at infinity", "degrees"},
     {"rmin", "Distance of closest approach", "fm"}},
    "|θ| = 2 atan2(k Z e² / E, |b|)",
    "One alpha particle approaches a heavy, fixed nucleus. The dotted lines show "
    "the asymptotes. Follow the exchange between kinetic and electric potential energy.",
    "Set b to zero with the second preset. Step through the turning point. Then increase "
    "b and compare targets with Z. A higher nuclear charge bends the same beam more."};

inline constexpr Guide sternGerlach{
    "stern_gerlach_demo",
    "Stern–Gerlach analysers",
    {{"θ", "Angle from +z to analyser n", "degrees"},
     {"p", "Probability of +n from +z", "fraction"},
     {"N", "Prepared atoms", "count"},
     {"N+", "Final +z detections", "count"},
     {"N−", "Final −z detections", "count"}},
    "p = cos²(θ/2)      P(−z) = 2p(1 − p) with both paths",
    "A prepared +z beam encounters a tilted analyser and then a z measurement. "
    "The bars count outcomes per prepared atom. White ticks show predicted fractions.",
    "At 90° use M to pass both measured paths, keep just one or bypass the middle "
    "analyser. Compare the final counts. Press C to start a new sample."};
} // namespace majorana::study
