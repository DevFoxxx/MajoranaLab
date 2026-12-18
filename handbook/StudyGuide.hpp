#pragma once
#include "Guide.hpp"
#include "ModernGuides.hpp"
#include "ExperimentGuides.hpp"

namespace majorana::study {
inline constexpr Guide projectile{
    "projectile_demo",
    "Projectile motion",
    {{"v0", "Launch speed", "m/s"},
     {"theta", "Angle above horizontal", "degrees"},
     {"g", "Downward acceleration", "m/s²"},
     {"R", "Horizontal range", "m"},
     {"H", "Peak height", "m"}},
    "R = v0² sin(2 theta) / g",
    "Without drag, horizontal speed stays constant. Vertical speed reaches zero at the peak. The "
    "range formula assumes equal launch and landing heights.",
    "Compare 30 and 60 degrees at the same speed. Both shots travel equally far, but the steeper "
    "one stays in the air longer."};

inline constexpr Guide fall{
    "uam_demo",
    "Free fall",
    {{"v0", "Initial downward velocity", "m/s"},
     {"g", "Local gravity", "m/s²"},
     {"t", "Elapsed time", "s"},
     {"y", "Downward displacement", "m"},
     {"v", "Downward velocity", "m/s"}},
    "y = v0 t + g t² / 2",
    "Down is positive. Each second adds g to velocity. The area under the velocity curve gives the "
    "distance fallen when velocity stays positive.",
    "Drop two bodies from rest. With four times the gravity, the same distance takes half the "
    "time. Compare landing times in the readout."};

inline constexpr Guide circular{
    "ucm_demo",
    "Uniform circular motion",
    {{"R", "Orbit radius", "m"},
     {"omega", "Angular speed", "rad/s"},
     {"v", "Tangential speed", "m/s"},
     {"an", "Inward acceleration", "m/s²"},
     {"T", "Time per revolution", "s"}},
    "v = omega R     an = v² / R",
    "Velocity points along the tangent. Inward acceleration changes its direction without changing "
    "speed. One revolution spans 2 pi radians.",
    "Double angular speed at fixed radius. Speed doubles, the period halves and inward "
    "acceleration grows by a factor of four."};

inline constexpr Guide accelerated{
    "uacm_demo",
    "Accelerated circular motion",
    {{"R", "Circle radius", "m"},
     {"alpha", "Angular acceleration", "rad/s²"},
     {"omega", "Angular velocity", "rad/s"},
     {"at", "Tangential acceleration", "m/s²"},
     {"an", "Normal acceleration", "m/s²"}},
    "at = alpha R     an = omega² R",
    "The tangent component changes speed. The inward component turns the velocity. These "
    "components are perpendicular, so their squares add to give the squared acceleration.",
    "Start from rest at fixed alpha. When elapsed time doubles, at stays fixed while an grows "
    "fourfold."};

inline constexpr Guide incline{
    "inclined_plane_demo",
    "Inclined plane",
    {{"theta", "Slope angle", "degrees"},
     {"m", "Block mass", "kg"},
     {"N", "Normal reaction", "N"},
     {"mu_s", "Static friction coefficient", "unitless"},
     {"mu_k", "Kinetic friction coefficient", "unitless"}},
    "N = mg cos(theta)     Fdown = mg sin(theta)",
    "Static friction balances the downhill component up to mu_s N. Above that limit, sliding "
    "begins and kinetic friction opposes motion with magnitude mu_k N.",
    "Set mu_s to 0.5. Compare 25 and 30 degrees. The threshold is arctan(0.5), about 26.6 degrees, "
    "independent of mass."};

inline constexpr Guide cradle{
    "newtons_cradle_demo",
    "Newton's cradle",
    {{"m", "Ball mass", "kg"},
     {"v", "Tangential velocity", "m/s"},
     {"p", "Linear momentum", "kg m/s"},
     {"KE", "Kinetic energy", "J"},
     {"e", "Coefficient of restitution", "unitless"}},
    "p = m v     KE = m v² / 2",
    "During a short head-on collision, the impulses are equal and opposite. Equal masses exchange "
    "velocities in the elastic limit. Between impacts, gravity converts kinetic energy to "
    "potential energy.",
    "Release one ball in elastic mode. Lower restitution with Shift+D. Compare the height reached "
    "by the "
    "last ball and the peaks of kinetic energy."};

inline constexpr Guide spring{
    "spring_oscillator_demo",
    "Spring oscillator",
    {{"x", "Offset from equilibrium", "m"},
     {"v", "Velocity", "m/s"},
     {"k", "Spring stiffness", "N/m"},
     {"m", "Moving mass", "kg"},
     {"b", "Viscous damping", "N s/m"}},
    "m a = -k x - b v",
    "The spring pulls toward equilibrium. Damping removes energy at a rate b v². With no damping, "
    "the phase portrait closes and the period is 2 pi sqrt(m/k).",
    "Set damping to zero and quadruple the mass. A cycle takes twice as long. Add damping and "
    "watch the phase portrait spiral inward."};

inline constexpr Guide work{
    "work_energy_demo",
    "Work, energy and power",
    {{"F", "Applied force", "N"},
     {"x", "Position", "m"},
     {"Wnet", "Work by all forces", "J"},
     {"Ek", "Kinetic energy", "J"},
     {"P", "Instantaneous power", "W"}},
    "Wnet = Ek(final) - Ek(initial)     P = Fnet · v",
    "Only the force component along displacement does work. Friction usually removes mechanical "
    "energy. Power measures how quickly energy changes.",
    "Disable friction and the spring. At constant applied force, compare the gain in kinetic "
    "energy with force times displacement. Toggle the spring with S and compare signs."};

inline constexpr Guide orbits{
    "orbits_demo",
    "Gravity and orbits",
    {{"a", "Initial semi-major axis", "AU"},
     {"e", "Initial eccentricity", "unitless"},
     {"r", "Inner pair separation", "AU"},
     {"dA/dt", "Area swept per unit time", "m²/s"},
     {"E", "Total system energy", "J"}},
    "v² = G(M + m) (2/r - 1/a)",
    "The solver uses SI units. One AU is 149 597 870 700 m. In two-body motion gravity "
    "exerts no torque about the focus. Equal areas take equal times, so speed peaks at closest "
    "approach.",
    "Use Left to reach e = 0, then increase e. The period stays fixed at fixed a. Press N to add a "
    "third body and compare the inner area rate with total energy."};

inline constexpr Guide gas{
    "gas_demo",
    "Ideal gas and entropy",
    {{"P", "Absolute pressure", "kPa"},
     {"V", "Gas volume", "L"},
     {"T", "Absolute temperature", "K"},
     {"Q / W", "Heat in / work out", "J"},
     {"Delta S", "Gas entropy change", "J/K"}},
    "PV = nRT     Delta U = Q - W",
    "Paths 1–4 are reversible. The signed area under the pressure curve "
    "is work. At constant volume, heat changes only internal energy. One kPa times one litre "
    "equals one joule.",
    "Double volume with 1 (isothermal), then 2 (adiabatic). Only the second cools. Try 3 for fixed "
    "pressure, 4 for fixed volume, and 5 for free expansion into vacuum."};

inline constexpr Guide flow{
    "flow_demo",
    "Flow through a constriction",
    {{"Q", "Volume flow rate", "L/s"},
     {"r2/r1", "Throat to inlet radius", "unitless"},
     {"v", "Mean flow speed", "m/s"},
     {"P", "Static pressure", "kPa"},
     {"Re", "Reynolds number", "unitless"}},
    "Q = A v     P + rho v² / 2 = constant",
    "A liquid flows steadily through a horizontal pipe. The same volume crosses each section per "
    "second. A smaller area requires greater speed, reducing static pressure in this lossless "
    "model.",
    "Set the radius ratio to 0.50. Area falls to one quarter, so speed quadruples. Use M to study "
    "viscous flow. Double pipe radius and check the sixteenfold change in Q."};

inline constexpr Guide fields{
    "fields_demo",
    "Electric and magnetic fields",
    {{"q", "Source charge", "nC"},
     {"I", "Wire current", "A"},
     {"r", "Distance to source", "m"},
     {"E", "Electric field", "V/m"},
     {"B", "Magnetic flux density", "microtesla"}},
    "E = k q / r²     B = mu0 I / (2 pi r)",
    "Electric fields radiate from positive charges. Magnetic fields circulate around long straight "
    "wires by the right-hand rule. Arrows show direction only. The white probe measures the vector "
    "sum.",
    "Press C to centre the probe. S switches from opposite charges to equal charges. Check "
    "cancellation at the midpoint. "
    "Press M for wires and compare arrow directions."};
inline constexpr Guide maxwell{
    "maxwell_demo",
    "Maxwell waves in vacuum",
    {{"Ey", "Electric field along y", "V/m"},
     {"Bz", "Magnetic field along z", "nT"},
     {"f", "Frequency", "MHz"},
     {"lambda", "Wavelength", "m"},
     {"S", "Mean energy flux density", "W/m²"}},
    "c = f lambda     |Ey| = c |Bz|",
    "The plots share a position axis. Electric and magnetic fields point along perpendicular axes. "
    "Their cross product gives the direction of energy transport. The plots use different vertical "
    "scales.",
    "Double the frequency and count the crests. Press D to reverse propagation. Compare the signs "
    "at the probe. N refines the grid and T shows a time trace."};
inline constexpr Guide optics{
    "optics_demo",
    "Refraction and interference",
    {{"n", "Refractive index", "unitless"},
     {"theta", "Angle from normal", "degrees"},
     {"lambda", "Wavelength", "nm"},
     {"d", "Slit separation", "micrometres"},
     {"L", "Screen distance", "m"}},
    "n1 sin(theta1) = n2 sin(theta2)",
    "Light bends toward the normal in the higher-index medium. Two coherent slits produce bright "
    "bands where the path difference is a whole number of wavelengths.",
    "At 45 degrees press S to send light from glass into air. The transmitted ray disappears. "
    "Press M and double the slit separation to halve the near-axis fringe spacing."};

inline constexpr Guide pipe{
    "flow_demo",
    "Laminar pipe flow",
    {{"R", "Internal radius", "mm"},
     {"L", "Length along the pipe", "m"},
     {"ΔP", "Pressure drop", "Pa"},
     {"η", "Dynamic viscosity", "mPa s"},
     {"Re", "Reynolds number", "unitless"}},
    "Q = π R⁴ ΔP / (8 η L)",
    "For developed laminar flow the centre velocity is twice the mean. Arrows trace the "
    "parabolic profile. The estimate becomes unreliable as turbulence sets in.",
    "Use the arrows for radius and pressure drop. Double the radius and compare Q. "
    "Use H to refine the rings and V to change viscosity."};

inline constexpr Guide photons{
    "duality_demo",
    "Photoelectric threshold",
    {{"λ", "Incident wavelength", "nm"},
     {"φ", "Surface work function", "eV"},
     {"Kmax", "Maximum electron energy", "eV"},
     {"Vstop", "Stopping voltage", "V"},
     {"P", "Incident optical power", "mW"}},
    "e Vstop = hc / λ − φ     for hc / λ ≥ φ",
    "An electron can escape only if one photon supplies the work function. The blue "
    "line marks the longest wavelength that still permits emission.",
    "Set 400 nm and 2.30 eV. Press L to increase the photon rate at fixed stopping "
    "voltage. Increase wavelength past the blue line and check the emission threshold."};

inline constexpr Guide slits{
    "optics_demo",
    "Two finite slits",
    {{"λ", "Wavelength", "nm"},
     {"d", "Centre separation", "µm"},
     {"a", "Width of each slit", "µm"},
     {"L", "Screen distance", "m"},
     {"Δy", "Central fringe spacing", "mm"}},
    "Δy ≈ λL/d      First minimum at a sin θ = λ",
    "The slit separation sets the fringe spacing. Each slit has a diffraction envelope "
    "that attenuates the outer fringes. Width zero gives point sources.",
    "Use W/S to set width to 50% of separation. Every second interference maximum "
    "coincides with a diffraction minimum. Q/A adjusts the distance."};

inline constexpr const Guide* all[] = {
    &projectile, &fall,    &circular,    &accelerated, &incline,  &cradle,     &spring,
    &work,       &orbits,  &gas,         &flow,        &fields,   &maxwell,    &optics,
    &relativity, &duality, &schrodinger, &young,       &foucault, &rutherford, &sternGerlach};
inline const Guide* find(std::string_view path) {
    auto name = path.substr(path.find_last_of('/') + 1);
    for (auto guide : all)
        if (guide->binary == name)
            return guide;
    return nullptr;
}
inline const Guide* forTopic(std::string_view path, std::string_view id) {
    if (id == "viscosity")
        return &pipe;
    if (id == "photoelectric")
        return &photons;
    if (id == "interference")
        return &slits;
    return find(path);
}
} // namespace majorana::study
