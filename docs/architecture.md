# Architecture and validation

## How the project evolved

| Revision | What the review found | Design decision |
| --- | --- | --- |
| `4e44ee1` | The initial kinematics release separated a header-only engine, a terminal handbook and SFML programs. | Keep physics usable from a standalone C++20 translation unit. |
| `8454959` and `1dbd6f4` | Dynamics and work added editable conditions, live substitutions, force diagrams, energy bars and histories. The work scene wrapped position at a screen boundary. | Keep the quantitative displays. Change the viewing scale as the block travels so position and spring energy stay continuous. |
| `d586fbc` | Study guides and resizable panels improved navigation. The terminal reader still started external processes, and the orbital lab used normalized units. | Preserve original executable names and the FTXUI reader. Add shared in-process pages and a physical orbital scale. |
| `02b2c15` | Fields, waves and optics shared an efficient drawing interface. Their analytical results offered few independent numerical comparisons. | Reuse that drawing interface, with comparisons against finite differences, flux integrals, a staggered grid and finite apertures. |

## Boundaries

* `core/` contains header-only physics. The public CMake interface target is `majorana_core`. No SFML, FTXUI, graphics context or test library is required by these headers.
* `handbook/chapters/` contains lessons. Each stable ID has a summary, named formulas with units and derivations, a numerical example, references, related IDs and a path to an experiment. `TopicRegistry` owns the content for the lifetime of the reader. Both readers use the same registry and guides.
* `Chapter::extra` marks the famous experiments collection in both readers. The graphical index filters the existing topic pointers and keeps the selection when a lab returns. Following a link to a regular lesson restores the full index. The terminal shortcut jumps to the first experiment. Chapter titles are searchable through the same registry.
* `demos/CMakeLists.txt` registers pages with `majorana_demo` and generates `Pages.inc` from that list. Each source implements `run_<binary>(sf::RenderWindow&, std::string_view)` in `majorana_pages`. The graphical reader calls the entry point with the lesson ID. The small standalone launcher calls it with an empty ID. The paths in lessons are identifiers for dispatch. No command shell executes them.
* `handbook/Reader.cpp` owns the graphical window. During an experiment the page handles events and drawing on that window. Esc unwinds the page to the existing selection, reading history and scroll offset. A window close event exits the application. SFML recreates the native surface when switching fullscreen mode. The former window size is restored on return. The reader refreshes during idle periods to handle X11 exposure after a move.
* `demos/Layout.hpp` fits separate clipped views into the available pixels. Mechanics keeps the dedicated controls and analytics panels. The other labs share `Labs/Lab.hpp`, which stacks scene and readouts on tall displays. `Playback.hpp`, `Plot.hpp` and `GuideView.hpp` provide common time controls, scaled plots and parameter notes.
* The terminal reader can run without SFML. When a display is available, a terminal request for an experiment enters a synchronous graphics session and returns to FTXUI on exit. Only the graphical reader can put text and graphics on the same surface.

## Library example

```cpp
#include "kinematics/PlaneMotion.hpp"
#include <iostream>
#include <numbers>

int main() {
    const double elevation = std::numbers::pi / 4;
    std::cout << majorana::projectile::range(50., elevation, 9.81) << " m\n";
}
```

Save the example as `range.cpp` and run `c++ -std=c++20 -Icore range.cpp -o range`. The expected range is about 254.84 m.

## Validation

| Build | Checks |
| --- | --- |
| Default | The CTest targets cover the physics modules, lesson relationships, input control state, command-line search and invalid topic IDs. |
| `-DMAJORANA_BUILD_DEMOS=OFF` | Builds a terminal reader without SFML. Runs the same physics and handbook tests. Playback is compiled only with graphics. |
| All three optional components disabled | Configures the library without any downloads. Compile an example to exercise the interface target's headers. |

Run the commands in the [README](../README.md) from the root of the source tree. The GUI scripts accept a build directory as the first argument. They run separately from CTest so the physics suites can run without an X server.

* `check_handbook.sh` enumerates lessons through the command line, checks their window titles and verifies the same window ID on entry and return. It also checks a search in portrait mode, navigation within Extra and the return to the full index.
* `check_window_resize.sh` runs every standalone demo at 1440×820, 720×1080, 640×360 and 1024×768. It sends playback, preset, guide and reset commands and verifies fullscreen and restored geometry.
* Geometry checks cannot establish whether a plot is legible or a formula is correct. Inspect representative scenes, compare the readouts against the [model checks](models.md) and review any new derivation independently. Small windows scale the entire panel, which reduces text size.

When adding an experiment, register the source and standalone name together, add the lesson and its guide, and exercise both dispatch paths. Add a physical reference case and a boundary or convergence test alongside the model.
