#include "../GuideView.hpp"
#include <iostream>
// =============================================================
//  MajoranaLab :: demos/UniformCircularMotion/main.cpp
//
//  Interactive Uniform Circular Motion simulator.
//
//  Shows:
//    - Particle moving on a circle
//    - Velocity vector (tangent to circle)
//    - Centripetal acceleration vector (toward center)
//    - Trail fading over time
//    - Live analytics panel
//
//  Controls:
//    Up/Down     — increase/decrease radius R
//    Right/Left  — increase/decrease angular velocity ω
//    Space       — pause / resume
//    R           — reset
//    Escape      — quit
// =============================================================

#include <SFML/Graphics.hpp>
#include "core/kinematics/PlaneMotion.hpp"
#include <cmath>
#include <numbers>
#include <sstream>
#include <iomanip>
#include <vector>
#include <deque>

namespace {

using namespace majorana;

// ── Screen center as world origin ────────────────────────────
struct Camera {
    float cx, cy;  // screen center (world origin)
    float scale;   // px per meter

    sf::Vector2f toScreen(float wx, float wy) const {
        return { cx + wx * scale, cy - wy * scale };
    }
};

// ── Grid ──────────────────────────────────────────────────────
void drawGrid(sf::RenderWindow& win, const Camera& cam,
              unsigned W, unsigned H, float step) {
    sf::Color grid(40, 40, 52);
    sf::Color axis(80, 80, 100);

    // vertical
    for (float x = 0; x * cam.scale < W; x += step) {
        for (int s : {-1, 1}) {
            float wx = s * x;
            sf::Color c = (x == 0) ? axis : grid;
            sf::Vertex line[] = {
                { cam.toScreen(wx, -H/cam.scale), c },
                { cam.toScreen(wx,  H/cam.scale), c }
            };
            win.draw(line, 2, sf::Lines);
        }
    }
    // horizontal
    for (float y = 0; y * cam.scale < H; y += step) {
        for (int s : {-1, 1}) {
            float wy = s * y;
            sf::Color c = (y == 0) ? axis : grid;
            sf::Vertex line[] = {
                { cam.toScreen(-W/cam.scale, wy), c },
                { cam.toScreen( W/cam.scale, wy), c }
            };
            win.draw(line, 2, sf::Lines);
        }
    }
}

// ── Circle outline ────────────────────────────────────────────
void drawCircle(sf::RenderWindow& win, const Camera& cam, float R) {
    int pts = 120;
    sf::VertexArray circle(sf::LineStrip, pts + 1);
    for (int i = 0; i <= pts; ++i) {
        float a = 2.0f * std::numbers::pi_v<float> * i / pts;
        circle[i].position = cam.toScreen(R * std::cos(a), R * std::sin(a));
        circle[i].color = sf::Color(60, 80, 130, 180);
    }
    win.draw(circle);
}

// ── Vector arrow ──────────────────────────────────────────────
void drawArrow(sf::RenderWindow& win, const Camera& cam,
               float wx, float wy,          // origin (world)
               float dvx, float dvy,        // direction + length (world)
               sf::Color col, float scale_factor = 1.0f) {
    sf::Vector2f start = cam.toScreen(wx, wy);
    sf::Vector2f end   = cam.toScreen(wx + dvx * scale_factor,
                                      wy + dvy * scale_factor);

    sf::Vertex line[] = { {start, col}, {end, col} };
    win.draw(line, 2, sf::Lines);

    // Arrowhead
    float angle = std::atan2(-(end.y - start.y), end.x - start.x);
    float hs = 8.0f;
    sf::ConvexShape head(3);
    head.setPoint(0, {0, 0});
    head.setPoint(1, {-hs, hs * 0.4f});
    head.setPoint(2, {-hs, -hs * 0.4f});
    head.setFillColor(col);
    head.setPosition(end);
    head.setRotation(-angle * 180.0f / std::numbers::pi_v<float>);
    win.draw(head);
}

// ── HUD ───────────────────────────────────────────────────────
void drawHUD(sf::RenderWindow& win, const sf::Font& font,
             float R, float omega, float theta,
             float speed, float an, float T, float f) {

    sf::RectangleShape panel({260.f, 310.f});
    panel.setFillColor(ui::controlPanel);
    panel.setOutlineColor(ui::border);
    panel.setOutlineThickness(1);
    panel.setPosition(15, 15);
    win.draw(panel);

    auto line = [&](const std::string& label, const std::string& val,
                    float y, sf::Color col = sf::Color(200, 200, 220)) {
        sf::Text t(label + val, font, 16);
        t.setFillColor(col);
        t.setPosition(25, y);
        win.draw(t);
    };

    std::ostringstream ss;
    float y = 25;

    line("MajoranaLab", "", y, ui::accent); y += 30;
    line("Uniform Circular Motion", "", y, ui::secondary); y += 22;

    sf::RectangleShape sep({220, 1});
    sep.setFillColor(ui::border);
    sep.setPosition(25, y); win.draw(sep); y += 10;

    ss << std::fixed << std::setprecision(1) << R << " m";
    line("R     : ", ss.str(), y, sf::Color(255,220,80)); y += 22; ss.str("");

    ss << std::fixed << std::setprecision(2) << omega << " rad/s";
    line("omega : ", ss.str(), y, sf::Color(255,220,80)); y += 22; ss.str("");

    ss << std::fixed << std::setprecision(1)
       << (theta * 180.0f / std::numbers::pi_v<float>) << " deg";
    line("theta : ", ss.str(), y, sf::Color(255,220,80)); y += 22; ss.str("");

    sep.setPosition(25, y); win.draw(sep); y += 10;

    ss << std::fixed << std::setprecision(2) << speed << " m/s";
    line("|v|   : ", ss.str(), y, sf::Color(80,220,120)); y += 22; ss.str("");

    ss << std::fixed << std::setprecision(2) << an << " m/s2";
    line("an    : ", ss.str(), y, sf::Color(255,120,80)); y += 22; ss.str("");

    ss << std::fixed << std::setprecision(2) << T << " s";
    line("T     : ", ss.str(), y, sf::Color(200,200,220)); y += 22; ss.str("");

    ss << std::fixed << std::setprecision(3) << f << " Hz";
    line("f     : ", ss.str(), y, sf::Color(200,200,220)); y += 22;

    sep.setPosition(25, y); win.draw(sep); y += 10;

    auto hint = [&](const std::string& s, float yy) {
        sf::Text t(ui::utf8(s), font, 11);
        t.setFillColor(ui::secondary);
        t.setPosition(25, yy);
        win.draw(t);
    };
    hint("Up/Down: radius   Left/Right: omega", y); y += 14;
    hint("Space: pause   R: reset", y); y += 14; 
    hint("F11   Fullscreen", y); y += 14;



}

// ── Analytics panel ───────────────────────────────────────────
void drawAnalytics(sf::RenderWindow& win, const sf::Font& font,
                   float R, float omega, float speed, float an,
                   float T, float f) {
    float pw = 520.f, ph = 420.f;
    float px = 15.f;
    float py = 15;

    sf::RectangleShape bg({pw, ph});
    bg.setFillColor(ui::dataPanel);
    bg.setOutlineColor(ui::border);
    bg.setOutlineThickness(1);
    bg.setPosition(px, py);
    win.draw(bg);

    auto rline = [&](const std::string& s, float x, float y,
                     sf::Color col, int sz = 14) {
        sf::Text t(ui::utf8(s), font, sz);
        t.setFillColor(col);
        t.setPosition(x, y);
        win.draw(t);
    };

    float x = px + 15, y = py + 15;
    std::ostringstream ss;

    rline("PHYSICS ANALYTICS - UCM", x, y, sf::Color(150,255,150), 18); y += 35;

    rline("Kinematic Equations:", x, y, ui::gold, 15); y += 22;
    rline("Position: r(t) = [R*cos(wt + f0), R*sin(wt + f0)]", x+10, y, sf::Color(200,200,200)); y += 18;
    rline("Angular Vel: w = d(theta)/dt = 2*pi / T", x+10, y, sf::Color(200,200,200)); y += 18;
    rline("Linear Vel:  v = w * R  (Tangent)", x+10, y, sf::Color(200,200,200)); y += 18;
    rline("Centrip Acc: ac = v^2 / R = w^2 * R", x+10, y, sf::Color(200,200,200)); y += 25;

    sf::RectangleShape sep({pw-30, 1});
    sep.setFillColor(sf::Color(80,80,80));
    sep.setPosition(x, y); win.draw(sep); y += 12;

    rline("Live Calculations:", x, y, ui::gold, 15); y += 22;

    ss << "Linear Speed: v = w*R = " << std::fixed << std::setprecision(2) 
       << omega << " * " << std::setprecision(1) << R << " = " 
       << std::setprecision(2) << speed << " m/s";
    rline(ss.str(), x+10, y, sf::Color(80,220,120)); y += 20; ss.str("");

    ss << "Centrip Acc: ac = w^2*R = " << std::fixed << std::setprecision(2) 
       << (omega*omega) << " * " << std::setprecision(1) << R << " = " 
       << std::setprecision(2) << an << " m/s2";
    rline(ss.str(), x+10, y, sf::Color(255,120,80)); y += 20; ss.str("");

    ss << "Period: T = 2*pi/w = 6.28 / " << std::fixed << std::setprecision(2) << omega 
       << " = " << T << " s";
    rline(ss.str(), x+10, y, sf::Color(200,200,220)); y += 20; ss.str("");

    ss << "Frequency: f = 1/T = " << std::fixed << std::setprecision(3) << f << " Hz";
    rline(ss.str(), x+10, y, sf::Color(200,200,220)); y += 25; ss.str("");

    sep.setPosition(x, y); win.draw(sep); y += 12;

    rline("Vectors (independent scales):", x, y, ui::gold, 15); y += 22;
    rline("v  (Green) : Tangent vector, perpendicular to Radius", x+10, y, sf::Color(80,220,120)); y += 18;
    rline("ac (Red)   : Centripetal vector, points to (0,0)", x+10, y, sf::Color(255,120,80));
}


// ═════════════════════════════════════════════════════════════
} // namespace

int run_ucm_demo(sf::RenderWindow& window, std::string_view topic) {
    const unsigned W = 1200, H = 700;
    ui::Fullscreen fullscreenMode;
    sf::Font font;
    ui::loadFont(font);

    Camera cam; 
    cam.cx = W / 2.0f;
    cam.cy = H / 2.0f;
    cam.scale = 3.6f;

    // Parameters
    float R     = 40.0f;   // meters
    float omega = 1.0f;    // rad/s
    float theta = 0.0f;    // current angle

    ui::Playback playback;
    bool& paused = playback.paused;

    // Trail: store last N positions
    std::deque<sf::Vector2f> trail;
    const size_t TRAIL_MAX = 300;

    bool showGuide = false;
    sf::Clock clock;

    auto preset = [&](int index) {
        R = index == 1 ? 60.f : 30.f;
        omega = index == 2 ? 2.f : 1.f;
        theta = 0;
        trail.clear();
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
                switch (ev.key.code) {
                    case sf::Keyboard::Escape: return 0;
                    case sf::Keyboard::Space:  paused = !paused; break;

                    case sf::Keyboard::Up:
                        R = std::min(R + 2.0f, 80.0f);
                        trail.clear(); break;
                    case sf::Keyboard::Down:
                        R = std::max(R - 2.0f, 5.0f);
                        trail.clear(); break;

                    case sf::Keyboard::Right:
                        omega = std::min(omega + 0.1f, 10.0f);
                        trail.clear(); break;
                    case sf::Keyboard::Left:
                        omega = std::max(omega - 0.1f, 0.1f);
                        trail.clear(); break;

                    case sf::Keyboard::R:
                        R = 40.0f; omega = 1.0f;
                        theta = 0.0f; trail.clear(); break;

                    case sf::Keyboard::F11:
                        fullscreenMode.toggle(window, "MajoranaLab — MCU");
                        break;

                    default: break;
                }
            }
        }
        if (showGuide) {
            ui::drawGuide(window, font, majorana::study::circular);
            continue;
        }


        float dt = playback.tick(clock);

        if (dt > 0) {
            theta += omega * dt;
            if (theta > 2.0f * std::numbers::pi_v<float>)
                theta -= 2.0f * std::numbers::pi_v<float>;
        }

        // Particle world position
        float px = R * std::cos(theta);
        float py = R * std::sin(theta);

        // Velocity direction (tangent): (-sin θ, cos θ) * R*ω
        float speed = ucm::speed(R, omega);
        float vx = -std::sin(theta) * speed;
        float vy =  std::cos(theta) * speed;

        // Centripetal acceleration: toward center = -r̂ * an
        float an = ucm::centripetalAcc(R, omega);
        float ax = -std::cos(theta) * an;
        float ay = -std::sin(theta) * an;

        float T = ucm::period(omega);
        float f = ucm::frequency(omega);

        // Update trail
        if (dt > 0) trail.push_back(cam.toScreen(px, py));
        if (trail.size() > TRAIL_MAX) trail.pop_front();

        // ── Draw ─────────────────────────────────────────────
        window.clear(ui::background);
        ui::Layout layout(window, {250, 0, 700, 700}, {290, 400}, {550, 450});

        drawGrid(window, cam, W, H, 10.0f);
        drawCircle(window, cam, R);

        // Trail
        for (size_t i = 1; i < trail.size(); ++i) {
            float alpha = 255.0f * i / trail.size();
            sf::Vertex line[] = {
                { trail[i-1], sf::Color(80, 130, 255, (sf::Uint8)(alpha*0.5f)) },
                { trail[i],   sf::Color(80, 130, 255, (sf::Uint8)alpha) }
            };
            window.draw(line, 2, sf::Lines);
        }

        // Center marker
        sf::CircleShape center(4);
        center.setFillColor(sf::Color(200, 200, 200));
        center.setOrigin(4, 4);
        center.setPosition(cam.toScreen(0, 0));
        window.draw(center);

        // Radius line
        sf::Vertex rline[] = {
            { cam.toScreen(0,  0),  sf::Color(60, 60, 80) },
            { cam.toScreen(px, py), sf::Color(60, 60, 80) }
        };
        window.draw(rline, 2, sf::Lines);

        // Velocity vector (green) — scaled for visibility
        float v_scale = std::min(.45f,55.f/speed);
        drawArrow(window, cam, px, py, vx, vy,
                  sf::Color(80, 220, 120), v_scale);

        // Centripetal acceleration vector (red) — scaled
        float a_scale = std::min(.45f,55.f/an);
        drawArrow(window, cam, px, py, ax, ay,
                  sf::Color(255, 100, 80), a_scale);

        // Particle
        sf::CircleShape ball(7);
        ball.setFillColor(sf::Color(120, 180, 255));
        ball.setOutlineColor(sf::Color(200, 220, 255));
        ball.setOutlineThickness(1.5f);
        ball.setOrigin(7, 7);
        ball.setPosition(cam.toScreen(px, py));
        window.draw(ball);

        layout.showControls();
        drawHUD(window, font, R, omega, theta, speed, an, T, f);
        layout.showDetails();
        drawAnalytics(window, font, R, omega, speed, an, T, f);

        playback.bar(window, font, !topic.empty());
        window.display();
    }

    return 0;
}
