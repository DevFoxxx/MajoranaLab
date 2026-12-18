# ⚛️ MajoranaLab

[![C++](https://img.shields.io/badge/C++-20-00599C?style=for-the-badge&logo=c%2B%2B&logoColor=white)](https://isocpp.org/)
[![License](https://img.shields.io/badge/License-MIT-blue?style=for-the-badge)](LICENSE)

MajoranaLab pairs **41 lessons** across nine chapters and an **Extra** collection with **21 interactive physics labs**. Read a derivation, change an initial condition, and compare the prediction with a measurement in the same window. The numerical models are also available as a header-only C++20 library.

![Handbook with a chapter index and a lesson on the Schrödinger equation](img1.png)

## Build and run

Use CMake 3.20 or newer, Git, a C++20 compiler and a working OpenGL driver. Linux graphics use X11 or XWayland. CMake fetches SFML 2.5.1, FTXUI 5.0.0 and GoogleTest 1.14.0 for the enabled targets. Audio and networking are disabled by default.

On Arch Linux, install the development tools and the dependencies of SFML's graphics and window modules. The build uses the pinned SFML 2 sources even on systems that package SFML 3.

```sh
sudo pacman -S --needed base-devel git cmake ninja mesa libglvnd libx11 libxrandr libxcursor libxi freetype2 systemd-libs
```

On Debian or Ubuntu, install the equivalent development packages.

```sh
sudo apt install build-essential git cmake ninja-build libgl1-mesa-dev libx11-dev libxrandr-dev libxcursor-dev libxi-dev libfreetype-dev libudev-dev
```

Run these commands from the repository root. The first configuration needs network access unless the dependency sources are already available.

```sh
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel 4
ctest --test-dir build --output-on-failure --no-tests=error
./build/handbook/majorana-handbook
```

After editing a source file, repeat the build and test commands. In the configured MajoranaLab cloud workspace, run `. /workspace/majorana-sdk/activate` first in each shell and reuse the existing build directory.

### Choose a lesson

```sh
./build/handbook/majorana-handbook list
./build/handbook/majorana-handbook search entropy
./build/handbook/majorana-handbook search extra
./build/handbook/majorana-handbook show young
./build/handbook/majorana-handbook show superposition
./build/handbook/majorana-handbook --terminal show projectile_motion
```

The graphical reader starts when graphics are built and `DISPLAY` is set. Use `--terminal` to select FTXUI explicitly. Without a display the handbook automatically uses the terminal reader. The `list` and `search` commands work without a terminal or display. They print an ID and title per line.

| In the graphical reader | Action |
| --- | --- |
| Click a lesson or select with ↑ ↓ and press Enter | Read the lesson |
| / | Search by chapter, lesson ID, title or summary |
| X or **Extra** | Focus the index on famous experiments. Press X again to return to all lessons. |
| Wheel, ↑ ↓, Page Up/Down, Home/End | Scroll the active pane |
| ← → | Move between lessons |
| D or **Open lab** | Open the experiment for the current topic |
| Esc | Return from a lab, follow reading history back, or return to the index |
| Q | Quit from the reader |

The wide layout keeps the chapter index beside the lesson. Narrow layouts alternate between index and article. In the terminal, navigate with the arrow keys and Enter, then press Q to return. D is available when the graphical labs and a display are available.

## Experiments

**P** pauses or resumes. **.** advances one playback frame and leaves the lab paused. **[** and **]** select 0.25× through 2× speed. **F2** cycles three presets. **F1** shows the current guide and suspends the simulation. **F11** toggles fullscreen. **Esc** returns to the lesson or closes a standalone demo.

Space launches the classical motion experiments. Its action and the reset keys are shown in each lab. In the newer labs Space also toggles pause and R restores the initial configuration. Parameter changes that define a different initial-value problem prepare a fresh run. The [model notes](docs/models.md) describe units, time scales, numerical checks and limits.

![Projectile trajectory with measured velocity and analytical predictions](img2.png)

### Roadmap and controls

Each row describes an implemented teaching model. Several lessons share the same experiment. Opening a lesson such as `viscosity`, `photoelectric` or `interference` selects its corresponding mode.

| Phase I · Classical mechanics | Standalone executable under `build/demos/` | Experiment |
| --- | --- | --- |
| Free fall | `UAM/uam_demo` | Use 1–4 to select a body, G and V to change gravity and initial speed, L then 1–7 for gravity presets. Shift decreases values. |
| Projectile motion | `ProjectileMotion/projectile_demo` | Arrows adjust speed and elevation. G changes gravity, I switches integrator, H and Shift+H change step size. |
| Uniform circular motion | `UniformCircularMotion/ucm_demo` | Arrows change radius and angular speed. Compare the tangent velocity with the inward acceleration. |
| Accelerated circular motion | `UACM/uacm_demo` | ↑ ↓ adjust angular acceleration. R and Shift+R change radius. Backspace resets the run. |
| Contact and friction | `InclinedPlane/inclined_plane_demo` | ↑ ↓ adjust slope. S, K, M, L and G set static friction, kinetic friction, mass, length and gravity. |
| Momentum and collisions | `NewtonsCradle/newtons_cradle_demo` | Pull 1–5 balls from either side with the number keys or Shift. Vary length, mass, angle and restitution with L, M, ↑ ↓ and D. |
| Work, energy and power | `WorkEnergy/work_energy_demo` | Hold ← → to push. K, M, F and B set drive, mass, friction and stiffness. S and T toggle spring and friction. C gives an impulse. Space returns to the origin. |
| Harmonic and damped motion | `SpringOscillator/spring_oscillator_demo` | ← → set displacement. K, M and D vary stiffness, mass and damping. C sets critical damping. |
| Gravitation | `Labs/orbits_demo` | Change eccentricity and semi-major axis to examine the inverse-square force on a bound orbit. |

| Phase II · Gravity and thermodynamics | Under `build/demos/Labs/` | Experiment |
| --- | --- | --- |
| Kepler and N-body motion | `orbits_demo` | M and B vary masses, N adds a third body and H changes the Verlet resolution. |
| Thermodynamics and entropy | `gas_demo` | 1–5 select isothermal, adiabatic, isobaric, isochoric or free expansion. Arrows adjust the target ratio and temperature. N, V, C and H vary amount, volume, heat capacity and quadrature. |
| Fluid dynamics | `flow_demo` | M switches between Venturi and pipe flow. Arrows adjust geometry and flow or pressure drop. D changes density. V, L and H set viscosity, length and quadrature in pipe mode. |

![Orbit with a Kepler reference and conservation checks](img3.png)

| Phase III · Electromagnetism and light | Under `build/demos/Labs/` | Experiment |
| --- | --- | --- |
| Static fields | `fields_demo` | M switches charges and wires. C centres the probe. Q/A and ↑ ↓ change sources, S flips the right source and ← → adjust the gap. |
| Maxwell waves | `maxwell_demo` | Arrows vary frequency and amplitude. D reverses propagation, X moves the probe, N changes the grid and T switches to a time trace. |
| Optics | `optics_demo` | M switches ray and slit views. S swaps media in ray view. Arrows set angle and lower index or wavelength and slit spacing. Q/A adjust the upper index or distance. W/S change slit width. |

| Phase IV · Modern and quantum physics | Under `build/demos/Labs/` | Experiment |
| --- | --- | --- |
| Special relativity | `relativity_demo` | Arrows change signed speed and proper length. M selects electron or proton for the energy calculation. |
| Wave–particle duality | `duality_demo` | M switches electron detection and photoemission. S records the path. Arrows change energy and spacing or wavelength and work function. L changes distance or power. |
| Schrödinger evolution | `schrodinger_demo` | Arrows set mode and well width. W changes occupation, A changes relative phase and G refines the grid. |

![Superposition of two well modes with exact and numerical solutions](img4.png)

### Extra · Famous experiments

Press **X** in the handbook index to reach the collection. Select a lesson and press **D** to open its lab. Use **F1** for the parameter guide and a short experiment. The terminal index also supports **X**. With graphics disabled, all four lessons remain readable.

| Experiment and lesson ID | Under `build/demos/Labs/` | Try it |
| --- | --- | --- |
| Young's double slit · `young` | `young_demo` | Open or close either slit with 1 and 2. Press F four times to turn the bright centre dark, then C to remove coherence. ← → change wavelength, ↑ ↓ separation, W/S width and L screen distance. |
| Foucault's pendulum · `foucault` | `foucault_demo` | Switch between the rotating swing axis and the moving bob with T. ← → change latitude, ↑ ↓ length and A the initial offset. Use F2 to compare Paris, the equator and 45° S. |
| Rutherford's gold foil · `rutherford` | `rutherford_demo` | Use ← → for the signed impact parameter, ↑ ↓ for incident energy and Z for the target element. Pause and press C to examine the closest approach. |
| Stern–Gerlach spin filters · `stern_gerlach` | `stern_gerlach_demo` | Rotate the intermediate analyser with ← →. M passes both measured paths, selects one or bypasses the analyser. ↑ ↓ change the rate and C clears the counts. Compare the bars with the white prediction marks. |

![Young's double slit with wavefronts, the on-axis amplitude sum and the screen profile](img5.png)

## Build options and tests

| CMake option | Default | Effect when disabled |
| --- | --- | --- |
| `MAJORANA_BUILD_DEMOS` | ON | Skip SFML and the experiments. Keep the terminal reader if enabled. |
| `MAJORANA_BUILD_HANDBOOK` | ON | Skip the reader and FTXUI. Standalone labs remain available. |
| `MAJORANA_BUILD_TESTS` | ON | Skip GoogleTest and CTest registration. |

Disable all three options for a dependency-free `majorana_core` interface target. See [architecture and validation](docs/architecture.md) for a C++ example, the build matrix and the history of the integration.

The Linux GUI checks use isolated virtual displays. On Arch install `xorg-server-xvfb xorg-xauth xdotool`. On Debian or Ubuntu install `xvfb xauth xdotool`. A software OpenGL driver such as Mesa is sufficient.

```sh
bash tests/check_handbook.sh build
bash tests/check_window_resize.sh build
```

## Author and license

Personal project inspired by **Ettore Majorana**, Italian theoretical physicist.

The code is available under the [MIT license](LICENSE). The bundled DejaVu fonts retain their [font license](assets/fonts/LICENSE-DejaVu.txt).
