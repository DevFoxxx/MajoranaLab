#include "StudyGuide.hpp"
#include "TopicRegistry.hpp"
#include <ftxui/component/component.hpp>
#include <ftxui/component/screen_interactive.hpp>
#include <ftxui/dom/elements.hpp>
#include <iostream>
#include <string>
#include <vector>
#include <cstdlib>
#ifdef MAJORANA_GRAPHICS
#include "Reader.hpp"
#endif

using namespace ftxui;
using namespace majorana::handbook;

static bool graphicsAvailable() {
#ifdef MAJORANA_GRAPHICS
    const auto* display = std::getenv("DISPLAY");
    return display && *display;
#else
    return false;
#endif
}

static void launchDemo(const TopicRegistry& registry, const Topic& topic) {
#ifdef MAJORANA_GRAPHICS
    if (graphicsAvailable()) openReader(registry, &topic, true);
#endif
}

static Element renderHeader() {
    return vbox(
        hbox(
            text(" MajoranaLab") | bold | color(Color::Cyan),
            text("  --  Physics Handbook") | color(Color::White)
        ),
        text(" Inspired by Ettore Majorana (1906-1938?)") | color(Color::BlueLight),
        separator() | color(Color::Cyan)
    );
}

static Element renderFormula(const Formula& f) {
    return vbox(
        hbox(text("  * ") | color(Color::Cyan),
             text(f.name) | bold | color(Color::White)),
        vbox(
            hbox(text("  Formula:    ") | color(Color::BlueLight),
                 paragraph(f.expression) | flex | color(Color::Cyan) | bold),
            hbox(text("  Units:      ") | color(Color::BlueLight),
                 paragraph(f.units) | flex | color(Color::White)),
            text("  Derivation: ") | color(Color::BlueLight),
            paragraph("    " + f.derivation) | color(Color::GrayLight)
        ) | border | color(Color::Cyan),
        text("")
    );
}

void showTopic(const TopicRegistry& reg, const Topic& topic) {
    auto screen = ScreenInteractive::Fullscreen();

    bool has_demo      = graphicsAvailable() && !topic.demo_binary.empty();
    bool demo_launched = false;
    int scroll = 0;

    auto btn_back = Button("  <- Back  ", screen.ExitLoopClosure());
    auto btn_demo = Button(
        "  > Launch Demo  ",
        [&] { launchDemo(reg, topic); demo_launched = true; }
    );

    Component buttons = has_demo
        ? Container::Horizontal({ btn_back, btn_demo })
        : Component(btn_back);

    auto renderer = Renderer(buttons, [&]() -> Element {
        Elements content;
        content.push_back(renderHeader());
        content.push_back(
            hbox(text("  " + topic.icon + "  ") | color(Color::Cyan),
                 text(topic.title) | bold | color(Color::White))
        );
        content.push_back(text(""));
        content.push_back(paragraph("  " + topic.summary) | color(Color::GrayLight));
        content.push_back(separator());

        if (auto guide = majorana::study::forTopic(topic.demo_binary,topic.id)) {
            content.push_back(text("  Parameters and units   /   F1 in the demo") | bold | color(Color::Cyan));
            for (const auto& row : guide->parameters) {
                content.push_back(hbox({
                    text("  " + std::string(row.symbol)) | size(WIDTH, EQUAL, 14) | color(Color::Yellow),
                    text(std::string(row.meaning)) | flex,
                    text(std::string(row.unit) + "  ") | color(Color::Cyan)
                }));
            }
            content.push_back(separator());
            content.push_back(paragraph(std::string(guide->explanation)));
            content.push_back(text("  Try it") | bold | color(Color::Yellow));
            content.push_back(paragraph(std::string(guide->experiment)));
            content.push_back(separator());
        }
        for (const auto& f : topic.formulas)
            content.push_back(renderFormula(f));

        content.push_back(text("  Worked example") | bold | color(Color::Cyan));
        content.push_back(paragraph(topic.example));
        content.push_back(text("  Further reading") | bold | color(Color::Cyan));
        content.push_back(paragraph(topic.reference));
        if (!topic.related.empty()) {
            std::string rel = "  -> See also: ";
            for (size_t i = 0; i < topic.related.size(); ++i) {
                if (auto* next = reg.find(topic.related[i])) rel += next->title;
                if (i + 1 < topic.related.size()) rel += ", ";
            }
            content.push_back(paragraph(rel) | color(Color::GrayDark));
            content.push_back(text(""));
        }

        content.push_back(separator());

        Elements bar;
        bar.push_back(btn_back->Render());
        if (has_demo) {
            bar.push_back(text("   "));
            bar.push_back(btn_demo->Render() | color(Color::Green));
            if (demo_launched)
                bar.push_back(text("   Lab closed") | color(Color::GreenLight));
            else
                bar.push_back(text("   [D] shortcut") | color(Color::GrayDark));
        }
        bar.push_back(text("   Up/Down to scroll"));

        return vbox({vbox(std::move(content)) | focusPositionRelative(0, scroll / 100.f) | yframe | flex, hbox(std::move(bar))})
            | border | color(Color::Cyan)
            | bgcolor(Color::Black)
            | color(Color::White);
    });

    auto catch_ev = CatchEvent(renderer, [&](Event ev) {
        if (ev == Event::ArrowDown) { scroll = std::min(100, scroll + 4); return true; }
        if (ev == Event::ArrowUp) { scroll = std::max(0, scroll - 4); return true; }
        if (ev == Event::Escape || ev == Event::Character('q')) {
            screen.ExitLoopClosure()(); return true;
        }
        if (has_demo && (ev == Event::Character('d') || ev == Event::Character('D'))) {
            launchDemo(reg, topic); demo_launched = true; return true;
        }
        return false;
    });

    screen.Loop(catch_ev);
}

void runMainMenu(const TopicRegistry& reg) {
    bool keep_running = true;
    while (keep_running) {
        auto screen = ScreenInteractive::Fullscreen();

        struct MenuEntry {
            enum Type { Header, Topic, Quit } type;
            std::string label;
            const majorana::handbook::Topic* topic;
        };

        std::vector<MenuEntry> entries;
        int firstExtra = -1;
        for (const auto& ch : reg.chapters()) {
            entries.emplace_back(MenuEntry{MenuEntry::Header, ch.title, nullptr});
            if (ch.extra && firstExtra < 0)
                firstExtra = static_cast<int>(entries.size());
            for (const auto& t : ch.topics) {
                std::string lbl = "  " + t.title;
                if (graphicsAvailable() && !t.demo_binary.empty()) lbl += "  [demo]";
                entries.emplace_back(MenuEntry{MenuEntry::Topic, lbl, &t});
            }
        }
        entries.emplace_back(MenuEntry{MenuEntry::Quit, "  Q  Quit", nullptr});

        auto find_selectable = [&](int start, int dir) -> int {
            int n = (int)entries.size();
            for (int i = start; i >= 0 && i < n; i += dir)
                if (entries[i].type != MenuEntry::Header) return i;
            return -1;
        };

        int  selected     = find_selectable(0, 1);
        if (selected == -1) selected = 0;

        bool quit = false;
        const Topic* topic_to_open = nullptr;

        auto renderer = Renderer([&]() -> Element {
            Elements lines;
            for (size_t i = 0; i < entries.size(); ++i) {
                const auto& e = entries[i];
                if (e.type == MenuEntry::Header) {
                    lines.push_back(text(e.label) | color(Color::GrayDark) | bold);
                } else {
                    auto line = text(e.label);
                    if ((int)i == selected)
                        line = line | color(Color::Cyan) | inverted | focus;
                    else
                        line = line | color(Color::White);
                    lines.push_back(line);
                }
            }
            return vbox({
                renderHeader(),
                text(graphicsAvailable() ? "  Arrows  Navigate    Enter  Read    X  Extra    D  Experiment    Q  Quit" : "  Arrows  Navigate    Enter  Read    X  Extra    Q  Quit")
                    | color(Color::GrayDark),
                separator(),
                vbox(lines) | yframe | vscroll_indicator | size(HEIGHT, LESS_THAN, 40),
                separator(),
                text(graphicsAvailable() ? "  [demo] = interactive simulation available" : "  Terminal edition") | color(Color::GrayDark)
            }) | border | bgcolor(Color::Black);
        });

        renderer |= CatchEvent([&](Event ev) {
            if (firstExtra >= 0 && (ev == Event::Character('x') || ev == Event::Character('X'))) {
                selected = firstExtra;
                return true;
            }
            if (ev == Event::ArrowUp) {
                int ni = find_selectable(selected - 1, -1);
                if (ni != -1) selected = ni;
                return true;
            }
            if (ev == Event::ArrowDown) {
                int ni = find_selectable(selected + 1, 1);
                if (ni != -1) selected = ni;
                return true;
            }
            if (ev == Event::Return) {
                const auto& e = entries[selected];
                if (e.type == MenuEntry::Topic) {
                    topic_to_open = e.topic;
                    screen.ExitLoopClosure()();
                } else if (e.type == MenuEntry::Quit) {
                    quit = true;
                    screen.ExitLoopClosure()();
                }
                return true;
            }
            if (ev == Event::Character('d') || ev == Event::Character('D')) {
                const auto& e = entries[selected];
                if (e.type == MenuEntry::Topic && e.topic && !e.topic->demo_binary.empty())
                    launchDemo(reg, *e.topic);
                return true;
            }
            if (ev == Event::Character('q') || ev == Event::Character('Q')
                || ev == Event::Escape) {
                quit = true;
                screen.ExitLoopClosure()();
                return true;
            }
            return false;
        });

        screen.Loop(renderer);

        if (quit) {
            keep_running = false;
        } else if (topic_to_open) {
            showTopic(reg, *topic_to_open);
        }
    }
}

int main(int argc, char* argv[]) {
    TopicRegistry reg;
    int i = 1;
    const bool terminal = i < argc && std::string_view(argv[i]) == "--terminal";
    if (terminal) ++i;
    const Topic* initial = nullptr;
    if (i < argc) {
        const std::string_view cmd = argv[i++];
        if ((cmd == "list" && i == argc) || (cmd == "search" && i + 1 == argc)) {
            for (auto* t : reg.search(cmd == "list" ? "" : argv[i]))
                std::cout << t->id << "\t" << t->title << "\n";
            return 0;
        }
        if (cmd != "show" || i + 1 != argc) {
            std::cerr << "Usage: majorana-handbook [--terminal] [show ID | list | search QUERY]\n";
            return cmd == "--help" ? 0 : 2;
        }
        initial = reg.find(argv[i]);
        if (!initial) {
            std::cerr << "Topic not found: " << argv[i] << "\n";
            return 2;
        }
    }
#ifdef MAJORANA_GRAPHICS
    if (!terminal && graphicsAvailable()) return openReader(reg, initial);
#endif
    if (initial) showTopic(reg, *initial);
    else runMainMenu(reg);
    return 0;
}
