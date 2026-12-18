#include "../GuideView.hpp"
#include "../Plot.hpp"
#include <iostream>
// =============================================================
//  MajoranaLab :: demos/ProjectileMotion/main.cpp
//
//  Interactive 2D projectile motion simulator.
//
//  Controls:
//    Space       — launch / reset
//    Left/Right  — decrease/increase angle θ  (1° step)
//    Up/Down     — increase/decrease v₀       (1 m/s step)
//    G / Shift+G — increase/decrease gravity
//    Escape      — quit
// =============================================================

#include <SFML/Graphics.hpp>
#include "core/kinematics/PlaneMotion.hpp"
#include "core/kinematics/Integrator.hpp"
#include "core/kinematics/Particle.hpp"
#include <cmath>
#include <numbers>
#include <sstream>
#include <iomanip>
#include <vector>

namespace {

// ── World-to-screen coordinate transform ─────────────────────
// World origin is bottom-left, y points up.
// Screen origin is top-left, y points down.

struct Camera {
    float originX;   // screen x of world origin
    float originY;   // screen y of world origin
    float scale;     // pixels per meter

    sf::Vector2f toScreen(float wx, float wy) const {
        return { originX + wx * scale,
                 originY - wy * scale };
    }
};

// ── Grid and axes ─────────────────────────────────────────────
void drawGrid(sf::RenderWindow& win, const Camera& cam,
              float worldW, float worldH, float step) {
    sf::Color gridColor(50, 50, 60);
    sf::Color axisColor(100, 100, 120);

    // Vertical lines
    for (float x = 0; x <= worldW; x += step) {
        sf::Color c = (x == 0) ? axisColor : gridColor;
        sf::Vertex line[] = {
            { cam.toScreen(x, 0),      c },
            { cam.toScreen(x, worldH), c }
        };
        win.draw(line, 2, sf::Lines);
    }
    // Horizontal lines
    for (float y = 0; y <= worldH; y += step) {
        sf::Color c = (y == 0) ? axisColor : gridColor;
        sf::Vertex line[] = {
            { cam.toScreen(0,      y), c },
            { cam.toScreen(worldW, y), c }
        };
        win.draw(line, 2, sf::Lines);
    }
}

// ── Tick labels on axes ───────────────────────────────────────
void drawLabels(sf::RenderWindow& win, const sf::Font& font,
                const Camera& cam, float worldW, float worldH, float step) {
    for (float x = step; x <= worldW; x += step) {
        sf::Text t;
        t.setFont(font);
        t.setCharacterSize(11);
        t.setFillColor(sf::Color(120, 120, 140));
        std::ostringstream ss;
        ss << std::fixed << std::setprecision(std::max(0, int(std::round(-std::log10(step))))) << x << "m";
        t.setString(ss.str());
        auto pos = cam.toScreen(x, 0);
        t.setPosition(pos.x - 10, pos.y + 4);
        win.draw(t);
    }
    for (float y = step; y <= worldH; y += step) {
        sf::Text t;
        t.setFont(font);
        t.setCharacterSize(11);
        t.setFillColor(sf::Color(120, 120, 140));
        std::ostringstream ss;
        ss << std::fixed << std::setprecision(std::max(0, int(std::round(-std::log10(step))))) << y << "m";
        t.setString(ss.str());
        auto pos = cam.toScreen(0, y);
        t.setPosition(pos.x + 4, pos.y - 8);
        win.draw(t);
    }
}

// ── Angle arrow from origin ───────────────────────────────────
void drawAngleArrow(sf::RenderWindow& win, const Camera& cam, const sf::Font& font, float theta_deg, float v0) {
    float theta_rad = theta_deg * std::numbers::pi_v<float> / 180.0f;
    float len = std::clamp(v0 * 0.8f * cam.scale, 60.f, 155.f) / cam.scale;
    float dx = len * std::cos(theta_rad);
    float dy = len * std::sin(theta_rad);
    
    sf::Color col(255, 200, 50);
    sf::Vector2f start = cam.toScreen(0, 0);
    sf::Vector2f end = cam.toScreen(dx, dy);

    sf::Vertex line[] = { {start, col}, {end, col} };
    win.draw(line, 2, sf::Lines);

    sf::CircleShape tip(4, 3); 
    tip.setOrigin(4, 4);
    tip.setRotation(90.0f - theta_deg); 
    tip.setFillColor(col);
    tip.setPosition(end);
    win.draw(tip);

    sf::Text t(std::string("theta"), font, 16);
    t.setFillColor(col);
    t.setPosition(end.x + 5, end.y - 20);
    win.draw(t);
}

// ── HUD panel ─────────────────────────────────────────────────
void drawHUD(sf::RenderWindow& win, const sf::Font& font,
             float v0, float theta_deg, float g,
             float time, float px, float py, float speed,
             bool launched, bool landed) {

    auto line = [&](const std::string& label, const std::string& val,
                    float y, sf::Color col = sf::Color(200,200,220)) {
        sf::Text t(label + val, font, 18);
        t.setFillColor(col);
        t.setPosition(20, y);
        win.draw(t);
    };

    float panelHeight = 390.f;
    sf::RectangleShape panel({280.f, panelHeight});
    panel.setFillColor(ui::controlPanel);
    panel.setOutlineColor(ui::border);
    panel.setOutlineThickness(1);
    panel.setPosition(15, 15);
    win.draw(panel);

    float y = 25;
    line("MajoranaLab", "", y, ui::accent); y += 35;

    std::ostringstream ss;
    ss << std::fixed << std::setprecision(1) << v0 << " m/s";
    line("v0   : ", ss.str(), y, sf::Color(255, 220, 80)); y += 25;

    ss.str(""); ss << std::fixed << std::setprecision(1) << theta_deg << " deg";
    line("Angle: ", ss.str(), y, sf::Color(255, 220, 80)); y += 25;

    ss.str(""); ss << std::fixed << std::setprecision(2) << g << " m/s2";
    line("g    : ", ss.str(), y, sf::Color(255, 220, 80)); y += 30;

    if (launched) {
        sf::RectangleShape sep({240, 1});
        sep.setFillColor(sf::Color(100, 100, 150));
        sep.setPosition(20, y); win.draw(sep); y += 10;

        ss.str(""); ss << std::fixed << std::setprecision(2) << time << " s";
        line("t    : ", ss.str(), y, sf::Color(150, 255, 150)); y += 25;

        ss.str(""); ss << std::fixed << std::setprecision(1) << px << " m";
        line("x    : ", ss.str(), y, sf::Color(150, 255, 150)); y += 25;

        ss.str(""); ss << std::fixed << std::setprecision(1) << py << " m";
        line("y    : ", ss.str(), y, sf::Color(150, 255, 150)); y += 25;
        
        ss.str(""); ss << std::fixed << std::setprecision(2) << speed << " m/s";
        line(landed ? "Impact  " : "Speed  ", ss.str(), y, sf::Color(150, 255, 150));
        y += 35;
    }

    auto hint = [&](const std::string& s, float yy) {
        sf::Text t(ui::utf8(s), font, 13);
        t.setFillColor(sf::Color(150, 150, 170));
        t.setPosition(20, yy);
        win.draw(t);
    };
    hint("Space: launch / restart", y); y += 18;
    hint("Arrows: Angle/Speed", y); y += 18;
    hint("G/SHIFT+G: Gravity  R: Reset", y); y += 18; 
    hint("I: method    H / Shift+H: step size", y); y += 18;
    hint("F11   Fullscreen", y);
}

void drawAngleArc(sf::RenderWindow& win, const Camera& cam, float theta_deg) {
    float radius = 40.0f; 
    size_t points = 30;  
    sf::VertexArray arc(sf::TriangleFan, points + 2);
    
    sf::Vector2f center = cam.toScreen(0, 0);
    sf::Color arcCol(255, 255, 50, 60);
    
    arc[0].position = center;
    arc[0].color = arcCol;

    for (size_t i = 0; i <= points; ++i) {
        float current_rad = (theta_deg * (float)i / (float)points) * (std::numbers::pi_v<float> / 180.0f);
        sf::Vector2f p(center.x + radius * std::cos(current_rad), 
                       center.y - radius * std::sin(current_rad));
        arc[i+1].position = p;
        arc[i+1].color = arcCol;
    }
    win.draw(arc);

    sf::VertexArray border(sf::LineStrip, points + 1);
    for (size_t i = 0; i <= points; ++i) {
        border[i].position = arc[i+1].position;
        border[i].color = sf::Color(255, 255, 50, 150);
    }
    win.draw(border);
}

void drawMathPanel(sf::RenderWindow& win, const sf::Font& font, 
                    float v0, float theta_deg, float g, double t, const std::string& method,
                    int stepsPerSecond, double error) {
    const double theta_rad = theta_deg * std::numbers::pi / 180.0;
    const auto exact = majorana::projectile::position({}, v0, theta_rad, t, g);
    const auto R = majorana::projectile::range(v0, theta_rad, g);
    const auto H = majorana::projectile::maxHeight(v0, theta_rad, g);
    const auto Tf = majorana::projectile::flightTime(v0, theta_rad, g);

    auto renderLine = [&](const std::string& str, float x, float y, sf::Color col, int size = 15) {
        sf::Text text(ui::utf8(str), font, size);
        text.setFillColor(col);
        text.setPosition(x, y);
        win.draw(text);
    };

    float panelWidth = 520.f;
    sf::RectangleShape bg({panelWidth, 466.f});
    bg.setFillColor(ui::dataPanel);
    bg.setOutlineColor(ui::border);
    bg.setOutlineThickness(1);
    bg.setPosition(15.f, 15);
    win.draw(bg);

    float px = 35.f;
    float py = 25;

    renderLine("PHYSICS ANALYTICS", px, py, sf::Color(150, 255, 150), 20); py += 40;

    renderLine("Equations of Motion:", px, py, ui::gold, 16); py += 25;
    
    renderLine("x(t) = v0*cos(theta)*t", px, py, sf::Color(200, 200, 200)); py += 20;
    renderLine("y(t) = v0*sin(theta)*t - 1/2*g*t^2", px, py, sf::Color(200, 200, 200)); py += 30;

    std::ostringstream ss;
    ss << "x(" << std::fixed << std::setprecision(2) << t << "s) = " << exact.x << " m";
    renderLine(ss.str(), px + 20, py, sf::Color(120, 180, 255)); py += 22;
    
    ss.str("");
    ss << "y(" << std::fixed << std::setprecision(2) << t << "s) = " << std::max(0., exact.y) << " m";
    renderLine(ss.str(), px + 20, py, sf::Color(120, 180, 255)); py += 40;

    sf::RectangleShape sep({panelWidth - 30, 1});
    sep.setFillColor(sf::Color(100, 100, 100));
    sep.setPosition(px, py); win.draw(sep); py += 15;

    renderLine("Trajectory Characteristics:", px, py, ui::gold, 16); py += 25;

    renderLine("R = (v0^2 * sin(2*theta)) / g", px, py, sf::Color(200, 200, 200), 14); py += 18;
    ss.str(""); ss << "Theoretical Range (R): " << std::fixed << std::setprecision(2) << R << " m";
    renderLine(ss.str(), px + 15, py, sf::Color(255, 200, 50)); py += 30;

    renderLine("H = (v0 * sin(theta))^2 / (2*g)", px, py, sf::Color(200, 200, 200), 14); py += 18;
    ss.str(""); ss << "Max Height (H): " << std::fixed << std::setprecision(2) << H << " m";
    renderLine(ss.str(), px + 15, py, sf::Color(255, 200, 50)); py += 30;

    renderLine("Tf = (2 * v0 * sin(theta)) / g", px, py, sf::Color(200, 200, 200), 14); py += 18;
    ss.str(""); ss << "Total Flight Time: " << std::fixed << std::setprecision(2) << Tf << " s";
    renderLine(ss.str(), px + 15, py, sf::Color(255, 200, 50)); py += 32;
    renderLine(method + "    h = 1/" + std::to_string(stepsPerSecond) + " s", px, py,
               sf::Color(120, 220, 220)); py += 22;
    ss.str(""); ss << "y(numeric) - y(exact) = " << std::scientific << error << " m";
    renderLine(ss.str(), px, py, sf::Color(220, 220, 230)); py += 22;
    renderLine("Track ends at analytical T. Vertical error is retained.", px, py,
               sf::Color(155, 175, 200), 14);
}

// ═════════════════════════════════════════════════════════════
} // namespace

int run_projectile_demo(sf::RenderWindow& window, std::string_view topic) {
    // ── Window setup ─────────────────────────────────────────
    const unsigned W = 1024, H = 640;
    ui::Fullscreen fullscreenMode;
    sf::Font font;
    ui::loadFont(font);

    Camera cam{60.f, H - 60.f, 1.f};

    // ── Simulation parameters ────────────────────────────────
    float v0        = 50.0f;           // m/s
    float theta_deg = 45.0f;           // degrees
    float g         = 9.81f;           // m/s²

    // ── State ────────────────────────────────────────────────
    bool launched = false;
    bool landed   = false;
    double simTime = 0.0;
    double elapsed = 0.0;
    int stepsPerSecond = 120;
    using Method = majorana::IntegratorType;
    Method method = Method::RK4;
    auto methodName = [&]() {
        if (method == Method::RK4) return "RK4 (constant g)";
        return method == Method::Euler ? "Euler" : "Symplectic Euler";
    };

    majorana::Particle particle;
    std::vector<sf::Vector2f> trail;
    std::vector<sf::Vector2f> velocities;

    // Analytical trajectory preview (dots)
    auto buildPreview = [&]() -> std::vector<sf::Vector2f> {
        std::vector<sf::Vector2f> pts;
        float theta = theta_deg * std::numbers::pi_v<float> / 180.0f;
        float T = 2.0f * v0 * std::sin(theta) / g;
        int steps = 80;
        for (int i = 0; i <= steps; ++i) {
            float t = T * i / steps;
            auto r = majorana::projectile::position(
                {0,0}, v0, theta, t, g);
            pts.push_back(cam.toScreen((float)r.x, (float)r.y));
        }
        return pts;
    };

    // ── Clock ────────────────────────────────────────────────
    bool showGuide = false;
    sf::Clock clock;
    ui::Playback playback;
    auto restart = [&](bool launch) {
        launched = launch;
        landed = false;
        elapsed = simTime = 0.;
        particle = majorana::projectile::makeParticle({}, v0, theta_deg * std::numbers::pi / 180., 1., g);
        trail.clear();
        velocities = {{0.f, float(particle.velocity.y)}};
        clock.restart();
    };
    auto preset = [&](int index) {
        theta_deg = index == 0 ? 30.f : index == 1 ? 60.f : 45.f;
        g = index == 2 ? 1.62f : 9.81f;
        v0 = 25.f;
        restart(false);
    };
    restart(false);

    if (topic == "numerical_motion") method = Method::Euler;
    while (window.isOpen()) {
        // ── Events ───────────────────────────────────────────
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
                    case sf::Keyboard::Escape:
                        return 0;

                    case sf::Keyboard::Space: restart(true); break;
                    case sf::Keyboard::I:
                        method = method == Method::RK4 ? Method::Euler :
                                 method == Method::Euler ? Method::SymplecticEuler : Method::RK4;
                        restart(launched);
                        break;
                    case sf::Keyboard::H:
                        stepsPerSecond = std::clamp(ev.key.shift ? stepsPerSecond * 2 :
                                                  stepsPerSecond / 2, 30, 240);
                        restart(launched);
                        break;
                    case sf::Keyboard::Right:
                    case sf::Keyboard::Left:
                        theta_deg = std::clamp(theta_deg + (ev.key.code == sf::Keyboard::Right ?
                                                1.f : -1.f), 1.f, 89.f);
                        restart(launched && !landed);
                        break;
                    case sf::Keyboard::Up:
                    case sf::Keyboard::Down:
                        v0 = std::clamp(v0 + (ev.key.code == sf::Keyboard::Up ? 1.f : -1.f),
                                        1.f, 200.f);
                        restart(launched && !landed);
                        break;
                    case sf::Keyboard::G:
                        g = std::clamp(g + (ev.key.shift ? -0.5f : 0.5f), 0.5f, 30.f);
                        restart(launched && !landed);
                        break;
                    case sf::Keyboard::R:
                        v0 = 50.f;
                        theta_deg = 45.f;
                        g = 9.81f;
                        stepsPerSecond = 120;
                        method = Method::RK4;
                        restart(false);
                        break;

                    case sf::Keyboard::F11:
                        fullscreenMode.toggle(window, "MajoranaLab");
                        break;

                    default: break;
                }
            }
        }
        if (showGuide) {
            ui::drawGuide(window, font, majorana::study::projectile);
            continue;
        }


        // Fit the whole ballistic arc, including high-speed and low-gravity presets.
        const double angle = theta_deg * std::numbers::pi / 180.;
        const double range = majorana::projectile::range(v0, angle, g);
        const double peak = majorana::projectile::maxHeight(v0, angle, g);
        const double flight = majorana::projectile::flightTime(v0, angle, g);
        cam.scale = std::min((W - 110.) / range, (H - 100.) / peak);
        const float worldW = (W - 90.f) / cam.scale;
        const float worldH = (H - 80.f) / cam.scale;
        const float gridStep = std::pow(10.f, std::ceil(std::log10(70.f / cam.scale)));

        // Integrate whole, frame-independent steps. Only the last one may be shorter.
        if (playback.stepping && !launched) restart(true);
        const double dt = playback.tick(clock);
        if (launched && !landed && dt > 0) {
            elapsed = std::min(flight, elapsed + dt);
            const double h = 1. / stepsPerSecond;
            if (trail.empty()) trail.push_back(cam.toScreen(0, 0));
            while (simTime < flight && (simTime + h <= elapsed || elapsed == flight)) {
                const double next = std::min(simTime + h, flight);
                majorana::integrate(particle, next - simTime, method);
                simTime = next;
                // Bound rendering work even for long, low-gravity trajectories.
                if (trail.size() <= 2048 * simTime / flight || simTime == flight) {
                    trail.push_back(cam.toScreen(particle.position.x, particle.position.y));
                    velocities.emplace_back(simTime, particle.velocity.y);
                }
            }
            landed = simTime == flight;
        }
        const auto exact = majorana::projectile::position({}, v0, angle, simTime, g);

        // ── Draw ─────────────────────────────────────────────
        window.clear(ui::background);
        ui::Layout layout(window, {0, 0, 1024, 640}, {310, 580}, {550, 500});

        drawGrid(window, cam, worldW, worldH, gridStep);
        drawLabels(window, font, cam, worldW, worldH, gridStep);

        // Retain the analytical trajectory while comparing numerical methods.
        if (!launched || landed) {
            drawAngleArc(window, cam, theta_deg);
            drawAngleArrow(window, cam, font, theta_deg, v0);
        }
        {
            auto preview = buildPreview();
            for (size_t i = 1; i < preview.size(); ++i) {
                sf::Vertex line[] = {
                    { preview[i-1], sf::Color(60, 120, 185, 225) },
                    { preview[i],   sf::Color(60, 120, 185, 225) }
                };
                window.draw(line, 2, sf::Lines);
            }
        }

        // Trail
        for (size_t i = 1; i < trail.size(); ++i) {
            float alpha = 80.0f + 175.0f * i / trail.size();
            sf::Vertex line[] = {
                { trail[i-1], sf::Color(80, 180, 255, (sf::Uint8)alpha) },
                { trail[i],   sf::Color(80, 180, 255, (sf::Uint8)alpha) }
            };
            window.draw(line, 2, sf::Lines);
        }

        // Particle
        if (launched) {
            sf::CircleShape ball(5);
            ball.setFillColor(landed
                ? sf::Color(255, 100, 80)
                : sf::Color(80, 220, 120));
            ball.setOrigin(5, 5);
            auto sp = cam.toScreen(
                (float)particle.position.x,
                (float)particle.position.y);
            ball.setPosition(sp);
            window.draw(ball);
        }

        // Launch point marker
        {
            sf::CircleShape origin(4);
            origin.setFillColor(sf::Color(255, 220, 80));
            origin.setOrigin(4, 4);
            origin.setPosition(cam.toScreen(0, 0));
            window.draw(origin);
        }

        // HUD
        layout.showControls();
        drawHUD(window, font,
                v0, theta_deg, g, simTime,
                (float)particle.position.x,
                (float)particle.position.y,
                (float)particle.speed(),
                launched, landed);

        ui::plot(window, font, {15, 420, 280, 145}, "Vertical velocity", "t (s)", "m/s",
                 {{velocities, sf::Color(120, 220, 220)}});
        layout.showDetails();
        drawMathPanel(window, font, v0, theta_deg, g, simTime, methodName(),
                      stepsPerSecond, particle.position.y - exact.y);

        playback.bar(window, font, !topic.empty());
        window.display();
    }

    return 0;
}
