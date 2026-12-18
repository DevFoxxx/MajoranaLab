#pragma once
#include "../Topic.hpp"

namespace majorana::handbook {
inline Chapter modernChapter() {
    const char* lab = "demos/Labs/relativity_demo";
    return {
        "Chapter VIII — Special relativity",
        {{"relativity",
          "Lorentz transformations and clocks",
          "S",
          "Two inertial frames use identical rulers and clocks synchronized by light within each "
          "frame. Their origins coincide at t = 0. Let S' move at signed velocity v along the "
          "laboratory x axis. A single event has different space and time coordinates in the two "
          "frames. The equality of the vacuum speed of light determines their transformation.",
          {{"A boost along x", "x' = γ (x - vt),  t' = γ (t - vx/c²)", "x in m, t in s",
            "Homogeneity makes the transformation linear. Set x' = A(x - vt). Imposing x' = ±ct' "
            "on both rays x = ±ct gives the time equation with the same A. Reversing v must invert "
            "the transformation, so A²(1 - v²/c²) = 1. Choose the positive root γ for |v| < c."},
           {"Clock comparison", "c² dτ² = c² dt² - dx²,  dτ = dt/γ", "squared interval in m²",
            "Expand c² dt'² - dx'². The cross terms cancel and γ²(1 - v²/c²) = 1 leaves the "
            "interval unchanged. For ticks of a clock at rest in S', dx = v dt and dt' is its "
            "proper time dτ. A photon has zero interval and no rest frame."},
           {"A moving rod", "L = L0 / γ", "m",
            "Measure the two endpoints at the same lab time. With delta t = 0, the spatial "
            "transformation gives delta x' = γ delta x. The rod is at rest in S', so its fixed "
            "coordinate separation is L0 even though the lab observations are not simultaneous "
            "there."}},
          {"em_wave", "mass_energy"},
          lab,
          "A 1 m rod at 0.8 c spans 0.60 m in the lab. Its clock counts 6 ns in a 10 ns lab "
          "interval. The same effect lengthens the lab lifetime of fast atmospheric muons. As v/c "
          "approaches zero both ratios approach one.",
          "OpenStax, University Physics Vol. 3, §§5.2–5.6. E. F. Taylor and J. A. Wheeler, "
          "Spacetime Physics, 2nd ed."},
         {"mass_energy",
          "Energy, momentum and the mass shell",
          "E",
          "Classical momentum mv cannot obey collision conservation in every inertial frame at "
          "relativistic speeds. For a free particle of invariant mass m, divide its spacetime "
          "displacement by proper time and multiply by m. This constructs a four-vector whose "
          "components transform together under boosts.",
          {{"Energy and momentum", "p = γ mv,  E = γ mc²", "kg m/s, J",
            "The spatial component m dx/dτ is momentum. The time component mc dt/dτ is E/c. "
            "Identifying E with energy is consistent with the work law because differentiation at "
            "fixed m gives dE = v dp."},
           {"Mass shell", "E² - p²c² = m²c⁴", "J²",
            "Substitute the two components and cancel γ² against 1 - v²/c². At rest E0 = mc². For "
            "a massless quantum the invariant vanishes, giving E = |p| c without substituting v = "
            "c into γ."},
           {"Kinetic energy", "K = E - mc² = p²c² / (E + mc²)", "J",
            "Factor the difference of squares. The rationalized form avoids subtracting nearly "
            "equal energies. For |v| much smaller than c, E + mc² tends to 2mc² and K approaches "
            "mv²/2."}},
          {"relativity", "matter_waves"},
          lab,
          "An electron at 0.8 c has rest energy about 0.511 MeV and kinetic energy 0.341 MeV. The "
          "classical estimate is only 0.164 MeV. Accelerator beam energies use 1 eV = 1.602176634 "
          "× 10^-19 J.",
          "OpenStax, University Physics Vol. 3, §§5.8–5.9. CODATA 2022 recommended values of the "
          "fundamental physical constants."}}};
}

inline Chapter quantumChapter() {
    const char* beam = "demos/Labs/duality_demo";
    const char* well = "demos/Labs/schrodinger_demo";
    return {
        "Chapter IX — Quanta and wave mechanics",
        {{"photoelectric",
          "Light quanta and photoemission",
          "h",
          "Illuminate a clean metal with monochromatic light. A photon transfers energy h f to an "
          "electron. The work function φ is the minimum energy required to remove one electron "
          "from the material. The ideal model assumes one absorbed photon per event and neglects "
          "thermal emission and multiphoton processes.",
          {{"Emission threshold", "h f ≥ φ,  λ_cut = hc / φ", "J, m",
            "Use f = c/λ for the incident light in vacuum. At threshold the escaping electron has "
            "vanishing kinetic energy. Longer wavelengths cannot provide the required energy in a "
            "single photon."},
           {"Stopping voltage", "e V_stop = Kmax = h f - φ", "J",
            "Energy conservation leaves at most h f - φ for motion. A retarding potential of "
            "magnitude V_stop removes e V_stop, where e is the positive elementary charge. Below "
            "threshold there is no emitted beam and no stopping voltage to infer."},
           {"Changing brightness", "photon rate = power / (h f)", "1/s",
            "At fixed frequency greater incident power delivers more photons per second. It "
            "changes the available event rate, while the maximum energy per electron stays fixed. "
            "The actual current also requires the material's quantum efficiency."}},
          {"em_wave", "matter_waves"},
          beam,
          "At 400 nm a photon carries about 3.10 eV. For a work function of 2.30 eV the stopping "
          "voltage is approximately 0.80 V. At 600 nm the same surface is below threshold. This "
          "sensitivity to wavelength is central to photocathode design.",
          "OpenStax, University Physics Vol. 3, §6.2. A. Einstein, Annalen der Physik 17, 132–148 "
          "(1905), doi:10.1002/andp.19053220607."},
         {"matter_waves",
          "Matter waves and electron counting",
          "p",
          "An electron accelerated from rest across a potential difference U acquires K = e |U|. A "
          "beam with well-defined momentum can interfere at a pair of slits even when electrons "
          "arrive one at a time. The lab samples a finite detector window with equal coherent "
          "point sources and no single-slit envelope.",
          {{"de Broglie wavelength", "λ = h/p,  p = sqrt(2mK + K²/c²)", "m, kg m/s",
            "Set E = mc² + K in the relativistic mass shell and expand. For K much smaller than "
            "mc², p approaches sqrt(2mK). The wavelength shrinks as beam voltage increases."},
           {"Interference amplitude", "P(y) proportional to cos²(π d sin(θ)/λ)", "relative density",
            "For a distant detector tan(θ) = y/L. Equal complex amplitudes with phase difference "
            "2π d sin(θ)/λ add before squaring. A perfectly distinguishable path record removes "
            "the cross term on averaging, leaving a flat pattern in this small-angle model."},
           {"Detector statistics", "p_i = integral over bin i of P(y) dy", "dimensionless",
            "In the paraxial limit sin θ ≈ y/L. Integrate over each 10 µm bin and normalize over "
            "the displayed window. A bin with probability p_i has mean count N p_i and variance N "
            "p_i (1 - p_i) for N independent detections. Relative fluctuations therefore scale as "
            "1/sqrt(N) away from dark fringes."}},
          {"mass_energy", "interference", "schrodinger"},
          beam,
          "For 100 eV electrons λ is about 123 pm. With a 0.50 micrometre gap and a 1 m flight, "
          "adjacent central maxima are about 0.245 mm apart. Electron diffraction exploits this "
          "short wavelength to probe structure.",
          "OpenStax, University Physics Vol. 3, §§6.5 and 7.1. A. Tonomura et al., Am. J. Phys. "
          "57, 117–120 (1989), doi:10.1119/1.16104."},
         {"schrodinger",
          "The Schrödinger equation in a box",
          "ψ",
          "A nonrelativistic electron moves on the interval 0 < x < L. The potential is zero "
          "inside and infinite outside, forcing the wave function to vanish at both walls. Spin, "
          "interactions and penetration into a real barrier are neglected. The Born rule "
          "identifies |ψ|² dx as the probability of detection in a short interval.",
          {{"Time evolution", "iℏ ∂ψ/∂t = −(ℏ²/2m) ∂²ψ/∂x²", "both sides in J m^(-1/2)",
            "Here the derivatives are partial and ℏ = h/(2π). The equation is a postulate. "
            "Substituting a product u(x) T(t) and dividing by uT separates space from time with a "
            "common constant E. The temporal factor is exp(-i E t/ℏ)."},
           {"Standing waves", "u_n = √(2/L) sin(nπx/L),  n = 1, 2, ...", "m^(-1/2)",
            "Solve u'' + k²u = 0. The left wall eliminates the cosine and the right wall requires "
            "kL = n π. The zero mode vanishes everywhere. Integrating sin² over the box gives L/2 "
            "and fixes the normalization."},
           {"Quantization", "E_n = n² h² / (8 m L²)", "J",
            "Use E = ℏ² k²/(2m). The probability density in an energy eigenstate is stationary "
            "although the complex phase rotates. Confinement gives positive ground energy, which "
            "falls as the box expands."}},
          {"matter_waves", "superposition"},
          well,
          "For an electron in a 1 nm box E1 is 0.376 eV and E2 is 1.504 eV. Doubling the width "
          "divides each energy by four. A semiconductor quantum well also confines carriers, but "
          "finite barriers and effective masses modify these numbers.",
          "D. J. Griffiths and D. F. Schroeter, Introduction to Quantum Mechanics, 3rd ed., "
          "§§2.1–2.2. OpenStax, University Physics Vol. 3, §§7.3–7.4."},
         {"superposition",
          "Superposition and numerical evolution",
          "CN",
          "Prepare the state sqrt(1-w) u_n + exp(i φ) sqrt(w) u_(n+1), with 0 ≤ w ≤ 1. "
          "Orthonormality fixes its norm and the probabilities of the two allowed energy outcomes. "
          "The lab compares exact phases with numerical time propagation from the same initial "
          "samples.",
          {{"The moving density", "T_beat = h / (E_(n+1) - E_n)", "s",
            "The cross term in |ψ|² is 2 sqrt(w(1-w)) u_n u_(n+1) cos(φ - ΔE t/ℏ). It oscillates "
            "with this period and vanishes in a pure eigenstate. The mean energy (1-w) E_n + w "
            "E_(n+1) stays constant."},
           {"Space grid", "H ψ_j = ℏ² (2 ψ_j - ψ_(j-1) - ψ_(j+1)) / (2 m dx²)", "J m^(-1/2)",
            "Set dx = L/N with zero endpoint values. Adding the two Taylor expansions around x_j "
            "cancels odd derivatives. The centered second derivative has error of order dx² for "
            "smooth states."},
           {"Crank-Nicolson step", "(I + i a H) ψ_next = (I - i a H) ψ,  a = dt/(2 ℏ)", "a in 1/J",
            "Average the two endpoint Hamiltonian actions in the time difference. For Hermitian H "
            "the factors are adjoints and commute, giving a unitary step in exact arithmetic. "
            "Phase errors remain second order in dt over a fixed interval. Compare against the "
            "exact density as the grid is refined."}},
          {"schrodinger", "matter_waves", "stern_gerlach"},
          well,
          "For equal weights of modes 1 and 2 at L = 1 nm, the beat period is about 3.67 fs. After "
          "half a period the density is mirrored about the box center. A norm near one alone "
          "cannot establish accurate phase evolution.",
          "D. J. Griffiths and D. F. Schroeter, Introduction to Quantum Mechanics, 3rd ed., §2.2. "
          "J. Crank and P. Nicolson, Proc. Cambridge Philos. Soc. 43, 50–67 (1947)."}}};
}
} // namespace majorana::handbook
