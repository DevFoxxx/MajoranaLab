#include "StudyGuide.hpp"
#include "TopicRegistry.hpp"
#include <ftxui/component/component.hpp>
#include <ftxui/component/screen_interactive.hpp>
#include <ftxui/dom/elements.hpp>
#include <iostream>
#include <string>
#include <vector>
#include <filesystem>
#include <unistd.h>

using namespace ftxui;
using namespace majorana::handbook;

static std::string buildRoot() {
    char buf[4096] = {};
    ssize_t len = readlink("/proc/self/exe", buf, sizeof(buf) - 1);
    if (len <= 0) return ".";
    std::filesystem::path exe(buf);
    return exe.parent_path().parent_path().string();
}

static void launchDemo(const std::string& demo_binary) {
    if (demo_binary.empty()) return;
    std::string path = buildRoot() + "/" + demo_binary;
    if (!std::filesystem::exists(path)) path = demo_binary;
    std::system((path + " &").c_str());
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
                 text(f.expression) | color(Color::Cyan) | bold),
            hbox(text("  Units:      ") | color(Color::BlueLight),
                 text(f.units) | color(Color::White)),
            text("  Derivation: ") | color(Color::BlueLight),
            paragraph("    " + f.derivation) | color(Color::GrayLight)
        ) | border | color(Color::Cyan),
        text("")
    );
}

void showTopic(const Topic& topic) {
    auto screen = ScreenInteractive::Fullscreen();

    bool has_demo      = !topic.demo_binary.empty();
    bool demo_launched = false;
    int scroll = 0;

    auto btn_back = Button("  <- Back  ", screen.ExitLoopClosure());
    auto btn_demo = Button(
        "  > Launch Demo  ",
        [&] { launchDemo(topic.demo_binary); demo_launched = true; }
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

        if (auto guide = majorana::study::find(topic.demo_binary)) {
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

        if (!topic.related.empty()) {
            std::string rel = "  -> See also: ";
            for (size_t i = 0; i < topic.related.size(); ++i) {
                rel += topic.related[i];
                if (i + 1 < topic.related.size()) rel += ", ";
            }
            content.push_back(text(rel) | color(Color::GrayDark));
            content.push_back(text(""));
        }

        content.push_back(separator());

        Elements bar;
        bar.push_back(btn_back->Render());
        if (has_demo) {
            bar.push_back(text("   "));
            bar.push_back(btn_demo->Render() | color(Color::Green));
            if (demo_launched)
                bar.push_back(text("   demo launched") | color(Color::GreenLight));
            else
                bar.push_back(text("   [D] shortcut") | color(Color::GrayDark));
        }
        bar.push_back(text("   Up/Down to scroll"));

        return vbox({vbox(std::move(content)) | focusPositionRelative(0, scroll / 10.f) | yframe | flex, hbox(std::move(bar))})
            | border | color(Color::Cyan)
            | bgcolor(Color::Black)
            | color(Color::White);
    });

    auto catch_ev = CatchEvent(renderer, [&](Event ev) {
        if (ev == Event::ArrowDown) { scroll = std::min(10, scroll + 1); return true; }
        if (ev == Event::ArrowUp) { scroll = std::max(0, scroll - 1); return true; }
        if (ev == Event::Escape || ev == Event::Character('q')) {
            screen.ExitLoopClosure()(); return true;
        }
        if (has_demo && ev == Event::Character('d')) {
            launchDemo(topic.demo_binary); demo_launched = true; return true;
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
        for (const auto& ch : reg.chapters()) {
            entries.emplace_back(MenuEntry{MenuEntry::Header, ch.title, nullptr});
            for (const auto& t : ch.topics) {
                std::string lbl = "  " + t.title;
                if (!t.demo_binary.empty()) lbl += "  [demo]";
                entries.emplace_back(MenuEntry{MenuEntry::Topic, lbl, &t});
            }
        }
        entries.emplace_back(MenuEntry{MenuEntry::Quit, "  X  Quit", nullptr});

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
                text("  arrows: navigate  |  Enter: open  |  D: launch demo  |  q: quit")
                    | color(Color::GrayDark),
                separator(),
                vbox(lines) | yframe | vscroll_indicator | size(HEIGHT, LESS_THAN, 40),
                separator(),
                text("  [demo] = interactive simulation available") | color(Color::GrayDark)
            }) | border | bgcolor(Color::Black);
        });

        renderer |= CatchEvent([&](Event ev) {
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
                    launchDemo(e.topic->demo_binary);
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
            showTopic(*topic_to_open);
        }
    }
}

int main(int argc, char* argv[]) {
    TopicRegistry reg;
    if (argc >= 3 && std::string(argv[1]) == "show") {
        const Topic* t = reg.find(argv[2]);
        if (t) showTopic(*t);
        else std::cerr << "Topic not found: " << argv[2] << "\n";
        return 0;
    }
    runMainMenu(reg);
    return 0;
}