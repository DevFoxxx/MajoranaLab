#include "Reader.hpp"
#include "StudyGuide.hpp"
#include "demos/Playback.hpp"
#include <SFML/Graphics.hpp>
#include <functional>
#include <iostream>
#include <string_view>

#define MAJORANA_DEMO(name) int run_##name(sf::RenderWindow&, std::string_view);
#include "Pages.inc"
#undef MAJORANA_DEMO

namespace majorana::handbook {
namespace {
using namespace sf;
using K = sf::Keyboard;

int experiment(RenderWindow& window, const Topic& topic) {
    std::string_view path = topic.demo_binary;
    const auto binary = path.substr(path.find_last_of('/') + 1);
#define MAJORANA_DEMO(name)                                                                        \
    if (binary == #name)                                                                           \
        return run_##name(window, topic.id);
#include "Pages.inc"
#undef MAJORANA_DEMO
    throw std::logic_error("Unknown laboratory: " + topic.demo_binary);
}

const Color ink(12, 20, 35), panel(19, 31, 51), line(45, 64, 88), highlight(30, 53, 79),
    paper(237, 244, 253), secondary(173, 193, 215), mint(83, 226, 194), amber(255, 199, 101),
    azure(116, 188, 253);
const std::string appTitle = "MajoranaLab  /  Physics handbook";

struct Link {
    FloatRect bounds;
    std::function<void()> activate;
};

struct ReadingPosition {
    const Topic* topic;
    float offset;
};

// All hit testing uses the same logical coordinates as drawing. Only the
// article and index scroll. Their viewports never include the fixed controls.
class Reader {
    const TopicRegistry& registry;
    RenderWindow window;
    Font regular, bold;
    std::vector<const Topic*> topics, experiments, results;
    std::vector<Link> links;
    ReadingPosition current;
    std::vector<ReadingPosition> history;
    bool index = true, searching = false, extra = false;
    FloatRect extraButton;
    std::string query;
    float width = 0, height = 0, rail = 0, scale = 1, indexScroll = 0, articleEnd = 0;
    bool reveal = true;
    static constexpr float top = 85, bottom = 50;
    static constexpr float row = 40, chapterHeight = 52;

    void view(float x, float y, float w, float h, float origin = 0) {
        View v(FloatRect(0, origin, w, h));
        v.setViewport({x / width, y / height, w / width, h / height});
        window.setView(v);
    }

    void box(float x, float y, float w, float h, Color fill) {
        RectangleShape r({w, h});
        r.setPosition(x, y);
        r.setFillColor(fill);
        window.draw(r);
    }

    void text(const std::string& value, float x, float y, float w, unsigned pixels, Color color,
              bool strong = true) {
        ui::fittedText(window, strong ? bold : regular, value, x, y, w, pixels, color);
    }

    // Wrap at measured glyph boundaries, including hard breaks and long formula tokens.
    float paragraph(const std::string& value, float x, float y, float w, unsigned pixels,
                    Color color, bool strong = false) {
        const auto& face = strong ? bold : regular;
        auto source = ui::utf8(value);
        const float spacing = face.getLineSpacing(pixels) + 6;
        for (std::size_t first = 0; first < source.getSize();) {
            float used = 0;
            auto last = first, space = first;
            while (last < source.getSize() && source[last] != '\n') {
                if (source[last] == ' ')
                    space = last;
                used += face.getGlyph(source[last], pixels, false).advance;
                if (used > w && last > first) {
                    if (space > first)
                        last = space;
                    break;
                }
                ++last;
            }
            if (y + spacing > current.offset && y < current.offset + height) {
                Text t(source.substring(first, last - first), face, pixels);
                t.setPosition(x, y);
                t.setFillColor(color);
                window.draw(t);
            }
            y += spacing;
            first = last;
            if (first < source.getSize() && source[first] == '\n')
                ++first;
            while (first < source.getSize() && source[first] == ' ')
                ++first;
        }
        return y;
    }

    void choose(const Topic* topic, bool remember = false) {
        if (!topic)
            return;
        if (topic != current.topic) {
            if (remember)
                history.push_back(current);
            current = {topic, 0};
        }
        reveal = true;
    }
    void move(int direction) {
        auto it = std::find(results.begin(), results.end(), current.topic);
        if (it == results.end())
            return;
        if (direction < 0 && it != results.begin())
            choose(*--it);
        if (direction > 0 && ++it != results.end())
            choose(*it);
    }
    void filter() {
        results = extra ? experiments : query.empty() ? topics : registry.search(query);
        if (!results.empty() &&
            std::find(results.begin(), results.end(), current.topic) == results.end())
            choose(results.front());
        indexScroll = 0;
        reveal = true;
    }
    void showIndex(bool onlyExperiments = false) {
        index = true;
        extra = onlyExperiments;
        query.clear();
        searching = false;
        filter();
    }
    void openText() {
        if (results.empty())
            return;
        searching = false;
        index = false;
        query.clear();
        if (extra &&
            std::find(experiments.begin(), experiments.end(), current.topic) == experiments.end())
            extra = false;
        results = extra ? experiments : topics;
        reveal = true;
    }

    void laboratory() {
        if (current.topic->demo_binary.empty() || results.empty())
            return;
        openText();
        window.setTitle(ui::utf8("MajoranaLab  /  " + current.topic->title));
        experiment(window, *current.topic);
        if (window.isOpen()) {
            window.setTitle(appTitle);
            window.setFramerateLimit(60);
            reveal = true;
        }
    }

    void drawIndex() {
        const float h = height - top - bottom;
        view(0, top, rail, h);
        box(0, 0, rail, h, panel);
        float y = 0, selection = 0;
        const Chapter* previous = nullptr;
        struct Row {
            float y;
            const Topic* topic;
            std::string heading;
        };
        std::vector<Row> entries;
        for (const auto& ch : registry.chapters()) {
            for (const auto& t : ch.topics) {
                if (std::find(results.begin(), results.end(), &t) == results.end())
                    continue;
                if (&ch != previous) {
                    previous = &ch;
                    auto name = ch.title.starts_with("Chapter ") ? ch.title.substr(8) : ch.title;
                    entries.push_back({y, nullptr, name.substr(0, name.find(':'))});
                    y += chapterHeight;
                }
                if (&t == current.topic)
                    selection = y;
                entries.push_back({y, &t, {}});
                y += row;
            }
        }
        if (reveal) {
            if (selection < indexScroll + chapterHeight)
                indexScroll = selection - chapterHeight;
            if (selection + row > indexScroll + h)
                indexScroll = selection + row - h;
            reveal = false;
        }
        indexScroll = std::clamp(indexScroll, 0.f, std::max(0.f, y - h));
        for (auto& entry : entries) {
            float start = entry.y - indexScroll;
            if (start + chapterHeight < 0 || start > h)
                continue;
            if (!entry.topic) {
                text(entry.heading, 20, start + 19, rail - 36, 15, azure);
                continue;
            }
            auto topic = entry.topic;
            bool selected = topic == current.topic;
            if (selected) {
                box(0, start, rail, row, highlight);
                box(0, start, 4, row, mint);
            }
            text(topic->title, 22, start + 9, rail - 54, 16, selected ? paper : secondary,
                 selected);
            if (!topic->demo_binary.empty())
                text("›", rail - 24, start + 5, 18, 20, mint);
            links.push_back({{0, top + start, rail, row}, [this, topic] {
                                 choose(topic);
                                 openText();
                             }});
        }
        if (results.empty())
            text("No matching topics", 20, 42, rail - 40, 17, secondary);
        if (y > h)
            box(rail - 3, h * indexScroll / y, 3, h * h / y, azure);
    }

    void drawArticle(float left) {
        const auto& t = *current.topic;
        const float w = width - left, h = height - top - bottom;
        view(left, top, w, h, current.offset);
        const float x = std::max(26.f, (w - 940) / 2), span = w - 2 * x;
        float y = 30;
        auto section = [&](const std::string& caption, Color color) {
            text(caption, x, y, span, 15, color);
            y += 33;
        };
        auto prose = [&](const std::string& value) {
            y = paragraph(value, x, y, span, 18, paper) + 14;
        };
        auto seq = std::find(topics.begin(), topics.end(), &t) - topics.begin() + 1;
        section("LESSON   " + std::to_string(seq) + "   /   " + std::to_string(topics.size()),
                mint);
        y = paragraph(t.title, x, y, span, 31, paper, true) + 12;
        prose(t.summary);
        for (const auto& f : t.formulas) {
            y += 10;
            box(x, y, span, 1, line);
            y += 17;
            y = paragraph(f.name, x, y, span, 19, azure, true) + 10;
            const auto start = y;
            y = paragraph(f.expression, x + 16, y, span - 20, 20, amber, true);
            box(x, start + 2, 3, y - start - 5, amber);
            y = paragraph(f.units, x + 16, y + 2, span - 20, 15, secondary) + 12;
            prose(f.derivation);
        }
        if (!t.example.empty()) {
            section("WORKED EXAMPLE", mint);
            prose(t.example);
        }
        if (auto guide = study::forTopic(t.demo_binary, t.id)) {
            y += 10;
            section("LABORATORY    /    " + std::string(guide->title), mint);
            for (auto& p : guide->parameters) {
                box(x, y, span, 36, panel);
                text(std::string(p.symbol), x + 10, y + 6, span * .20f, 17, mint);
                text(std::string(p.meaning), x + span * .23f, y + 6, span * .53f, 17, paper, false);
                text(std::string(p.unit), x + span * .79f, y + 6, span * .19f, 16, secondary);
                y += 38;
            }
            y += 14;
            prose(std::string(guide->explanation));
            section("TRY IT", amber);
            prose(std::string(guide->experiment));
        }
        if (!t.reference.empty()) {
            section("FURTHER READING", azure);
            y = paragraph(t.reference, x, y, span, 16, secondary) + 22;
        }
        if (!t.related.empty()) {
            section("RELATED LESSONS", mint);
            for (auto& id : t.related)
                if (auto next = registry.find(id)) {
                    text("→  " + next->title, x, y, span, 17, azure);
                    links.push_back({{left + x, top + y - current.offset, span, 32}, [this, next] {
                                         choose(next, true);
                                         openText();
                                     }});
                    y += 34;
                }
        }
        articleEnd = std::max(0.f, y + 38 - h);
        current.offset = std::clamp(current.offset, 0.f, articleEnd);
        if (articleEnd > 0)
            box(w - 5, current.offset + h * current.offset / (articleEnd + h), 5,
                h * h / (articleEnd + h), mint);
    }

    void draw() {
        auto size = window.getSize();
        if (!size.x || !size.y)
            return;
        scale = std::min({1.f, size.x / 620.f, size.y / 410.f});
        width = size.x / scale;
        height = size.y / scale;
        const bool wide = width >= 1050;
        rail = wide ? std::min(400.f, width * .31f) : width;
        links.clear();
        window.clear(ink);
        if (wide || index)
            drawIndex();
        if ((wide || !index) && !results.empty()) {
            const auto linksBeforeArticle = links.size();
            float oldOffset = current.offset;
            drawArticle(wide ? rail : 0);
            // Reflow can shorten a lesson after a resize. Repaint at the
            // clamped offset before the reader goes back to sleep.
            if (oldOffset != current.offset) {
                links.resize(linksBeforeArticle);
                view(0, 0, width, height);
                box(wide ? rail : 0, top, wide ? width - rail : width, height - top - bottom, ink);
                drawArticle(wide ? rail : 0);
            }
        }
        view(0, 0, width, height);
        box(0, 0, width, top - 1, panel);
        box(0, top - 1, width, 1, line);
        float mark = wide ? rail : width * .33f;
        text("MajoranaLab", 20, 14, mark - 35, 25, mint);
        text("PHYSICS   /   HANDBOOK", 21, 50, mark - 34, 12, secondary);
        const float button = wide ? 210 : 165;
        const float extraWidth = wide ? 125 : 90;
        extraButton = {width - button - extraWidth - 32, 20, extraWidth, 43};
        box(extraButton.left, 20, extraWidth, 43, extra ? amber : highlight);
        text(extra ? "X   All" : "X   Extra", extraButton.left + (wide ? 21 : 10), 30,
             extraWidth - (wide ? 32 : 20), 17, extra ? ink : amber);
        box(mark, 20, extraButton.left - mark - 12, 43, ink);
        text(searching ? "/  " + query + "|" : "/    Find a topic", mark + 15, 30,
             extraButton.left - mark - 36, 17, searching ? paper : secondary, false);
        const bool enabled = !results.empty() && !current.topic->demo_binary.empty();
        box(width - button - 20, 20, button, 43, enabled ? mint : line);
        text("D    Open lab   →", width - button - 4, 30, button - 28, 17, ink);
        box(0, height - bottom, width, bottom, panel);
        text(searching ? "Type to search     ↑ ↓  Select     Enter  Read     Esc  Clear"
             : index   ? "↑ ↓  Choose    Enter  Read    D  Lab    /  Search    Q  Quit"
                       : "↑ ↓  Scroll      ← →  Lessons      D  Lab      Esc  Index      Q  Quit",
             22, height - 35, width - 44, 15, secondary);
        window.display();
    }

    void scroll(float delta, bool sidebar) {
        if (sidebar) {
            indexScroll += delta;
            reveal = false;
        } else
            current.offset = std::clamp(current.offset + delta, 0.f, articleEnd);
    }
    void input(const Event& e) {
        if (e.type == Event::Closed) {
            window.close();
            return;
        }
        if (e.type == Event::Resized) {
            reveal = true;
            return;
        }
        if (e.type == Event::MouseWheelScrolled) {
            const auto& m = e.mouseWheelScroll;
            scroll(-m.delta * 55, (width >= 1050 || index) && m.x / scale < rail);
        }
        if (e.type == Event::MouseButtonPressed && e.mouseButton.button == Mouse::Left) {
            float x = e.mouseButton.x / scale, y = e.mouseButton.y / scale;
            if (y < top) {
                if (extraButton.contains(x, y))
                    showIndex(!extra);
                else if (x > width - (width >= 1050 ? 230 : 185))
                    laboratory();
                else {
                    if (!searching || x < (width >= 1050 ? rail : width * .33f))
                        showIndex();
                    searching = x >= (width >= 1050 ? rail : width * .33f);
                }
            } else if (y < height - bottom) {
                for (auto& link : links)
                    if (link.bounds.contains(x, y)) {
                        link.activate();
                        break;
                    }
            }
        }
        if (e.type == Event::TextEntered && searching) {
            auto code = e.text.unicode;
            if (code >= 32 && code < 127 && code != '/' && query.size() < 60) {
                query += char(code);
                filter();
            }
        }
        if (e.type != Event::KeyPressed)
            return;
        auto k = e.key.code;
        if (searching) {
            if (k == K::Escape)
                showIndex();
            if (k == K::BackSpace && !query.empty()) {
                query.pop_back();
                filter();
            }
            if (k == K::Enter)
                openText();
            if (k == K::Up || k == K::Down)
                move(k == K::Down ? 1 : -1);
            return;
        }
        switch (k) {
        case K::X:
            showIndex(!extra);
            break;
        case K::Slash:
            showIndex();
            searching = true;
            break;
        case K::Escape:
            if (index && extra)
                showIndex();
            else if (!history.empty() && !index) {
                current = history.back();
                history.pop_back();
                openText();
            } else if (index)
                window.close();
            else {
                index = true;
                reveal = true;
            }
            break;
        case K::Q:
            window.close();
            break;
        case K::Up:
        case K::Down:
            if (index)
                move(k == K::Down ? 1 : -1);
            else
                scroll(k == K::Down ? 55 : -55, false);
            break;
        case K::Left:
        case K::Right:
            move(k == K::Right ? 1 : -1);
            break;
        case K::PageDown:
        case K::PageUp:
            scroll((height - top - bottom - 36) * (k == K::PageDown ? 1 : -1), index);
            break;
        case K::Home:
            if (index)
                choose(results.front());
            else
                current.offset = 0;
            break;
        case K::End:
            if (index)
                choose(results.back());
            else
                current.offset = articleEnd;
            break;
        case K::Enter:
            openText();
            break;
        case K::D:
            laboratory();
            break;
        default:
            break;
        }
    }

  public:
    Reader(const TopicRegistry& book, const Topic* initial)
        : registry(book), window(VideoMode(1280, 820), appTitle), current{initial, 0} {
        window.setFramerateLimit(60);
        ui::loadFont(regular, "DejaVuSans.ttf");
        ui::loadFont(bold);
        for (auto& chapter : book.chapters())
            for (auto& t : chapter.topics) {
                topics.push_back(&t);
                if (chapter.extra)
                    experiments.push_back(&t);
            }
        if (!initial)
            current.topic = topics.front();
        index = !initial;
        results = topics;
    }
    void run(bool startLab) {
        if (startLab) {
            laboratory();
            return;
        }
        // A window exposed after moving may receive no SFML input event on X11.
        // Refresh slowly while idle, and redraw immediately after navigation.
        Clock refresh;
        draw();
        while (window.isOpen()) {
            Event e;
            bool dirty = false;
            while (window.isOpen() && window.pollEvent(e)) {
                if (e.type == Event::MouseMoved || e.type == Event::KeyReleased)
                    continue;
                input(e);
                dirty = true;
            }
            if (!window.isOpen())
                break;
            if (dirty || refresh.getElapsedTime() >= milliseconds(200)) {
                draw();
                refresh.restart();
            } else {
                sleep(milliseconds(12));
            }
        }
    }
};
} // namespace
int openReader(const TopicRegistry& registry, const Topic* initial, bool startLab) {
    try {
        Reader(registry, initial).run(startLab);
        return 0;
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}
} // namespace majorana::handbook
