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
            "A negative test charge experiences a force opposite to the local electric field."}},
          {"Magnetostatics", "Maxwell's equations"},
          fields},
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
            "direction but cannot change kinetic energy."}},
          {"Coulomb fields and potential"},
          fields},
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
            "that change."},
           {"Ampere-Maxwell law", "Circulation of B = mu0 (I + epsilon0 d(Phi_E)/dt)", "T m",
            "The changing electric flux in a charging capacitor accounts for the magnetic field "
            "even across the insulating gap."}},
          {"Plane waves in vacuum"},
          wave},
         {"em_wave",
          "Plane waves in vacuum",
          "c",
          "The demo samples an exact harmonic solution in a source-free vacuum. A white marker "
          "tracks both fields at x = 1.5 m. The magnetic field is plotted in nanotesla.",
          {{"Wave equation", "d²Ey/dx² = mu0 epsilon0 d²Ey/dt²", "V/m³",
            "Differentiate Faraday's law in space and substitute the time derivative of the "
            "Ampere-Maxwell law. The speed is 1/sqrt(mu0 epsilon0)."},
           {"Traveling solution", "Ey = E0 cos(2 pi (x/lambda - f t))", "V/m",
            "A fixed phase moves one wavelength in one period. For travel along positive x, Bz = "
            "Ey/c. Reverse the sign of Bz for negative x."},
           {"Mean intensity", "I = epsilon0 c E0² / 2", "W/m²",
            "Average the magnitude of E x B / mu0 over one cycle. The average of cosine squared is "
            "one half."}},
          {"Maxwell's four equations"},
          wave}}};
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
                "enters the second medium."}},
              {"Double-slit interference"},
              demo},
             {"interference",
              "Double-slit interference",
              "I",
              "Press M for two equally bright coherent point sources and a screen one metre away. "
              "The model uses far-field path differences and ignores finite slit width.",
              {{"Path difference", "delta = d sin(theta), theta = atan(y/L)", "m",
                "Project the separation between sources onto the propagation direction. A path "
                "difference of half a wavelength gives opposite phases."},
               {"Intensity", "I/Imax = cos²(pi delta / lambda)", "dimensionless",
                "Add the two equal-amplitude waves before squaring. Integer multiples of the "
                "wavelength produce bright fringes."},
               {"Near-axis spacing", "Delta y ~ lambda L / d", "m",
                "Near the center sin(theta) is approximately y/L. Adjacent bright fringes differ "
                "by one wavelength in path difference."}},
              {"Reflection and refraction"},
              demo}}};
}
} // namespace majorana::handbook
