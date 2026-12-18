#pragma once
#include "Guide.hpp"
namespace majorana::study {
inline constexpr Guide relativity{
    "relativity_demo",
    "Inertial frames",
    {{"beta", "Signed velocity divided by c", "unitless"},
     {"gamma", "Lorentz factor", "unitless"},
     {"tau", "Clock's proper time", "ns"},
     {"L0", "Rod length at rest", "m"},
     {"K", "Kinetic energy", "MeV"}},
    "gamma = 1 / sqrt(1 - beta²)",
    "In the laboratory a rod moves at fixed velocity. Its endpoints must be recorded at the same "
    "lab time. A clock on the rod measures less elapsed time than synchronized clocks along its "
    "path.",
    "Set beta to 0.80. Compare rod length and elapsed time with their rest values. Reverse "
    "velocity and check which quantities change sign. M changes the particle mass for the energy "
    "calculation."};

inline constexpr Guide duality{
    "duality_demo",
    "Quanta of light and matter",
    {{"K", "Electron beam energy", "eV"},
     {"d", "Slit separation", "nm"},
     {"lambda", "Matter wavelength", "pm"},
     {"phi", "Work function", "eV"},
     {"Kmax", "Peak emitted energy", "eV"}},
    "lambda = h / p      Kmax = hc / lambda - phi",
    "Each dot is an electron detection. A histogram of many draws approaches the predicted "
    "distribution. In photoelectric mode lambda instead denotes a photon wavelength in nm.",
    "S switches between coherent paths and fully recorded paths. Compare the histograms. Press M "
    "for photons and increase wavelength until the photon cannot free an electron."};

inline constexpr Guide schrodinger{
    "schrodinger_demo",
    "Infinite quantum well",
    {{"L", "Well width", "nm"},
     {"n", "Lower mode number", "integer"},
     {"w", "Upper mode probability", "unitless"},
     {"phi", "Initial relative phase", "radians"},
     {"N", "Grid intervals", "integer"}},
    "En = n² h² / (8 m L²)",
    "One electron occupies a coherent mixture of two adjacent energy eigenstates. The exact "
    "solution and a finite-difference evolution start from identical samples. The numerical method "
    "preserves probability but can shift phase.",
    "W cycles the upper weight. A changes the initial phase. With equal weights compare peaks "
    "after one beat. G refines the grid and time step. Each parameter change prepares a fresh "
    "electron."};
} // namespace majorana::study
