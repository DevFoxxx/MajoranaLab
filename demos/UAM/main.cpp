#include "../GuideView.hpp"
#include <iostream>
// =============================================================
//  MajoranaLab :: demos/UAM/main.cpp
//
//  Uniformly Accelerated Motion — Free Fall Simulator
//
//  Drop up to 4 bodies simultaneously, each with its own
//  custom gravity g. Compare trajectories side by side.
//
//  Controls:
//    1-4         — select active slot
//    G / Shift+G — increase / decrease g of selected slot (0.1 step)
//    V / Shift+V — increase / decrease v₀ of selected slot (1 m/s)
//    Space       — launch all / reset all
//    R           — reset selected slot to defaults
//    L + 1-7     — apply gravity preset to selected slot
//                  (1=Moon 2=Mars 3=Earth 4=Jupiter 5=Saturn 6=Sun 7=Neutron)
//    F11         — fullscreen
//    Escape      — quit
// =============================================================

#include <SFML/Graphics.hpp>
#include "core/kinematics/PlaneMotion.hpp"
#include "core/kinematics/Particle.hpp"
#include "core/kinematics/Integrator.hpp"
#include <cmath>
#include <numbers>
#include <sstream>
#include <iomanip>
#include <vector>
#include <array>

namespace {

using namespace majorana;

// ── Gravity presets ───────────────────────────────────────────
struct GPreset { const char* name; double g; sf::Color color; };
static const std::array<GPreset,7> PRESETS = {{
    { "Moon",    1.62f,   sf::Color(180,180,200) },
    { "Mars",    3.71f,   sf::Color(255,120,80)  },
    { "Earth",   9.81f,   sf::Color(80,220,120)  },
    { "Jupiter", 24.79f,  sf::Color(255,200,80)  },
    { "Saturn",  10.44f,  sf::Color(200,160,100) },
    { "Sun",     274.0f,  sf::Color(255,240,100) },
    { "Extreme", 1.0e12, sf::Color(100,220,255) },
}};

std::string value(double x, int digits=2) {
    std::ostringstream result;
    result << (std::abs(x)>=1e5 || (x!=0 && std::abs(x)<.01) ? std::scientific : std::fixed)
           << std::setprecision(digits) << x;
    return result.str();
}

// ── Body ──────────────────────────────────────────────────────
struct Body {
    double g     = 9.81f;
    float v0     = 0.0f;
    float y      = 0.0f;
    float vy     = 0.0f;
    double time   = 0.0f;
    float finalY = 0.0f;
    double finalT = 0.0f;
    double finalV = 0.0f;
    bool  active  = true;
    bool  landed  = false;
    sf::Color color;
    std::vector<sf::Vector2f> trail;
};

// ── Camera ────────────────────────────────────────────────────
struct Camera {
    float offsetX;
    float offsetY;
    float scale;
    sf::Vector2f toScreen(float wx, float wy) const {
        return { offsetX + wx, offsetY + wy * scale };
    }
};

// ── HUD ───────────────────────────────────────────────────────
void drawHUD(sf::RenderWindow& win, const sf::Font& font,
             const std::array<Body,4>& bodies, int selected,
             bool launched, bool waitingPreset) {

    sf::RectangleShape panel({310.f, 460.f});
    panel.setFillColor(ui::controlPanel);
    panel.setOutlineColor(ui::border);
    panel.setOutlineThickness(1);
    panel.setPosition(15,15);
    win.draw(panel);

    auto txt = [&](const std::string& s, float x, float y,
                   sf::Color col, int sz=14) {
        ui::fittedText(win,font,s,x,y,315-x,sz,col);
    };

    float x=25, y=22;
    txt("MajoranaLab", x, y, ui::accent, 17); y+=28;
    txt("Free Fall / UAM Comparator", x, y, ui::secondary, 13); y+=22;

    sf::RectangleShape sep({270,1});
    sep.setFillColor(ui::border);
    sep.setPosition(x,y); win.draw(sep); y+=10;

    for (int i=0; i<4; ++i) {
        const auto& b = bodies[i];
        bool sel = (i == selected);
        sf::Color hdr = sel ? sf::Color(255,220,50) : sf::Color(180,180,200);

        std::ostringstream ss;
        ss << "[" << (i+1) << "]";
        if (sel) ss << " ◄";
        txt(ss.str(), x, y, hdr, 14);

        ss.str("");
        ss << "  g=" << value(b.g)
           << "  v0=" << value(b.v0,1) << " m/s";
        txt(ss.str(), x+30, y, b.color, 13); y+=18;

        if (launched) {
            ss.str("");
            if (b.landed) {
                ss << "  LANDED  t=" << std::fixed << std::setprecision(2)
                   << value(b.finalT) << "s  y=" << std::setprecision(1)
                   << b.finalY << "m  v=" << std::setprecision(1)
                   << value(b.finalV,1) << "m/s";
                txt(ss.str(), x, y, sf::Color(255,180,80), 11); y+=14;
            } else if (b.active) {
                float vy_now = b.v0 + b.g * b.time;
                ss << "  t=" << std::fixed << std::setprecision(2) << b.time
                   << "s  y=" << std::setprecision(1) << b.y
                   << "m  v=" << std::setprecision(1) << vy_now << "m/s";
                txt(ss.str(), x, y, sf::Color(180,255,180), 11); y+=14;
            }
        }
        y+=5;
    }

    sep.setPosition(x,y); win.draw(sep); y+=10;

    auto hint = [&](const std::string& s, float yy, sf::Color c=ui::secondary) {
        txt(s, x, yy, c, 11);
    };
    hint("1-4: select slot", y); y+=14;
    hint("G/Shift+G: gravity +/-0.1", y); y+=14;
    hint("V/Shift+V: v0 +/-1 m/s", y); y+=14;
    hint("Space: launch / reset", y); y+=14;
    hint("R: reset selected to Earth", y); y+=14;
    hint("F11   Fullscreen", y); y+=18;

    if (waitingPreset)
        hint("Press 1-7 for preset...", y, sf::Color(255,220,50));
    else
        hint("L: apply gravity preset", y);
}

// ── Analytics ─────────────────────────────────────────────────
void drawAnalytics(sf::RenderWindow& win, const sf::Font& font,
                   const std::array<Body,4>& bodies, bool launched) {
    float pw=460.f, ph=340.f;
    float px=15.f, py=15;

    sf::RectangleShape bg({pw,ph});
    bg.setFillColor(ui::dataPanel);
    bg.setOutlineColor(ui::border);
    bg.setOutlineThickness(1);
    bg.setPosition(px,py);
    win.draw(bg);

    auto txt = [&](const std::string& s, float x, float y,
                   sf::Color col, int sz=13) {
        ui::fittedText(win,font,s,x,y,px+pw-x-8,sz,col);
    };

    float x=px+15, y=py+15;
    std::ostringstream ss;

    txt("PHYSICS ANALYTICS — UAM / Free Fall", x, y, sf::Color(150,255,150), 16); y+=30;
    txt("Equations of motion (downward y):", x, y, ui::gold, 14); y+=20;
    txt("v(t) = v0 + g*t", x+10, y, sf::Color(200,200,200)); y+=16;
    txt("y(t) = v0*t + 1/2 * g * t^2", x+10, y, sf::Color(200,200,200)); y+=16;
    txt("v^2  = v0^2 + 2*g*y", x+10, y, sf::Color(200,200,200)); y+=22;

    sf::RectangleShape sep({pw-30,1});
    sep.setFillColor(sf::Color(80,80,80));
    sep.setPosition(x,y); win.draw(sep); y+=10;

    txt("Values (persist after landing):", x, y, ui::gold, 14); y+=18;

    if (!launched) {
        txt("  -- launch to see values --", x+10, y, ui::secondary);
        return;
    }

    for (int i=0; i<4; ++i) {
        const auto& b = bodies[i];
        double t_show  = b.landed ? b.finalT : b.time;
        float vy_show = b.landed ? b.finalV : (b.v0 + b.g * b.time);
        float y_show  = b.landed ? b.finalY : b.y;

        ss.str("");
        ss << "[" << (i+1) << "] g=" << value(b.g)
           << "  t=" << value(t_show)
           << "s  y=" << value(y_show,1)
           << "m  v=" << value(vy_show,1) << "m/s";
        if (b.landed) ss << " [LANDED]";
        txt(ss.str(), x+10, y, b.color, 12); y+=16;
    }
}

// ── Gravity legend (interactive) ──────────────────────────────
void drawGravityLegend(sf::RenderWindow& win, const sf::Font& font,
                       bool waitingPreset, int selected,
                       const std::array<Body,4>& bodies) {
    float lx=15, ly=530.f;
    float pw=310.f, ph=200.f;

    sf::RectangleShape bg({pw,ph});
    bg.setFillColor(ui::controlPanel);
    bg.setOutlineColor(waitingPreset ? sf::Color(255,220,50) : ui::border);
    bg.setOutlineThickness(1);
    bg.setPosition(lx,ly);
    win.draw(bg);

    auto ltxt = [&](const std::string& s, float x, float y,
                    sf::Color col, int sz=12) {
        ui::fittedText(win,font,s,x,y,lx+300-x,sz,col);
    };

    std::string title = waitingPreset
        ? "SELECT PRESET (press 1-7):"
        : "GRAVITY  /  L selects   (7 idealized)";
    ltxt(title, lx+10, ly+6, waitingPreset ? sf::Color(255,220,50) : sf::Color(150,200,255), 12);

    double curG = bodies[selected].g;

    for (int i=0; i<7; ++i) {
        const auto& p = PRESETS[i];
        bool match = (std::abs(curG - p.g) < 0.01f);
        std::ostringstream ss;
        ss << "[" << (i+1) << "] " << std::left << std::setw(8) << p.name
           << ": " << value(p.g) << " m/s2";
        if (match) ss << " ◄";
        sf::Color col = waitingPreset
            ? sf::Color(p.color.r, p.color.g, p.color.b, 255)
            : sf::Color(p.color.r, p.color.g, p.color.b, match ? 255 : 160);
        ltxt(ss.str(), lx+10, ly+24+i*22, col);
    }
}

// ─────────────────────────────────────────────────────────────
const float GROUND_Y = 130.0f;

} // namespace

int run_uam_demo(sf::RenderWindow& window, std::string_view topic) {
    const unsigned W=1200;
    ui::Fullscreen fullscreenMode;
    sf::Font font;
    ui::loadFont(font);

    float scale = 5.0f;
    float topY  = 80.0f;

    std::array<sf::Color,4> colors = {
        sf::Color(80,180,255),
        sf::Color(80,220,120),
        sf::Color(255,180,50),
        sf::Color(220,80,220)
    };

    std::array<Body,4> bodies;
    for (int i=0; i<4; ++i) {
        bodies[i].color = colors[i];
        bodies[i].g     = 9.81f;
        bodies[i].v0    = 0.0f;
        bodies[i].active = true;
    }

    // Columns centered between the two side panels (HUD=330px, Analytics=475px)
    auto rebuildCams = [&](std::array<Camera,4>& cams) {
        float winW    = (float)W;
        float areaX0  = 340.0f;                      // right edge of HUD panel
        float areaX1  = winW - 490.0f;               // left edge of analytics panel
        float areaW   = areaX1 - areaX0;
        float spacing = areaW / 4.0f;
        for (int i=0; i<4; ++i)
            cams[i] = { areaX0 + spacing*(i+0.5f), topY, scale };
    };

    std::array<Camera,4> cams;
    rebuildCams(cams);

    int  selected     = 0;
    bool launched     = false;
    bool waitingPreset = false;

    bool showGuide = false;
    ui::Playback playback;
    sf::Clock clock;

    auto resetAll = [&]() {
        launched = false;
        for (auto& b : bodies) {
            b.y=0; b.vy=b.v0; b.time=0;
            b.finalY=0; b.finalT=0; b.finalV=0;
            b.trail.clear();
            b.active=true; b.landed=false;
        }
        clock.restart();
    };

    auto preset = [&](int index) {
        for(int i=0;i<4;++i){
            bodies[i].g = index == 1 ? 9.81f : PRESETS[i].g;
            bodies[i].v0 = index == 0 ? 0.f : index == 1 ? i*10.f : 15.f;
        }
        waitingPreset=false;
        resetAll();
        launched=true;
    };

    while (window.isOpen()) {
        sf::Event ev;
        while (window.pollEvent(ev)) {
            if (ev.type == sf::Event::KeyPressed && ev.key.code == sf::Keyboard::F1) {
                showGuide = !showGuide;
                clock.restart();
                continue;
            }
            if (showGuide && ev.type == sf::Event::KeyPressed && ev.key.code != sf::Keyboard::Escape)
                continue;
            if (ev.type == sf::Event::Closed) {
                window.close();
                return 0;
            }
            if (ev.type == sf::Event::KeyPressed && playback.handle(ev.key.code, preset)) continue;
            if (ev.type == sf::Event::KeyPressed) {
                auto& sel = bodies[selected];

                // Preset selection mode
                if (waitingPreset && ev.key.code != sf::Keyboard::Escape) {
                    int idx = -1;
                    if (ev.key.code == sf::Keyboard::Num1) idx=0;
                    else if (ev.key.code == sf::Keyboard::Num2) idx=1;
                    else if (ev.key.code == sf::Keyboard::Num3) idx=2;
                    else if (ev.key.code == sf::Keyboard::Num4) idx=3;
                    else if (ev.key.code == sf::Keyboard::Num5) idx=4;
                    else if (ev.key.code == sf::Keyboard::Num6) idx=5;
                    else if (ev.key.code == sf::Keyboard::Num7) idx=6;
                    if (idx >= 0 && !launched) {
                        sel.g = PRESETS[idx].g;
                    }
                    waitingPreset = false;
                    break;
                }

                switch (ev.key.code) {
                    case sf::Keyboard::Escape: return 0;

                    case sf::Keyboard::Num1: selected=0; break;
                    case sf::Keyboard::Num2: selected=1; break;
                    case sf::Keyboard::Num3: selected=2; break;
                    case sf::Keyboard::Num4: selected=3; break;

                    case sf::Keyboard::G:
                        if (!launched) {
                            if (ev.key.shift) sel.g = std::max(sel.g-0.1, 0.1);
                            else              sel.g = std::min(sel.g+0.1, 1e12);
                        } break;

                    case sf::Keyboard::V:
                        if (!launched) {
                            if (ev.key.shift) sel.v0 = std::max(sel.v0-1.0f, 0.0f);
                            else              sel.v0 = std::min(sel.v0+1.0f, 100.0f);
                        } break;

                    case sf::Keyboard::L:
                        if (!launched) waitingPreset = true;
                        break;

                    case sf::Keyboard::Space:
                        if (!launched) {
                            launched = true;
                            for (auto& b : bodies) {
                                b.y=0; b.vy=b.v0; b.time=0;
                                b.finalY=0; b.finalT=0; b.finalV=0;
                                b.trail.clear();
                                b.active=true; b.landed=false;
                            }
                            clock.restart();
                        } else resetAll();
                        break;

                    case sf::Keyboard::R:
                        sel.g=9.81f; sel.v0=0.0f; resetAll();
                        break;

                    case sf::Keyboard::F11:
                        fullscreenMode.toggle(window, "MajoranaLab — Free Fall / UAM");
                        break;

                    default: break;
                }
            }
        }
        if (showGuide) {
            ui::drawGuide(window, font, majorana::study::fall);
            continue;
        }


        if (playback.stepping) launched = true;
        float dt = playback.tick(clock);

        if (launched && dt > 0) {
            for (int i=0; i<4; ++i) {
                auto& b = bodies[i];
                if (!b.active) continue;
                const double hit = majorana::uam::fallTime(GROUND_Y, b.v0, b.g);
                b.time = std::min(b.time + dt, hit);
                b.vy = b.v0 + b.g * b.time;
                b.y = b.time * (b.v0 + 0.5 * b.g * b.time);
                b.trail.push_back(cams[i].toScreen(0, b.y));
                if (b.trail.size() > 600) b.trail.erase(b.trail.begin());
                if (b.time >= hit) {
                    b.y      = GROUND_Y;
                    b.active = false;
                    b.landed = true;
                    b.finalY = GROUND_Y;
                    b.finalT = b.time;
                    b.finalV = b.v0 + b.g * b.time;
                }
            }
        }

        // ── Draw ─────────────────────────────────────────────
        window.clear(ui::background);
        ui::Layout layout(window, {300, 0, 450, 760}, {340, 760}, {490, 420});

        // Ground line (full width)
        float groundScreen = topY + GROUND_Y * scale;
        float winW = (float)W;
        sf::Vertex gline[] = {
            { {0.f, groundScreen}, sf::Color(100,80,50) },
            { {winW, groundScreen}, sf::Color(100,80,50) }
        };
        window.draw(gline, 2, sf::Lines);

        // Ground label
        sf::Text glbl("y = " + std::to_string((int)GROUND_Y) + " m", font, 11);
        glbl.setFillColor(sf::Color(100,80,50));
        glbl.setPosition(640, groundScreen + 3);
        window.draw(glbl);

        // Columns
        for (int i=0; i<4; ++i) {
            float cx = cams[i].offsetX;

            // Dashed guide
            for (float yy=topY; yy<groundScreen; yy+=14) {
                sf::Vertex v[] = {
                    {{cx, yy},   sf::Color(30,30,42)},
                    {{cx, yy+7}, sf::Color(30,30,42)}
                };
                window.draw(v, 2, sf::Lines);
            }

            // Start marker
            sf::CircleShape s(5);
            s.setFillColor(bodies[i].color);
            s.setOrigin(5,5);
            s.setPosition(cx, topY);
            window.draw(s);

            // g label above start
            std::ostringstream ss;
            ss << "g=" << value(bodies[i].g,1);
            sf::Text gt(ss.str(), font, 12);
            gt.setFillColor(bodies[i].color);
            gt.setOrigin(gt.getLocalBounds().width/2, 0);
            gt.setPosition(cx, topY - 22);
            window.draw(gt);

            // slot number
            sf::Text sn(std::to_string(i+1), font, 11);
            sn.setFillColor(sf::Color(120,120,140));
            sn.setOrigin(sn.getLocalBounds().width/2, 0);
            sn.setPosition(cx, topY - 38);
            window.draw(sn);
        }

        // Trails + bodies
        for (int i=0; i<4; ++i) {
            auto& b = bodies[i];
            for (size_t j=1; j<b.trail.size(); ++j) {
                float a = 255.0f * j / b.trail.size();
                sf::Vertex line[] = {
                    {b.trail[j-1], sf::Color(b.color.r,b.color.g,b.color.b,(sf::Uint8)(a*0.35f))},
                    {b.trail[j],   sf::Color(b.color.r,b.color.g,b.color.b,(sf::Uint8)a)}
                };
                window.draw(line, 2, sf::Lines);
            }

            sf::CircleShape ball(8);
            float by = launched ? b.y : 0.0f;
            sf::Color bc = b.landed ? sf::Color(b.color.r/2, b.color.g/2, b.color.b/2) : b.color;
            ball.setFillColor(bc);
            if (i == selected) {
                ball.setOutlineColor(sf::Color(255,255,255));
                ball.setOutlineThickness(2);
            }
            ball.setOrigin(8,8);
            ball.setPosition(cams[i].toScreen(0, by));
            window.draw(ball);

            // LANDED stamp
            if (b.landed) {
                sf::Text lnd(ui::utf8("✓"), font, 14);
                lnd.setFillColor(sf::Color(255,180,80));
                lnd.setPosition(cams[i].toScreen(0, GROUND_Y).x + 10,
                                groundScreen - 20);
                window.draw(lnd);
            }
        }

        layout.showControls();
        drawGravityLegend(window, font, waitingPreset, selected, bodies);
        drawHUD(window, font, bodies, selected, launched, waitingPreset);
        layout.showDetails();
        drawAnalytics(window, font, bodies, launched);

        playback.bar(window, font, !topic.empty());
        window.display();
    }
    return 0;
}