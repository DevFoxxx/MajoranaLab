#pragma once
#include "../Topic.hpp"
namespace majorana::handbook {
inline Chapter electromagnetismChapter() {
    const char *fields = "demos/Labs/fields_demo";
    const char *wave = "demos/Labs/maxwell_demo";
    return {
        "Chapter VI — Electromagnetism",
        {{"electrostatics",
          "Coulomb fields and potential",
          "E",
          "Consider stationary point charges in vacuum. The arrows sample a plane through the "
          "sources. The field is undefined at each ideal point charge.",
          {{"Coulomb field", "E = q r / (4 pi epsilon0 |r|³)", "V/m",
            "The vector r points from source to observer. A sphere around the charge has area 4 pi "
            "r², so constant flux gives inverse-square decay."},
           {"Electric potential", "V = k sum(q_i / r_i)", "V",
            "Integrate the radial field from the observer to infinity. Potentials add as scalars, "
            "fields as vectors. Zero potential need not imply zero field."},
           {"Test charge", "F = q_test E", "N",
            "A small test charge samples the undisturbed field. A negative charge experiences "
            "a force opposite to it."},
           {"Recovering the field", "E_x ≈ −[V(x + h) − V(x − h)]/(2h)", "V/m",
            "Subtract the Taylor expansions about x. Even powers cancel, leaving an error "
            "proportional to h² for smooth V. Repeat along y. The approximation breaks down "
            "near a source when h is comparable to the source distance."}},
          {"magnetostatics", "maxwell", "rutherford"},
          fields,
          "At 0.30 m from a +2 nC point charge the potential is 59.9 V and the field is 200 V/m "
          "outward. At the midpoint of two opposite charges their potentials cancel, but the "
          "electric fields reinforce. Compare the direct field and the potential gradient in the "
          "lab.",
          "OpenStax, University Physics Volume 2, §§5.4–5.5, 6.2 and 7.3–7.4."},
         {"magnetostatics",
          "Magnetostatics and straight wires",
          "B",
          "Press M to view two parallel, infinitely long wires through the screen. A dot denotes "
          "current toward you and a cross denotes current away from you.",
          {{"Field of a long wire", "B = mu0 I / (2 pi r)", "T",
            "A circular loop centered on the wire has constant tangential field. Divide the "
            "circulation mu0 I by its circumference."},
           {"Magnetic force", "F = q v x B", "N",
            "The cross product is perpendicular to velocity. A magnetic field alone can change "
            "direction but cannot change kinetic energy."},
           {"Circulation", "∮ B · dl = μ₀ I_enclosed", "T m",
            "Orient a circle counterclockwise as seen from positive z. An external wire "
            "contributes zero net circulation despite a nonzero local field. The lab sums "
            "tangential samples around the left wire and compares with the integral."}},
          {"electrostatics", "maxwell"},
          fields,
          "A 10 A current produces about 20 µT at a distance of 10 cm. Reverse the current and "
          "observe the sign of the circulation. Parallel equal currents cancel at their midpoint. "
          "Opposite currents reinforce there.",
          "OpenStax, University Physics Volume 2, §§11.2, 12.2 and 12.5."},
         {"maxwell",
          "Maxwell's four equations",
          "EM",
          "Use closed surfaces for flux and oriented loops for circulation. The right-hand rule "
          "links loop direction to surface normal. These integral laws use vacuum constants and SI "
          "units.",
          {{"Gauss for electricity", "Closed electric flux = Q_inside / epsilon0", "V m",
            "Only enclosed charge gives net electric flux. Outside charges contribute equal "
            "incoming and outgoing flux."},
           {"Gauss for magnetism", "Closed magnetic flux = 0", "Wb",
            "Magnetic field lines have no isolated endpoints. Every outward crossing is balanced "
            "by inward flux."},
           {"Faraday induction", "Circulation of E = -d(Phi_B)/dt", "V",
            "For a stationary loop an increasing magnetic flux induces an electric field opposing "
            "that change through the current it would drive in a conductor."},
           {"Ampere-Maxwell law", "Circulation of B = mu0 (I + epsilon0 d(Phi_E)/dt)", "T m",
            "The changing electric flux in a charging capacitor accounts for the magnetic field "
            "even across the insulating gap. The displacement term makes the same loop law "
            "independent of which spanning surface is chosen."},
           {"Continuity equation", "∇ · J + ∂ρ/∂t = 0", "A/m³",
            "For smooth fields take the divergence of ∇ × B = μ₀(J + ε₀ ∂E/∂t). The "
            "divergence of a curl vanishes. Substitute ∇ · E = ρ/ε₀ to recover local "
            "charge conservation."}},
          {"electrostatics", "magnetostatics", "em_wave"},
          wave,
          "A capacitor charging at 1 mA has dΦ_E/dt = I/ε₀ ≈ 1.13 × 10⁸ V m/s through the gap if "
          "fringing is negligible. The magnetic circulation is μ₀I ≈ 1.26 × 10⁻⁹ T m for either "
          "spanning surface. In the wave lab both changing fluxes are present without sources.",
          "OpenStax, University Physics Volume 2, §§13.1–13.2 and 16.1. D. J. Griffiths, "
          "Introduction to Electrodynamics, 4th ed., ch. 7."},
         {"em_wave",
          "Plane waves in vacuum",
          "c",
          "A source-free vacuum supports transverse waves. Follow a linearly polarized wave "
          "along x. Compare the exact solution and a periodic finite-difference grid at the "
          "movable probe. The velocity of propagation is independent of frequency in vacuum.",
          {{"Wave equation", "d²Ey/dx² = mu0 epsilon0 d²Ey/dt²", "V/m³",
            "Differentiate Faraday's law in space and substitute the time derivative of the "
            "Ampere-Maxwell law. The speed is 1/sqrt(mu0 epsilon0)."},
           {"Traveling solution", "Ey = E0 cos(2 pi (x/lambda - f t))", "V/m",
            "A fixed phase moves one wavelength in one period. For travel along positive x, Bz = "
            "Ey/c. Reverse the sign of Bz for negative x."},
           {"Mean intensity", "I = epsilon0 c E0² / 2", "W/m²",
            "Average the magnitude of E x B / mu0 over one cycle. The average of cosine squared is "
            "one half."},
           {"Staggered time stepping", "ΔB_z = −Δt ΔE_y/Δx,   ΔE_y = −c² Δt ΔB_z/Δx", "T, V/m",
            "On a one-dimensional Yee grid magnetic samples are offset by half a cell and "
            "half a time step. Update B from neighbouring E samples, then E from the new B. "
            "The stability bound is cΔt/Δx ≤ 1. The lab uses 0.5 and repeats one wavelength. "
            "Linear interpolation at a probe adds a sampling error."}},
          {"maxwell", "refraction", "relativity", "photoelectric"},
          wave,
          "At f = 300 MHz, λ = 0.9993 m. An electric amplitude of 50 V/m implies B₀ ≈ 167 nT and "
          "mean flux 3.32 W/m². Increase the grid resolution at the same physical time to "
          "separate numerical dispersion from the analytical wave.",
          "OpenStax, University Physics Volume 2, §§16.2–16.3. K. S. Yee, IEEE Transactions on "
          "Antennas and Propagation 14, 302–307 (1966), doi:10.1109/TAP.1966.1138693."}}};
}
inline Chapter lightChapter() {
    const char *demo = "demos/Labs/optics_demo";
    return {"Chapter VII — Optics and wave theory",
            {{"refraction",
              "Reflection and refraction",
              "n",
              "Use the ray view. The dashed line is the surface normal. Rays indicate directions "
              "only. Reflected and transmitted powers depend on polarization.",
              {{"Phase matching", "n1 sin(theta1) = n2 sin(theta2)", "dimensionless",
                "Along the interface wave crests must match. Frequency stays fixed while "
                "wavelength changes in proportion to 1/n. Reflection stays in the first medium at "
                "the incident angle."},
               {"Critical angle", "theta_c = asin(n2/n1), n1 > n2", "rad",
                "Set the transmitted angle to 90 degrees. Above this angle no propagating ray "
                "enters the second medium. An evanescent field can still exist across the boundary."},
               {"Fresnel power fractions", "R_s = [(n₁ cos i − n₂ cos t)/(n₁ cos i + n₂ cos t)]²", "dimensionless",
                "Continuity of tangential E and H at a lossless nonmagnetic interface gives "
                "the ratio in brackets for the reflected s amplitude. Here i and t are "
                "incidence and transmission angles from the normal. For p power interchange "
                "n₁ and n₂ in this ratio keeping the same angles. Unpolarized reflectance "
                "is (R_s + R_p)/2. At tan i = n₂/n₁ the p reflection vanishes."}},
              {"em_wave", "interference"},
              demo,
              "For light entering glass of index 1.50 from air at 30°, sin θ₂ = 1/3 and θ₂ = "
              "19.47°. At normal incidence the reflectance is (0.50/2.50)² = 4%. In reverse the "
              "critical angle is 41.81°. Optical fibres use this confinement principle.",
              "OpenStax, University Physics Volume 3, §§1.2–1.4 and 1.7. E. Hecht, Optics, 5th "
              "ed., ch. 4."},
             {"interference",
              "Double-slit interference",
              "I",
              "Two uniformly illuminated slits of width a and centre separation d emit in phase. "
              "Use monochromatic light in the scalar far field, with distance L large compared "
              "with (d + a)²/λ. Intensities are relative to the central peak.",
              {{"Path difference", "delta = d sin(theta), theta = atan(y/L)", "m",
                "Project the separation between sources onto the propagation direction. A path "
                "difference of half a wavelength gives opposite phases."},
               {"Point-slit limit", "I/Imax = cos²(πδ / λ)", "dimensionless",
                "Add the two equal-amplitude waves before squaring. Integer multiples of the "
                "wavelength produce bright fringes."},
               {"Finite aperture", "I/Imax = cos²(πδ/λ) [sin β / β]²,   β = πa sin θ / λ", "dimensionless",
                "Integrate exp(i 2πx sin θ/λ) across each slit from −a/2 to a/2. Dividing by "
                "a gives the amplitude factor sin β/β with limit 1 at zero. The first envelope "
                "zero occurs at a sin θ = λ when this angle exists."},
               {"Near-axis spacing", "Delta y ~ lambda L / d", "m",
                "Near the center sin(theta) is approximately y/L. Adjacent bright fringes differ "
                "by one wavelength in path difference."}},
              {"refraction", "young", "matter_waves"},
              demo,
              "With λ = 500 nm, d = 50 µm and L = 1 m the central spacing is 10 mm. A width of 25 "
              "µm places the first diffraction minimum at sin θ = 0.020, suppressing the second "
              "interference order. The interference scale also provides a way to measure "
              "wavelength.",
              "OpenStax, University Physics Volume 3, §§3.1–3.3 and 4.1–4.3. E. Hecht, Optics, "
              "5th ed., chs. 9–10."}}};
}
} // namespace majorana::handbook
