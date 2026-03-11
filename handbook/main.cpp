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
            text(" A  ") | color(Color::Cyan),
            text("MajoranaLab") | bold | color(Color::White),
            text("  --  Physics Handbook") | color(Color::GrayLight)
        ),
        text(" Inspired by Ettore Majorana (1906-1938?)") | color(Color::GrayDark),
        separator()
    );
}

static Element renderFormula(const Formula& f) {
    return vbox(
        hbox(text("  * ") | color(Color::Yellow),
             text(f.name) | bold | color(Color::Yellow)),
        vbox(
            hbox(text("  Formula:    ") | color(Color::GrayLight),
                 text(f.expression) | color(Color::Cyan) | bold),
            hbox(text("  Units:      ") | color(Color::GrayLight),
                 text(f.units) | color(Color::Green)),
            text("  Derivation: ") | color(Color::GrayLight),
            text("    " + f.derivation) | color(Color::White)
        ) | border,
        text("")
    );
}

void showTopic(const Topic& topic) {
    auto screen = ScreenInteractive::Fullscreen();

    bool has_demo     = !topic.demo_binary.empty();
    bool demo_launched = false;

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
        content.push_back(hbox(std::move(bar)));

        return vbox(std::move(content)) | border;
    });

    auto catch_ev = CatchEvent(renderer, [&](Event ev) {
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
    auto screen = ScreenInteractive::Fullscreen();
    const auto& topics = reg.all();

    std::vector<std::string> entries;
    for (const auto& t : topics) {
        std::string e = "  " + t.icon + "  " + t.title;
        if (!t.demo_binary.empty()) e += "  [demo]";
        entries.push_back(e);
    }
    entries.push_back("  X  Quit");

    int  selected = 0;
    bool quit     = false;
    auto menu     = Menu(&entries, &selected);

    auto component = CatchEvent(menu, [&](Event ev) {
        if (ev == Event::Return) {
            if (selected < (int)topics.size()) {
                screen.ExitLoopClosure()();
                showTopic(topics[selected]);
                return true;
            }
            quit = true;
            screen.ExitLoopClosure()();
            return true;
        }
        if (ev == Event::Character('d') &&
            selected < (int)topics.size() &&
            !topics[selected].demo_binary.empty())
        {
            launchDemo(topics[selected].demo_binary);
            return true;
        }
        if (ev == Event::Character('q') || ev == Event::Escape) {
            quit = true; screen.ExitLoopClosure()(); return true;
        }
        return false;
    });

    auto renderer = Renderer(component, [&]() -> Element {
        return vbox(
            renderHeader(),
            text("  arrows: navigate  |  Enter: open  |  D: launch demo  |  q: quit")
                | color(Color::GrayDark),
            separator(),
            menu->Render() | frame | flex,
            separator(),
            text("  [demo] = interactive simulation available") | color(Color::GrayDark)
        ) | border;
    });

    screen.Loop(renderer);
    if (!quit) runMainMenu(reg);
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
