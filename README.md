# ⚛️ MajoranaLab

[![C++](https://img.shields.io/badge/C++-20-00599C?style=for-the-badge&logo=c%2B%2B&logoColor=white)](https://isocpp.org/)
![License: MIT](https://img.shields.io/badge/License-MIT-blue?style=for-the-badge)
[![Status](https://img.shields.io/badge/Status-Active-success?style=for-the-badge)]()
[![Dependencies](https://img.shields.io/badge/dependencies-SFML%20%7C%20FTXUI%20%7C%20GTest-blue?style=for-the-badge)]()

![handbook](img1.png)
![chapter](img2.png)
![demo_example](img3.png)
![demo_example](img4.png)

> *"The world is made of reality, not appearances."*  
> — Ettore Majorana

**MajoranaLab** is an ambitious, long-term project to map the entire landscape of physics—from classical kinematics to the counter-intuitive world of Quantum Mechanics—into a unified C++ framework. It is a bridge between rigorous mathematical theory and real-time computation.

It combines three things in one repository:

- **A C++ physics library** — header-only, built from scratch, no external dependencies
- **Interactive 2D simulations** — visual demos built with SFML
- **A terminal physics manual** — navigate topics, formulas and derivations from the command line

The project grows alongside the study of physics — every concept studied becomes code in the library, a page in the handbook, and a visual demo.

---

## 📦 What's inside

### `majorana-handbook` — Terminal manual

An interactive TUI (terminal user interface) built with [FTXUI](https://github.com/ArthurSonzogni/FTXUI).  
Browse physics topics organized by chapter, read formulas with derivations, and launch demos directly from the topic page.

```
 MajoranaLab  --  Physics Handbook
──────────────────────────────────────
Chapter I — Kinematics: The Geometry of Motion
  Projectile Motion                    [demo]
  Uniformly Accelerated Motion         [demo]
  Uniform Circular Motion              [demo]
  Uniformly Accelerated Circular Motion[demo]
  Velocity and Acceleration in 2D

Chapter II — Dynamics: Forces and Newton's Laws
  Newton's First Law — Inertia
  Newton's Second Law — F = m·a
  ...
  Work & Kinetic Energy                [demo]
  Simple Harmonic Motion               [demo]
```

**Direct demo integration** — from any topic marked `[demo]`, press `d` to launch the simulation without leaving the handbook.

### `demos/` — Interactive simulations

Press **F1** in any demo to freeze the simulation and open its study guide. Each guide pairs symbols with units, explains the model and suggests an experiment. Press **F1** again to return. The handbook includes the same notes alongside the derivations.

All simulation windows can be resized or maximized. Wide windows place data beside the scene. Narrow windows move panels below it. The scene keeps its aspect ratio. In the eight classical mechanics demos, F11 toggles fullscreen and restores the previous window size.

| Demo | Topic | Key feature |
|------|-------|-------------|
| **ProjectileMotion** | Kinematics | Parabolic trajectories, angle/speed control |
| **UAM** | Kinematics | Free-fall on multiple gravity presets |
| **UniformCircularMotion** | Kinematics | Centripetal force, radius, angular speed |
| **UACM** | Kinematics | Angular acceleration, α/ω plot |
| **InclinedPlane** | Dynamics | Force vectors W/N/fk, static vs kinetic regime |
| **NewtonsCradle** | Dynamics | Elastic collisions, momentum conservation |
| **SpringOscillator** | Dynamics | SHM, phase portrait, damping modes |
| **WorkEnergy** | Dynamics | W_net = ΔEk theorem, live verification |
| **Orbits** | Gravitation | Kepler ellipse, areal velocity, third-body perturbations |
| **Gas** | Thermodynamics | Pressure-volume diagram, heat, work and entropy |
| **Flow** | Fluid dynamics | Venturi pressure and velocity, Reynolds number |
| **Fields** | Static fields | Charge and wire pairs with a moving probe |
| **Maxwell** | Electromagnetic waves | Synchronized electric and magnetic field plots |
| **Optics** | Light | Refraction, total internal reflection and interference |

### Interactive labs

Run from the repository root after building. In the handbook use the arrows to scroll a topic and press `d` to launch its demo. All six labs use Space to pause, R to reset and Esc to exit.

| Executable in `build/demos/Labs/` | Handbook IDs | Controls |
|---|---|---|
| `orbits_demo` | `gravity`, `kepler`, `nbody` | Left/right change initial eccentricity. N toggles a third mass and restarts the orbit. |
| `gas_demo` | `ideal_gas`, `entropy` | 1–4 select isothermal, adiabatic, isobaric or isochoric paths. Left/right set the final volume ratio (temperature ratio at constant volume). |
| `flow_demo` | `venturi`, `viscosity` | Left/right vary throat radius. Up/down change the flow rate. |
| `fields_demo` | `electrostatics`, `magnetostatics` | M switches between charges and wires. S reverses the right source. Left/right vary separation. |
| `maxwell_demo` | `maxwell`, `em_wave` | Left/right set frequency. Up/down change peak field. D reverses propagation. |
| `optics_demo` | `refraction`, `interference` | M switches experiments. S swaps media. Left/right set angle or wavelength. Up/down set index or slit spacing. |

Try `./build/handbook/majorana-handbook show entropy`. Compare isothermal and adiabatic expansion from the same initial state. The gold point marks the start and the green curve shows the path taken.

### `core/` — C++ physics library

The header-only library uses SI units by default.

- `gravity/Orbit.hpp` implements inverse-square forces, escape and orbital speeds, Kepler periods and pairwise N-body velocity Verlet integration. The demo uses normalized units with G = 1. Point masses must stay distinct. Close encounters require smaller time steps.
- `thermal/IdealGas.hpp` models reversible processes at constant molar heat capacity. Positive work leaves the gas and positive heat enters it. Entropy is reported for the gas.
- `fluids/Flow.hpp` covers continuity, Bernoulli pressure, Reynolds number and laminar Poiseuille flow. The Venturi visualization assumes steady incompressible flow without losses. Tracers illustrate relative speeds. The laminar pipe law is a separate calculation.
- `electromagnetism/Fields.hpp` models point charges, infinite straight wires and a harmonic plane wave in vacuum. The wave plots show an analytical solution of Maxwell’s equations. One second of playback represents one nanosecond.
- `optics/Light.hpp` uses Snell’s law and coherent point slits in the far field. Ray markers show propagation, and the fringe display uses false color for relative intensity.

No graphics, no external dependencies — just C++20 and the standard library.

**Kinematics module** (`core/kinematics/`): Particle, Integrator (Euler/Symplectic/RK4), PlaneMotion (URM, UAM, projectile, UCM, UACM).

**Dynamics module** (`core/dynamics/`): Force, Newton's laws, Weight, Friction, InclinedPlane, Spring (SHM), RigidBody2D (with work/energy/power).

---

## 🛠️ Dependencies

| Component | Dependency | How |
|-----------|------------|-----|
| `core/` | none | C++20 stdlib only |
| `tests/` | Google Test | auto-downloaded by CMake |
| `handbook/` | FTXUI | auto-downloaded by CMake |
| `demos/` | SFML 2.5.1 | CMake FetchContent |

```bash
sudo apt install cmake g++ git libgl-dev libx11-dev libxrandr-dev libxcursor-dev libudev-dev libfreetype-dev
```

The first configure downloads SFML, Google Test and FTXUI from GitHub. The build below disables unused audio and network modules.

---

## 🚀 Build

```bash
git clone https://github.com/DevFoxxx/MajoranaLab.git
cd MajoranaLab
cmake -B build -S . -DCMAKE_BUILD_TYPE=Release -DSFML_BUILD_AUDIO=OFF -DSFML_BUILD_NETWORK=OFF
cmake --build build -j4
ctest --test-dir build --output-on-failure --no-tests=error
```

All binaries end up in `build/`. After editing sources, repeat the build and test commands. In the configured MajoranaLab cloud workspace, run `. /workspace/majorana-sdk/activate` first in each shell and use the existing build directory.

---

## ▶️ Running

```bash
# Handbook
./build/handbook/majorana-handbook

# Open a specific topic directly
./build/handbook/majorana-handbook show projectile_motion
./build/handbook/majorana-handbook show work_energy

# Demos
./build/demos/ProjectileMotion/projectile_demo
./build/demos/WorkEnergy/work_energy_demo
./build/demos/SpringOscillator/spring_oscillator_demo
# ...
```

**Handbook navigation:**
- `↑` `↓` — move between topics
- `Enter` — open topic
- `d` — launch associated demo
- `q` / `Esc` — back / quit

---

## 🧪 Tests

```bash
ctest --test-dir build --output-on-failure

# Individual suites
./build/tests/test_PlaneMotion
./build/tests/test_Dynamics
./build/tests/test_Labs
./build/tests/test_Light

# Optional Linux window checks (requires Xvfb, xauth and xdotool)
bash tests/check_window_resize.sh
```

---

## ⚙️ Build options

| Option | Default | Description |
|--------|---------|-------------|
| `MAJORANA_BUILD_TESTS` | ON | Google Test suite |
| `MAJORANA_BUILD_HANDBOOK` | ON | FTXUI terminal handbook |
| `MAJORANA_BUILD_DEMOS` | ON | SFML simulations |

```bash
cmake -B build -DMAJORANA_BUILD_HANDBOOK=OFF   # skip FTXUI download
cmake -B build -DMAJORANA_BUILD_DEMOS=OFF       # skip SFML
cmake -B build -DMAJORANA_BUILD_TESTS=OFF       # skip GTest download
```

---

## 🗺️ Roadmap

### Phase I — Classical Mechanics

| Component | Handbook | Demo | Status |
|-----------|:--------:|:----:|--------|
| Kinematics | ✅ | ✅ | Done |
| Newton's Laws & Dynamics | ✅ | ✅ | Done |
| Work, Energy & Power | ✅ | ✅ | Done |
| Oscillators (SHM) | ✅ | ✅ | Done |
| Gravitation & Orbits | ✅ | ✅ | Done |

### Phase II — Gravity & Thermodynamics

| Component | Handbook | Demo | Status |
|-----------|----------|------|--------|
| Orbital Mechanics (Kepler, N-Body) | `kepler`, `nbody` | `orbits_demo` | Done |
| Thermodynamics & Entropy | `ideal_gas`, `entropy` | `gas_demo` | Done |
| Fluid Dynamics | `venturi`, `viscosity` | `flow_demo` | Done |

### Phase III — Electromagnetism & Light

| Component | Handbook | Demo | Status |
|-----------|----------|------|--------|
| Electrostatics & Magnetostatics | `electrostatics`, `magnetostatics` | `fields_demo` | Done |
| Maxwell's Equations | `maxwell`, `em_wave` | `maxwell_demo` | Done |
| Optics & Wave Theory | `refraction`, `interference` | `optics_demo` | Done |

### Phase IV — Modern & Quantum Physics

| Component | Status |
|-----------|--------|
| Special Relativity | Concept |
| Wave-Particle Duality | Concept |
| Schrödinger Equation | Concept |

---

## 📁 Project structure

```
MajoranaLab/
├── core/
│   ├── math/           Vector2.hpp
│   ├── kinematics/     Particle.hpp, Integrator.hpp, PlaneMotion.hpp
│   ├── gravity/        Orbit.hpp
│   ├── thermal/        IdealGas.hpp
│   ├── electromagnetism/ Fields.hpp
│   ├── optics/         Light.hpp
│   ├── fluids/         Flow.hpp
│   └── dynamics/       Force.hpp, NewtonLaws.hpp, Weight.hpp,
│                       Friction.hpp, InclinedPlane.hpp, Spring.hpp,
│                       RigidBody2D.hpp
├── demos/
│   ├── ProjectileMotion/
│   ├── UAM/
│   ├── UniformCircularMotion/
│   ├── UACM/
│   ├── InclinedPlane/
│   ├── NewtonsCradle/
│   ├── SpringOscillator/
│   ├── WorkEnergy/
│   └── Labs/
├── handbook/
│   ├── chapters/       kinematics.hpp, dynamics.hpp, labs.hpp, light.hpp
│   ├── Topic.hpp
│   ├── TopicRegistry.hpp
│   └── main.cpp
├── tests/
│   ├── test_PlaneMotion.cpp
│   ├── test_Dynamics.cpp
│   ├── test_Labs.cpp
│   └── test_Light.cpp
├── CMakeLists.txt
└── README.md
```

---

## 👤 Author

Personal project — inspired by **Ettore Majorana** (1906–1938?), Italian theoretical physicist.

---

## 📄 License

MIT License — free for personal, educational and commercial use.