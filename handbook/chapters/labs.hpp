#pragma once
#include "../Topic.hpp"
namespace majorana::handbook {
inline Chapter gravityChapter() {
    const char *demo = "demos/Labs/orbits_demo";
    return {"Chapter III — Gravitation and orbital mechanics",
            {{"gravity",
              "Universal gravitation and escape speed",
              "G",
              "Two point masses attract along their separation. Use the arrows to change the "
              "initial eccentricity.",
              {{"Attraction", "F = G M m / r²", "N",
                "Double the separation and the force falls to one quarter."},
               {"Potential energy", "U = -G M m / r", "J",
                "Integrate the radial force with zero potential at infinity."},
               {"Escape", "v_esc = sqrt(2GM/r)", "m/s",
                "Set kinetic plus potential energy to zero for a test mass."}},
              {"Kepler's laws"},
              demo},
             {"kepler",
              "Kepler's laws",
              "K",
              "In relative coordinates use mu = G(M+m). An ellipse has a focus at the origin and "
              "semi-major axis a.",
              {{"Ellipse and speed", "r_min = a(1-e),  v² = mu(2/r - 1/a)", "m, m²/s²",
                "Substitute specific energy -mu/(2a) into v²/2 - mu/r."},
               {"Equal areas", "dA/dt = |r x v| / 2", "m²/s",
                "Zero torque conserves angular momentum per unit mass."},
               {"Period", "T² = 4 pi² a³ / mu", "s²",
                "Divide ellipse area pi ab by the area rate sqrt(mu/a) b/2."}},
              {"N-body motion"},
              demo},
             {"nbody",
              "N-body motion",
              "N",
              "Press N to add a third body. The inner pair exchanges energy and angular momentum "
              "with the outer body.",
              {{"Superposition", "a_i = G sum_j m_j (r_j - r_i) / d_ij³", "m/s²",
                "Sum pair forces for j different from i and divide by mass i."},
               {"Velocity Verlet", "v_half = v + a dt/2,  r_new = r + v_half dt", "m/s, m",
                "Recompute acceleration and apply the second half kick. Reduce dt near close "
                "encounters."}},
              {"Kepler's laws"},
              demo}}};
}
inline Chapter thermalChapter() {
    const char *demo = "demos/Labs/gas_demo";
    return {
        "Chapter IV — Thermodynamics and entropy",
        {{"ideal_gas",
          "Ideal gas and the first law",
          "T",
          "One mole of monatomic gas starts at 300 K and 25 L. Keys 1 to 4 select constant "
          "temperature, reversible adiabatic, constant pressure or constant volume.",
          {{"Equation of state", "PV = nRT", "Pa, m³, K",
            "At fixed amount and temperature, doubling volume halves pressure."},
           {"First law", "Q = n Cv (Tf - Ti) + W", "J",
            "Heat supplies internal energy and work done by the gas. Cv = 3R/2 here."},
           {"Boundary work", "W = integral P dV", "J",
            "The signed area under the curve gives nRT ln(Vf/Vi) at fixed T."}},
          {"Entropy"},
          demo},
         {"entropy",
          "Entropy and reversible processes",
          "S",
          "Entropy is a state function. Compare the same expansion ratio with keys 1 and 2. "
          "Adiabatic isolation alone does not ensure constant entropy.",
          {{"Ideal gas entropy", "dS = n Cv dT/T + n R dV/V", "J/K",
            "Divide reversible heat dU + P dV by T and integrate both logarithms."},
           {"Reversible adiabatic path", "Tf/Ti = (Vi/Vf)^(R/Cv)", "dimensionless",
            "Set the entropy change to zero and solve for temperature."},
           {"Second law", "Delta S_total >= 0", "J/K",
            "For free expansion into vacuum Q and W vanish. Gas entropy rises by nR ln(Vf/Vi)."}},
          {"Ideal gas"},
          demo}}};
}
inline Chapter fluidChapter() {
    const char *demo = "demos/Labs/flow_demo";
    return {"Chapter V — Fluid dynamics",
            {{"venturi",
              "Continuity and Bernoulli",
              "Q",
              "Steady incompressible flow without friction. Narrow the throat with Left and "
              "increase flow with Up. Compare the pressure readings.",
              {{"Continuity", "Q = A v", "m³/s",
                "Each cross section passes the same volume per second."},
               {"Bernoulli", "P + rho v²/2 + rho g z = constant", "Pa",
                "Balance pressure work with kinetic and potential energy along a streamline."}},
              {"Viscous flow"},
              demo},
             {"viscosity",
              "Viscous pipe flow",
              "Re",
              "Real pipes lose pressure. The Venturi demo reports Reynolds number for water but "
              "neglects dissipation.",
              {{"Reynolds number", "Re = rho |v| D / eta", "dimensionless",
                "Compare inertial and viscous effects. Pipe flow is typically laminar below about "
                "2300."},
               {"Poiseuille law", "Q = pi R^4 Delta P / (8 eta L)", "m³/s",
                "Integrate the parabolic velocity profile over a straight circular pipe in fully "
                "developed laminar flow."}},
              {"Continuity and Bernoulli"},
              demo}}};
}
} // namespace majorana::handbook
