#pragma once
#include "../Topic.hpp"
namespace majorana::handbook {
inline Chapter gravityChapter() {
    const char *demo = "demos/Labs/orbits_demo";
    return {"Chapter III — Gravitation and orbital mechanics",
            {{"gravity",
              "Universal gravitation and escape speed",
              "G",
              "In Newtonian gravity two point masses attract along their separation. A spherical "
              "body acts externally like a point mass at its centre. These results apply in weak "
              "fields at speeds far below c. The lab starts at periapsis on a bound orbit.",
              {{"Attraction", "F = G M m / r²", "N",
                "G = 6.67430 × 10⁻¹¹ m³ kg⁻¹ s⁻². The force on m points toward M. Dividing by m "
                "gives the same acceleration for all test masses at a given location."},
               {"Potential energy", "U = -G M m / r", "J",
                "Integrate the radial force with zero potential at infinity."},
               {"Escape", "v_esc = sqrt(2GM/r)", "m/s",
                "Set kinetic plus potential energy to zero for a test mass reaching infinity at "
                "rest. For circular motion equate GMm/r² to mv²/r. Escape requires √2 times "
                "the local circular speed."}},
              {"uniform_circular_motion", "work_energy", "kepler"},
              demo,
              "At Earth's mean radius of 6371 km, GM = 3.986 × 10¹⁴ m³/s² gives 7.91 km/s for "
              "circular motion and 11.19 km/s to escape. Both ignore the atmosphere and rotation. "
              "An orbital launch also needs altitude and the correct velocity direction.",
              "OpenStax, University Physics Volume 1, §§13.1–13.4."},
             {"kepler",
              "Kepler's laws",
              "K",
              "In relative coordinates use mu = G(M+m). An ellipse has a focus at the origin and "
              "semi-major axis a. Its eccentricity satisfies 0 ≤ e < 1 and the other semiaxis "
              "is b = a√(1 − e²). The lab also shows a barycentric energy balance.",
              {{"Ellipse and speed", "r_min = a(1-e),  v² = mu(2/r - 1/a)", "m, m²/s²",
                "Substitute specific energy -mu/(2a) into v²/2 - mu/r."},
               {"Equal areas", "dA/dt = |r x v| / 2", "m²/s",
                "Zero torque conserves angular momentum per unit mass."},
               {"Period", "T² = 4 pi² a³ / mu", "s²",
                "Divide ellipse area πab by the area rate √(μ/a) b/2. For e = 0 this agrees "
                "with uniform circular motion."},
               {"Kepler reference", "E − e sin E = 2πt/T,   r = (a(cos E − e), b sin E)", "rad, m",
                "The sector swept from periapsis has area ab(E − e sin E)/2. Divide by the "
                "ellipse area and use equal areas in equal times. The reference solves the "
                "first equation by bisection. Its derivative is positive for e < 1."}},
              {"gravity", "nbody"},
              demo,
              "For a = 1 AU and a solar mass, T ≈ 365.3 days. With e = 0.5 the apsidal distances "
              "are 0.5 and 1.5 AU. The angular momentum law requires three times the speed at "
              "periapsis. Period is independent of eccentricity at fixed masses and a.",
              "OpenStax, University Physics Volume 1, §13.5. C. D. Murray and S. F. Dermott, "
              "Solar System Dynamics, ch. 2."},
             {"nbody",
              "N-body motion",
              "N",
              "Press N to add a third body. The inner pair exchanges energy and angular momentum "
              "with the outer body.",
              {{"Superposition", "a_i = G sum_j m_j (r_j - r_i) / d_ij³", "m/s²",
                "Sum pair forces for j different from i and divide by mass i."},
               {"Velocity Verlet", "v_half = v + a dt/2,  r_new = r + v_half dt", "m/s, m",
                "Recompute acceleration and apply the second half kick. Reduce dt near close "
                "encounters. With smooth forces and fixed duration, halving the step typically "
                "quarters the global error. No softening or collision law is used."},
               {"Conservation checks", "E = Σ mᵢvᵢ²/2 − Σᵢ<ⱼ Gmᵢmⱼ/rᵢⱼ,   L = Σ mᵢ rᵢ × vᵢ", "J, kg m²/s",
                "Count every pair once. Internal forces exchange equal and opposite impulses "
                "along the separation, cancelling total torque. Verlet preserves angular momentum "
                "up to roundoff but total energy can oscillate."}},
              {"kepler", "numerical_motion", "linear_momentum"},
              demo,
              "For two equal masses m on a circular orbit of separation r, each moves on a circle "
              "of radius r/2 with v² = Gm/(2r). Add a third mass with N. The deviation from the "
              "pair ellipse now includes a physical perturbation. Use H to check which part "
              "decreases with the step.",
              "E. Hairer, C. Lubich and G. Wanner, Geometric Numerical Integration, 2nd ed., ch. "
              "I. C. D. Murray and S. F. Dermott, Solar System Dynamics, ch. 3."}}};
}
inline Chapter thermalChapter() {
    const char *demo = "demos/Labs/gas_demo";
    return {
        "Chapter IV — Thermodynamics and entropy",
        {{"ideal_gas",
          "Ideal gas and the first law",
          "T",
          "The default gas starts at 300 K and 25 L. Keys 1 to 4 select constant "
          "temperature, reversible adiabatic, constant pressure or constant volume.",
          {{"Equation of state", "PV = nRT", "Pa, m³, K",
            "For a dilute equilibrium gas, P is absolute pressure, V volume, n amount and T "
            "absolute temperature. R ≈ 8.31446 J/(mol K). Interactions and molecular volumes "
            "are neglected. The model fails near condensation."},
           {"First law", "Q = n Cv (Tf - Ti) + W", "J",
            "Heat supplies internal energy and work done by the gas. The constant molar heat "
            "capacity is 3R/2 for translation, or 5R/2 with two active rotational degrees of freedom."},
           {"Boundary work", "W = integral P dV", "J",
            "In mechanical equilibrium integrate nRT/V to get nRT ln(Vf/Vi) at fixed T. "
            "At fixed P the area is PΔV. At fixed V it is zero. For adiabatic reversible "
            "expansion the gas instead supplies work from its internal energy."},
           {"Work from samples", "W ≈ Σ(Pᵢ + Pᵢ₊₁)(Vᵢ₊₁ − Vᵢ)/2", "Pa m³ = J",
            "Replace each smooth pressure segment by a straight line. The trapezoidal rule "
            "is exact for constant pressure and its error generally falls as the square of "
            "the volume increment. Use H to refine the partition."}},
          {"work_energy", "entropy"},
          demo,
          "One mole at 300 K and 25 L has pressure 99.77 kPa. A reversible isothermal expansion "
          "to 50 L produces 8.314 × 300 × ln 2 ≈ 1729 J. Internal energy stays constant, so the "
          "gas must absorb the same heat. Reverse the path to change both signs.",
          "OpenStax, University Physics Volume 2, §§2.1, 2.3 and 3.1–3.7."},
         {"entropy",
          "Entropy and irreversible expansion",
          "S",
          "Entropy is a state function. Compare the same expansion ratio with keys 1 and 2. "
          "Adiabatic isolation alone does not ensure constant entropy.",
          {{"Ideal gas entropy", "dS = n Cv dT/T + n R dV/V", "J/K",
            "Divide reversible heat dU + P dV by T and integrate both logarithms."},
           {"Reversible adiabatic path", "Tf/Ti = (Vi/Vf)^(R/Cv)", "dimensionless",
            "Set the entropy change to zero and solve for temperature."},
           {"Second law", "Delta S_total >= 0", "J/K",
            "For free expansion into vacuum (5), external pressure vanishes and the container "
            "is insulated. W = Q = 0. No equilibrium pressure curve connects the endpoints "
            "during this process. Evaluate ΔS along a reversible path between the same states. "
            "The ideal gas keeps its temperature, so ΔS = nR ln(Vf/Vi)."}},
          {"ideal_gas", "work_energy"},
          demo,
          "One mole doubling its volume freely gains 5.76 J/K of entropy with no heat exchange. A "
          "reversible isothermal expansion has the same gas entropy change. Its reservoir loses "
          "5.76 J/K, so the combined change is zero.",
          "OpenStax, University Physics Volume 2, §§4.5–4.7. H. B. Callen, Thermodynamics and an "
          "Introduction to Thermostatistics, 2nd ed., ch. 4."}}};
}
inline Chapter fluidChapter() {
    const char *demo = "demos/Labs/flow_demo";
    return {"Chapter V — Fluid dynamics",
            {{"venturi",
              "Continuity and Bernoulli",
              "Q",
              "A steady incompressible stream passes through a horizontal constriction. The "
              "one-dimensional model assumes uniform section speeds, negligible viscosity and no "
              "pumps or turbines. Pressure must stay above the vapour pressure to avoid cavitation.",
              {{"Continuity", "Q = A v", "m³/s",
                "Conservation of mass fixes ρAv along a stream tube with impermeable walls. "
                "For constant density and circular sections A = πr², hence v₂/v₁ = (r₁/r₂)²."},
               {"Bernoulli", "P + rho v²/2 + rho g z = constant", "Pa",
                "For volume dV, pressure work (P₁ − P₂)dV equals the kinetic and potential "
                "energy gain of mass ρ dV. Divide by dV. The relation holds along a streamline "
                "and predicts ideal pressure recovery when the original area is restored."}},
              {"work_energy", "viscosity"},
              demo,
              "At Q = 4 L/s through a 50 mm inlet, v₁ ≈ 0.509 m/s. A 25 mm throat quadruples "
              "speed to 2.04 m/s. For water at 1000 kg/m³ the pressure falls by 1.95 kPa. "
              "Differential pressure thus measures flow in a calibrated Venturi meter.",
              "OpenStax, University Physics Volume 1, §§14.5–14.6."},
             {"viscosity",
              "Viscous pipe flow",
              "Re",
              "A uniform pressure gradient drives a steady Newtonian liquid through a long "
              "straight circular tube. Assume fully developed laminar flow and no slip. Entrance "
              "effects and transition to turbulence limit the model.",
              {{"Reynolds number", "Re = rho |v| D / eta", "dimensionless",
                "Compare inertial and viscous effects. Pipe flow is typically laminar below about "
                "2300. This empirical threshold depends on disturbances. Here D = 2R and the "
                "characteristic velocity is the section mean."},
               {"Velocity profile", "u(r) = ΔP (R² − r²)/(4ηL)", "m/s",
                "Balance pressure force πr²ΔP on a cylindrical core with wall shear "
                "−2πrLη du/dr. Integrate with u(R) = 0 for dynamic viscosity η and length L."},
               {"Poiseuille law", "Q = pi R^4 Delta P / (8 eta L)", "m³/s",
                "Integrate 2πr u(r) from 0 to R. The mean speed is half the centre speed. "
                "The lab independently sums midpoint velocities weighted by annular areas. "
                "Refining the rings tests quadrature accuracy, even outside the physical regime."}},
              {"venturi", "friction"},
              demo,
              "For water with η = 1 mPa s, R = 2 mm, L = 1 m and ΔP = 50 Pa, Q = 0.314 mL/s, mean "
              "speed = 0.025 m/s and Re = 100. Doubling R at fixed drop multiplies Q by 16 and Re "
              "by 8. Check the regime before extrapolating.",
              "OpenStax, University Physics Volume 1, §14.7. F. M. White, Fluid Mechanics, ch. 6."}}};
}
} // namespace majorana::handbook
