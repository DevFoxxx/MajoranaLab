# ⚛️ MajoranaLab

> *"The world is made of reality, not appearances."*  
> — Ettore Majorana

**MajoranaLab** is an ambitious, long-term project to map the entire landscape of physics—from classical kinematics to the counter-intuitive world of Quantum Mechanics—into a unified C++ framework. It is a bridge between rigorous mathematical theory and real-time computation.
It combines three things in one repository:

- **A C++ physics library** — header-only, built from scratch, no external dependencies
- **Interactive 2D simulations** — visual demos built with SFML
- **A terminal physics manual** — navigate topics, formulas and derivations from the command line

The project grows alongside the study of phisycs — every concept studied becomes
code in the library, a page in the handbook, and a visual demo.

---

## 📦 What's inside

### `majorana-handbook` — Terminal manual

An interactive TUI (terminal user interface) built with [FTXUI](https://github.com/ArthurSonzogni/FTXUI).  
Browse physics topics, read formulas with derivations, search by keyword.

Example:

```
⚛  MajoranaLab  --  Physics Handbook
──────────────────────────────────────
  🎯  Projectile Motion
  ⚡  Uniformly Accelerated Motion
  ⭕  Uniform Circular Motion
  🌀  Uniformly Accelerated Circular Motion
  📐  Velocity and Acceleration in 2D
  ❌  Quit
```

### `demos/` — Interactive simulations

Visual simulations where you can tune parameters in real time and observe
how the physics changes. Each demo shows live equations alongside the animation.

### `core/` — C++ physics library

Header-only library implementing classical mechanics from scratch.
No graphics, no external dependencies — just C++20 and the standard library.

---

## 🛠️ Dependencies

| Component | Dependency | How |
|-----------|------------|-----|
| `core/` | none | C++20 stdlib only |
| `tests/` | Google Test | auto-downloaded by CMake |
| `handbook/` | FTXUI | auto-downloaded by CMake |
| `demos/` | SFML 2.5 | `apt install` |

The only thing you need to install manually:

```bash
sudo apt install cmake g++ git libsfml-dev
```

Google Test and FTXUI are fetched automatically on first build — no manual installation needed.

---

## 🚀 Build

### 1. Clone the repository

```bash
git clone https://github.com/yourusername/MajoranaLab.git
cd MajoranaLab
```

### 2. Configure

```bash
cmake -B build -S . -DCMAKE_BUILD_TYPE=Release
```

First time only, CMake will download Google Test (~30s) and FTXUI (~30s) automatically.

### 3. Compile

```bash
cmake --build build --parallel
```

All binaries end up in `build/`.

---

## ▶️ Running the handbook

```bash
./build/handbook/majorana-handbook
```

**Navigation:**
- `↑` `↓` — move between topics
- `Enter` — open a topic
- `q` or `Esc` — go back / quit

**Direct open from terminal:**
```bash
./build/handbook/majorana-handbook show projectile_motion
./build/handbook/majorana-handbook show uniform_circular_motion
```

---
## 🧪 Running the tests

```bash
cd build && ctest --output-on-failure
```

Run a specific test suite:

```bash
./build/tests/test_PlaneMotion
./build/tests/test_PlaneMotion --gtest_filter="Projectile*"
./build/tests/test_PlaneMotion --gtest_filter="UCM*"
```

---

## ⚙️ Build options

| Option | Default | Description |
|--------|---------|-------------|
| `MAJORANA_BUILD_TESTS` | ON | Google Test suite |
| `MAJORANA_BUILD_HANDBOOK` | ON | FTXUI terminal handbook |
| `MAJORANA_BUILD_DEMOS` | ON | SFML simulations |

Skip a component:

```bash
cmake -B build -DMAJORANA_BUILD_HANDBOOK=OFF   # no TUI, no FTXUI download
cmake -B build -DMAJORANA_BUILD_DEMOS=OFF       # no SFML needed
cmake -B build -DMAJORANA_BUILD_TESTS=OFF       # no GTest download
```

Fastest build (core + demos only):

```bash
cmake -B build -DMAJORANA_BUILD_HANDBOOK=OFF -DMAJORANA_BUILD_TESTS=OFF
cmake --build build --parallel
```

---

## 🗺️ Roadmap

### Handbook topics

| # | Topic | Status |
|---|-------|--------|
| — | Projectile Motion | ✅ Done |
| — | Uniformly Accelerated Motion | ✅ Done |
| — | Uniform Circular Motion | ✅ Done |
| — | Uniformly Accelerated Circular Motion | ✅ Done |
| — | Velocity and Acceleration in 2D | ✅ Done |
| — | Newton's Laws | ⏳ Planned |
| — | Work and Energy | ⏳ Planned |
| — | Oscillators | ⏳ Planned |
| — | Gravitation and Orbits | ⏳ Planned |
| — | Electromagnetism | ⏳ Planned |

### Demos

| Demo | Status |
|------|--------|
| Projectile Motion | ✅ Done |
| Uniform Circular Motion | ✅ Done |
| Spring Oscillator | ⏳ Planned |
| Free Fall comparator | ⏳ Planned |
| Double Pendulum | ⏳ Planned |
| Orbital Mechanics | ⏳ Planned |

---
## 🗺️ Roadmap: The Path to Quantum Reality

MajoranaLab is structured to evolve following the historical and complexity tiers of physics.

### 🏛️ Phase I: Classical Mechanics (Current)
| Topic | Handbook | Demo | Status |
| :--- | :---: | :---: | :--- |
| Kinematics (Projectile, Circular) | ✅ | ✅ | Done |
| Newton's Laws & Dynamics | ⏳ | ⏳ | In Progress |
| Work, Energy & Conservation | ⏳ | ⏳ | Planned |
| Oscillators & Waves | ⏳ | ⏳ | Planned |

### 🌌 Phase II: Gravity & Thermodynamics
| Topic | Handbook | Demo | Status |
| :--- | :---: | :---: | :--- |
| Orbital Mechanics (Kepler, N-Body) | 📅 | 📅 | Future |
| Thermodynamics & Entropy | 📅 | ❌ | Future |
| Fluid Dynamics | 📅 | 📅 | Future |

### ⚡ Phase III: Electromagnetism & Light
| Topic | Handbook | Demo | Status |
| :--- | :---: | :---: | :--- |
| Electrostatics & Magnetostatics | 📅 | 📅 | Future |
| Maxwell's Equations | 📅 | ❌ | Future |
| Optics & Wave Theory | 📅 | 📅 | Future |

### ⚛️ Phase IV: Modern & Quantum Physics
| Topic | Handbook | Demo | Status |
| :--- | :---: | :---: | :--- |
| Special Relativity | 📅 | 📅 | Concept |
| Wave-Particle Duality | 📅 | 📅 | Concept |
| Schrödinger Equation (1D/3D) | 📅 | 📅 | Concept |
| Quantum Computing Basics | 📅 | ❌ | Concept |
---
## 📁 Project structure

```
MajoranaLab/
│
├── core/                        # Header-only C++ physics library
│   ├── math/                    #   Vec2.hpp, Vec3.hpp
│   ├── kinematics/              #   Particle.hpp, Integrator.hpp, PlaneMotion.hpp
│   ├── dynamics/                #   Forces, Torques
│   ├── quantum/                 #   (Planned) Wavefunctions, Complex Math
│   ├── relativity/              #   (Planned) Lorentz transforms
│
├── demos/                       # SFML interactive simulations
│   ├── ProjectileMotion/
│   └── UniformCircularMotion/
│
├── handbook/                    # FTXUI terminal manual
│   ├── chapters/                #   one .hpp file per topic
│   ├── Topic.hpp
│   ├── TopicRegistry.hpp
│   └── main.cpp
│
├── tests/                       # Google Test unit tests
│
├── .github/workflows/ci.yml     # GitHub Actions CI
├── CMakeLists.txt
├── BUILDING.md                  # Detailed build reference
├── README.md
└── LICENSE
```

---

## 👤 Author

Personal project — inspired by **Ettore Majorana** (1906–1938?), Italian theoretical physicist.

---

## 📄 License

MIT License — free for personal, educational and commercial use.