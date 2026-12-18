#include "../GuideView.hpp"
#include "../Plot.hpp"
#include "core/dynamics/Cradle.hpp"
#include <iostream>
// =============================================================
//  MajoranaLab :: demos/NewtonsCradle/main.cpp
//
//  Interactive Newton's Cradle simulator.
//
//  Shows:
//    - 5 elastic pendulum balls with momentum/energy conservation
//    - Collision detection and elastic transfer
//    - Real-time momentum and kinetic energy tracking
//    - Trail rendering per ball
//    - Tension and velocity vectors on active balls
//
//  Controls:
//    1-5         — pull N balls from the left
//    Shift+1-5   — pull N balls from the right
//    Space       — release / reset current pull
//    R           — full reset
//    E           — toggle energy loss (elastic vs e=0.95)
//    F11         — fullscreen toggle
//    Escape      — quit
// =============================================================

#include <SFML/Graphics.hpp>
#include <cmath>
#include <numbers>
#include <sstream>
#include <iomanip>
#include <vector>
#include <deque>
#include <array>
#include <algorithm>
#include <string>

namespace {

static const float PI  = std::numbers::pi_v<float>;
static const float G   = 9.81f;

// ── Pendulum ball ─────────────────────────────────────────────
struct Ball : majorana::cradle::Bob {
    float radius = 18.f;
    float pivot_x = 0.f, pivot_y = 0.f;
    float x() const { return pivot_x + 100 * length * std::sin(angle); }
    float y() const { return pivot_y + 100 * length * std::cos(angle); }
    std::deque<sf::Vector2f> trail;
};

// ── Arrow helper ──────────────────────────────────────────────
void drawArrow(sf::RenderWindow& win,
               sf::Vector2f origin, sf::Vector2f dir,
               sf::Color col) {
    float len = std::sqrt(dir.x*dir.x + dir.y*dir.y);
    if (len < 2.f) return;
    sf::Vertex line[] = { {origin, col}, {origin + dir, col} };
    win.draw(line, 2, sf::Lines);
    float ang = std::atan2(dir.y, dir.x);
    sf::ConvexShape head(3);
    float hs = 8.f;
    head.setPoint(0, {0,0});
    head.setPoint(1, {-hs, hs*0.4f});
    head.setPoint(2, {-hs,-hs*0.4f});
    head.setFillColor(col);
    head.setPosition(origin + dir);
    head.setRotation(ang * 180.f / PI);
    win.draw(head);
}

// ── HUD left panel ────────────────────────────────────────────
void drawHUD(sf::RenderWindow& win, const sf::Font& font,
             const std::vector<Ball>& balls, double e,
             int pulled_left, int pulled_right, int degrees, bool running) {

    sf::RectangleShape panel({310.f, 530.f});
    panel.setFillColor(ui::controlPanel);
    panel.setOutlineColor(ui::border);
    panel.setOutlineThickness(1);
    panel.setPosition(15, 15);
    win.draw(panel);

    auto txt = [&](const std::string& s, float x, float y,
                   sf::Color col, int sz = 14) {
        sf::Text t(ui::utf8(s), font, sz);
        t.setFillColor(col);
        t.setPosition(x, y);
        win.draw(t);
    };
    auto sep = [&](float y) {
        sf::RectangleShape s({270.f, 1.f});
        s.setFillColor(ui::border);
        s.setPosition(25, y);
        win.draw(s);
    };

    float x = 25.f, y = 22.f;
    txt("MajoranaLab", x, y, ui::accent, 17); y += 28;
    txt("Newton's Cradle", x, y, ui::secondary, 13); y += 22;
    sep(y); y += 10;

    txt("CONFIGURATION", x, y, sf::Color(200,200,100), 12); y += 18;
    std::ostringstream config;
    config << std::fixed << std::setprecision(1) << "5 x " << balls[0].mass << " kg   L = "
           << balls[0].length << " m   " << degrees << " deg";
    txt(config.str(), x, y, sf::Color(180,180,200), 13); y += 18;
    std::ostringstream ss;
    ss << "Restitution e = " << std::fixed << std::setprecision(2) << e;
    txt(ss.str(), x, y, e == 1 ? sf::Color(80,220,120) : sf::Color(255,140,60)); y += 18;
    if (running) {
        txt("Released from rest", x, y, ui::secondary); y += 18;
    } else if (pulled_left > 0) {
        ss.str(""); ss << "Pulling : " << pulled_left << " ball(s) LEFT";
        txt(ss.str(), x, y, sf::Color(255,220,80)); y += 18;
    } else if (pulled_right > 0) {
        ss.str(""); ss << "Pulling : " << pulled_right << " ball(s) RIGHT";
        txt(ss.str(), x, y, sf::Color(255,180,100)); y += 18;
    } else {
        txt("Ready — press 1-5 to pull", x, y, ui::secondary); y += 18;
    }
    sep(y); y += 10;

    // Per-ball state
    txt("SPEED [m/s]      p_x [kg m/s]", x, y, sf::Color(200,200,100), 12); y += 18;
    static const sf::Color ball_cols[] = {
        sf::Color(255,100,100), sf::Color(255,180,80),
        sf::Color(255,255,80),  sf::Color(100,220,100),
        sf::Color(100,180,255)
    };
    for (int i = 0; i < 5; ++i) {
        const Ball& b = balls[i];
        ss.str("");
        ss << "B" << (i+1) << "  v="
           << std::fixed << std::setprecision(2) << b.speed()
           << " p=" << std::setprecision(2) << b.momentum();
        txt(ss.str(), x, y, ball_cols[i], 12); y += 16;
    }
    sep(y); y += 10;

    // Totals
    float p_total = 0.f, ke_total = 0.f;
    for (auto& b : balls) { p_total += b.momentum(); ke_total += b.ke(); }
    txt("HORIZONTAL MOMENTUM AND KE", x, y, sf::Color(200,200,100), 12); y += 18;
    ss.str(""); ss << "p_total = " << std::fixed << std::setprecision(3) << p_total << " kg*m/s";
    txt(ss.str(), x, y, sf::Color(200,220,255)); y += 18;
    ss.str(""); ss << "KE_total= " << std::fixed << std::setprecision(3) << ke_total << " J";
    txt(ss.str(), x, y, sf::Color(255,200,100)); y += 18;
    sep(y); y += 10;

    // Controls
    auto hint = [&](const std::string& s, float yy) {
        txt(s, x, yy, ui::secondary, 11);
    };
    hint("1-5        : pull N balls left",    y); y+=14;
    hint("Shift+1-5  : pull N balls right",   y); y+=14;
    hint("Space      : release / reset pull", y); y+=14;
    hint("R          : full reset",            y); y+=14;
    hint("E : elastic / e=0.95   D/Shift+D : e +/-", y); y+=14;
    hint("L, M (+Shift) : length, mass +/-", y); y+=14;
    hint("Up / Down  : release angle +/- 5 deg", y); y+=14;
    hint("F11   Fullscreen",            y); y+=14;

}

// ── Analytics right panel ─────────────────────────────────────
void drawAnalytics(sf::RenderWindow& win, const sf::Font& font,
                   const std::vector<Ball>& balls, double e,
                   double t_sim, double initialEnergy) {
    float pw = 470.f, ph = 480.f;
    float px = 15.f, py = 15.f;

    sf::RectangleShape bg({pw, ph});
    bg.setFillColor(ui::dataPanel);
    bg.setOutlineColor(ui::border);
    bg.setOutlineThickness(1);
    bg.setPosition(px, py);
    win.draw(bg);

    auto txt = [&](const std::string& s, float x, float y,
                   sf::Color col, int sz = 13) {
        sf::Text t(ui::utf8(s), font, sz);
        t.setFillColor(col);
        t.setPosition(x, y);
        win.draw(t);
    };
    auto sep = [&](float x, float y) {
        sf::RectangleShape s({pw-30.f, 1.f});
        s.setFillColor(sf::Color(80,80,80));
        s.setPosition(x, y);
        win.draw(s);
    };

    float x = px+15.f, y = py+12.f;
    std::ostringstream ss;

    txt("PHYSICS ANALYTICS  --  Newton's Cradle", x, y, sf::Color(150,255,150), 16); y+=30;

    txt("Instantaneous totals:", x, y, ui::gold, 14); y+=20;

    float p_total = 0.f, ke_total = 0.f;
    for (auto& b : balls) { p_total += b.momentum(); ke_total += b.ke(); }

    ss << "  p_x = sum(m_i * vx_i) = " << std::fixed << std::setprecision(4)
       << p_total << " kg*m/s";
    txt(ss.str(), x, y, sf::Color(200,220,255)); y+=16; ss.str("");
    ss << "  KE = sum(1/2*m_i*v_i^2) = " << std::fixed << std::setprecision(4)
       << ke_total << " J";
    txt(ss.str(), x, y, sf::Color(255,200,100)); y+=16; ss.str("");
    sep(x, y); y+=12;

    txt("Elastic limit, head-on pair at bottom:", x, y, ui::gold, 14); y+=20;
    txt("  For 2 identical masses (m1=m2=m):", x, y, sf::Color(200,200,200)); y+=16;
    txt("  v1_after = v2_before", x, y, sf::Color(200,200,200)); y+=16;
    txt("  v2_after = v1_before", x, y, sf::Color(200,200,200)); y+=16;
    txt("  -> velocities exchange completely", x, y, sf::Color(80,220,120)); y+=16;
    sep(x, y); y+=12;

    txt("Small-angle period (approximate):", x, y, ui::gold, 14); y+=20;
    float L_m = balls[0].length;
    float T = 2.f * PI * std::sqrt(L_m / G);
    ss << "  T = 2*pi*sqrt(L/g) = 2*pi*sqrt("
       << std::fixed << std::setprecision(2) << L_m
       << "/" << G << ")";
    txt(ss.str(), x, y, sf::Color(200,200,200)); y+=16; ss.str("");
    ss << "  T = " << std::fixed << std::setprecision(3) << T << " s";
    txt(ss.str(), x, y, sf::Color(100,220,255)); y+=20; ss.str("");
    sep(x, y); y+=12;

    double total = 0;
    for (const auto& b : balls) total += b.energy(G);
    ss << "E = K + sum(mgL(1-cos theta)) = " << total << " J";
    txt(ss.str(), x, y, sf::Color(80,220,120)); y+=18; ss.str("");
    ss << "E - E0 = " << std::scientific << (total - initialEnergy) << " J";
    txt(ss.str(), x, y, sf::Color(200,200,200)); y+=18; ss.str("");
    ss << "Pair impact law: relative speed ratio e = " << std::fixed << e;
    txt(ss.str(), x, y, sf::Color(200,200,200)); y+=18; ss.str("");
    txt("Pivot reactions change p_x during each swing.", x,y,sf::Color(180,180,200)); y+=16;
    sep(x, y); y+=12;

    ss << "Simulation time: " << std::fixed << std::setprecision(2) << t_sim << " s";
    txt(ss.str(), x, y, sf::Color(150,150,180));
}

} // namespace

int run_newtons_cradle_demo(sf::RenderWindow& window, std::string_view topic) {
    const unsigned W = 1200;
    ui::Fullscreen fullscreenMode;
    sf::Font font;
    ui::loadFont(font);

    double e = 1, length = 2, mass = 1;
    int degrees = 60;

    // ── Ball colours ──────────────────────────────────────────
    static const sf::Color ball_cols[] = {
        sf::Color(255,100,100), sf::Color(255,180,80),
        sf::Color(255,255,80),  sf::Color(100,220,100),
        sf::Color(100,180,255)
    };

    // ── Build balls ───────────────────────────────────────────
    const int N = 5;
    const float BALL_R = 18.f;
    auto initBalls = [&](std::vector<Ball>& balls) {
        balls.resize(N);
        float cx = (float)W / 2.f;
        float cy = 160.f; // pivot y
        float spacing = BALL_R * 2.f;

        for (int i = 0; i < N; ++i) {
            Ball& b = balls[i];
            b.angle  = 0.f;
            b.omega  = 0.f;
            b.length = length;
            b.radius = BALL_R;
            b.mass   = mass;
            b.pivot_x = cx + (i - (N-1)/2.f) * spacing;
            b.pivot_y = cy;
            b.trail.clear();
        }
    };

    std::vector<Ball> balls;
    initBalls(balls);

    int pulled_left  = 0;
    int pulled_right = 0;
    bool running = false;
    double t_sim = 0.0;

    std::vector<sf::Vector2f> ke_hist;
    double initialEnergy = 0;

    auto pull = [&](int n_left, int n_right) {
        initBalls(balls);
        double pull_angle = degrees * std::numbers::pi / 180;
        for (int i = 0; i < n_left;  ++i) balls[i].angle         = -pull_angle;
        for (int i = 0; i < n_right; ++i) balls[N-1-i].angle     =  pull_angle;
        pulled_left  = n_left;
        pulled_right = n_right;
        running = false; t_sim = 0.0;
        ke_hist.clear();
        initialEnergy = 0;
        for (const auto& ball : balls) initialEnergy += ball.energy(G);
    };

    auto preset = [&](int index) {
        degrees = index == 2 ? 15 : 60;
        mass = 1; length = 2;
        e = index == 1 ? 0.8 : 1;
        pull(index == 1 ? 2 : 1, 0);
        running = true;
    };

    if (!topic.empty()) pull(1,0);
    bool showGuide = false;
    sf::Clock clock;
    ui::Playback playback;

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
                bool shift = ev.key.shift;
                switch (ev.key.code) {
                    case sf::Keyboard::Escape: return 0;
                    case sf::Keyboard::R:
                        e = 1; mass = 1; length = 2; degrees = 60;
                        pull(0, 0);
                        break;
                    case sf::Keyboard::Space:
                        if (!running) {
                            if (!(pulled_left || pulled_right)) pull(1,0);
                            running = true;
                        }
                        else pull(0, 0);
                        break;
                    case sf::Keyboard::E:
                        e = e == 1 ? 0.95 : 1;
                        break;
                    case sf::Keyboard::D:
                        e = std::clamp(e + (shift ? -0.05 : 0.05), 0.5, 1.);
                        break;
                    case sf::Keyboard::L:
                        length = std::clamp(length + (shift ? -0.1 : 0.1), 0.5, 2.4);
                        pull(pulled_left, pulled_right);
                        break;
                    case sf::Keyboard::M:
                        mass = std::clamp(mass + (shift ? -0.1 : 0.1), 0.1, 5.);
                        pull(pulled_left, pulled_right);
                        break;
                    case sf::Keyboard::Up:
                    case sf::Keyboard::Down:
                        degrees = std::clamp(degrees + (ev.key.code == sf::Keyboard::Up ? 5 : -5), 5, 65);
                        pull(pulled_left, pulled_right);
                        break;
                    case sf::Keyboard::Num1: case sf::Keyboard::Numpad1:
                        pull(shift?0:1, shift?1:0); break;
                    case sf::Keyboard::Num2: case sf::Keyboard::Numpad2:
                        pull(shift?0:2, shift?2:0); break;
                    case sf::Keyboard::Num3: case sf::Keyboard::Numpad3:
                        pull(shift?0:3, shift?3:0); break;
                    case sf::Keyboard::Num4: case sf::Keyboard::Numpad4:
                        pull(shift?0:4, shift?4:0); break;
                    case sf::Keyboard::Num5: case sf::Keyboard::Numpad5:
                        pull(shift?0:5, shift?5:0); break;
                    case sf::Keyboard::F11:
                        fullscreenMode.toggle(window, "MajoranaLab -- Newton's Cradle");
                        break;
                    default: break;
                }
            }
        }
        if (showGuide) {
            ui::drawGuide(window, font, majorana::study::cradle);
            continue;
        }


        if (playback.stepping) {
            if (!running && !(pulled_left || pulled_right)) pull(1,0);
            running = true;
        }
        const double dt = playback.tick(clock);
        if (running && dt > 0) {
            // Velocity Verlet, with repeated adjacent passes for simultaneous contacts.
            const int count = static_cast<int>(std::ceil(dt * 1000));
            for (int step = 0; step < count; ++step) {
                for (auto& ball : balls)
                    majorana::cradle::advance(ball, G, dt / count);
                for (int pass = 0; pass < N * N; ++pass) {
                    bool contact = false;
                    for (int i = 0; i + 1 < N; ++i)
                        contact |= majorana::cradle::collide(balls[i], balls[i+1], e);
                    if (!contact) break;
                }
            }
            t_sim += dt;

            // Trail update
            for (auto& b : balls) {
                b.trail.push_back({b.x(), b.y()});
                if (b.trail.size() > 120) b.trail.pop_front();
            }

            float ke = 0.f; for (auto& b : balls) ke += b.ke();
            ke_hist.emplace_back(t_sim, ke);
            if (ke_hist.size() > 300) ke_hist.erase(ke_hist.begin());
        }

        // ── Draw ──────────────────────────────────────────────
        window.clear(ui::background);
        ui::Layout layout(window, {280, 70, 640, 440}, {340, 560}, {500, 655});

        // Ceiling bar
        {
            float cx = (float)W / 2.f;
            float bar_w = (N+1) * BALL_R * 2.f + 60.f;
            sf::RectangleShape bar({bar_w, 16.f});
            bar.setFillColor(sf::Color(80,70,60));
            bar.setOutlineColor(sf::Color(120,110,90));
            bar.setOutlineThickness(2);
            bar.setPosition(cx - bar_w/2.f, 145.f);
            window.draw(bar);
        }

        // Trails
        for (auto& b : balls) {
            for (size_t i = 1; i < b.trail.size(); ++i) {
                float alpha = 180.f * i / b.trail.size();
                sf::Vertex ln[] = {
                    {b.trail[i-1], sf::Color(200,200,200,(sf::Uint8)(alpha*0.3f))},
                    {b.trail[i],   sf::Color(200,200,200,(sf::Uint8)alpha)}
                };
                window.draw(ln, 2, sf::Lines);
            }
        }

        // Ropes + balls
        for (int i = 0; i < N; ++i) {
            Ball& b = balls[i];
            // Rope
            sf::Vertex rope[] = {
                {{b.pivot_x, b.pivot_y}, sf::Color(160,140,110)},
                {{b.x(), b.y()},         sf::Color(160,140,110)}
            };
            window.draw(rope, 2, sf::Lines);

            // Ball
            sf::CircleShape circ(b.radius);
            circ.setOrigin(b.radius, b.radius);
            circ.setPosition(b.x(), b.y());
            float speed_norm = std::min(b.speed() / 5., 1.);
            sf::Color base = ball_cols[i];
            sf::Color bright = sf::Color(
                std::min(255,(int)(base.r + speed_norm*60)),
                std::min(255,(int)(base.g + speed_norm*60)),
                std::min(255,(int)(base.b + speed_norm*60))
            );
            circ.setFillColor(bright);
            circ.setOutlineColor(sf::Color(255,255,255,120));
            circ.setOutlineThickness(1.5f);
            window.draw(circ);

            // Velocity arrow on moving balls
            if (std::abs(b.omega) > 0.02f) {
                float vx = b.omega * b.length * std::cos(b.angle);
                float vy = -b.omega * b.length * std::sin(b.angle);
                drawArrow(window, {b.x(), b.y()},
                          {vx * 16.f, vy * 16.f},
                          sf::Color(255,255,255,180));
            }

            // Ball index label
            sf::Text lbl(std::to_string(i+1), font, 10);
            lbl.setFillColor(sf::Color(30,30,30));
            lbl.setOrigin(lbl.getLocalBounds().width/2, lbl.getLocalBounds().height/2);
            lbl.setPosition(b.x(), b.y() - 2);
            window.draw(lbl);
        }

        // Momentum bar at bottom of simulation area
        {
            float cx = (float)W / 2.f;
            float by = 440.f;
            float bw = 200.f;

            sf::RectangleShape bg({bw, 14.f});
            bg.setFillColor(sf::Color(30,30,40));
            bg.setOutlineColor(sf::Color(80,80,100));
            bg.setOutlineThickness(1);
            bg.setPosition(cx - bw/2.f, by);
            window.draw(bg);

            float p_total = 0.f;
            for (auto& b : balls) p_total += b.momentum();
            float fill = std::clamp((p_total + 5.f) / 10.f, 0.f, 1.f);
            sf::RectangleShape bar({bw * fill, 14.f});
            bar.setFillColor(sf::Color(100,160,255,200));
            bar.setPosition(cx - bw/2.f, by);
            window.draw(bar);

            sf::Text plbl("px", font, 10);
            plbl.setFillColor(sf::Color(150,150,200));
            plbl.setPosition(cx - bw/2.f - 18, by);
            window.draw(plbl);
        }

        layout.showControls();
        drawHUD(window, font, balls, e, pulled_left, pulled_right, degrees, running);
        layout.showDetails();
        drawAnalytics(window, font, balls, e, t_sim, initialEnergy);

        ui::plot(window,font,{15,505,470,140},"Kinetic energy","s","J",{{ke_hist,ui::gold}});
        playback.bar(window, font, !topic.empty());
        window.display();
    }
    return 0;
}