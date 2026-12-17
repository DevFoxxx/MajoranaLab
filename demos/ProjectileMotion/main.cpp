#include "../GuideView.hpp"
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
        ss << std::fixed << std::setprecision(step < 1.f ? 1 : 0) << x << "m";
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
        ss << std::fixed << std::setprecision(step < 1.f ? 1 : 0) << y << "m";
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

    float panelHeight = launched ? 340.f : 220.f; 
    sf::RectangleShape panel({280.f, panelHeight});
    panel.setFillColor(sf::Color(15, 15, 25, 230));
    panel.setOutlineColor(sf::Color(75, 150, 210));
    panel.setOutlineThickness(2);
    panel.setPosition(15, 15);
    win.draw(panel);

    float y = 25;
    line("MajoranaLab", "", y, sf::Color(100, 200, 255)); y += 35;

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
        
        y += 10;
    }

    auto hint = [&](const std::string& s, float yy) {
        sf::Text t(ui::utf8(s), font, 13);
        t.setFillColor(sf::Color(150, 150, 170));
        t.setPosition(20, yy);
        win.draw(t);
    };
    hint("SPACE: Launch/Reset", y); y += 18;
    hint("Arrows: Angle/Speed", y); y += 18;
    hint("G/SHIFT+G: Gravity  R: Reset", y); y += 18; 
    hint("F1 Guide   F11 Fullscreen", y);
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
                    float v0, float theta_deg, float g, float t) {
    float theta_rad = theta_deg * std::numbers::pi_v<float> / 180.0f;
    float vx0 = v0 * std::cos(theta_rad);
    float vy0 = v0 * std::sin(theta_rad);
    
    float currentY = vy0 * t - 0.5f * g * t * t;
    if (currentY < 0) currentY = 0;

    float R = (v0 * v0 * std::sin(2 * theta_rad)) / g;
    float H = (vy0 * vy0) / (2 * g);
    float Tf = (2 * vy0) / g;

    auto renderLine = [&](const std::string& str, float x, float y, sf::Color col, int size = 15) {
        sf::Text text(ui::utf8(str), font, size);
        text.setFillColor(col);
        text.setPosition(x, y);
        win.draw(text);
    };

    float panelWidth = 520.f;
    sf::RectangleShape bg({panelWidth, 380.f});
    bg.setFillColor(sf::Color(20, 20, 30, 230));
    bg.setOutlineColor(sf::Color(65, 195, 172));
    bg.setOutlineThickness(2);
    bg.setPosition(15.f, 15);
    win.draw(bg);

    float px = 35.f;
    float py = 25;

    renderLine("PHYSICS ANALYTICS", px, py, sf::Color(150, 255, 150), 20); py += 40;

    renderLine("Equations of Motion:", px, py, sf::Color(255, 255, 100), 16); py += 25;
    
    renderLine("x(t) = v0*cos(theta)*t", px, py, sf::Color(200, 200, 200)); py += 20;
    renderLine("y(t) = v0*sin(theta)*t - 1/2*g*t^2", px, py, sf::Color(200, 200, 200)); py += 30;

    std::ostringstream ss;
    ss << "x(" << std::fixed << std::setprecision(2) << t << "s) = " << (vx0 * t) << " m";
    renderLine(ss.str(), px + 20, py, sf::Color(120, 180, 255)); py += 22;
    
    ss.str("");
    ss << "y(" << std::fixed << std::setprecision(2) << t << "s) = " << currentY << " m";
    renderLine(ss.str(), px + 20, py, sf::Color(120, 180, 255)); py += 40;

    sf::RectangleShape sep({panelWidth - 30, 1});
    sep.setFillColor(sf::Color(100, 100, 100));
    sep.setPosition(px, py); win.draw(sep); py += 15;

    renderLine("Trajectory Characteristics:", px, py, sf::Color(255, 255, 100), 16); py += 25;

    renderLine("R = (v0^2 * sin(2*theta)) / g", px, py, sf::Color(200, 200, 200), 14); py += 18;
    ss.str(""); ss << "Theoretical Range (R): " << std::fixed << std::setprecision(2) << R << " m";
    renderLine(ss.str(), px + 15, py, sf::Color(255, 200, 50)); py += 30;

    renderLine("H = (v0 * sin(theta))^2 / (2*g)", px, py, sf::Color(200, 200, 200), 14); py += 18;
    ss.str(""); ss << "Max Height (H): " << std::fixed << std::setprecision(2) << H << " m";
    renderLine(ss.str(), px + 15, py, sf::Color(255, 200, 50)); py += 30;

    renderLine("Tf = (2 * v0 * sin(theta)) / g", px, py, sf::Color(200, 200, 200), 14); py += 18;
    ss.str(""); ss << "Total Flight Time: " << std::fixed << std::setprecision(2) << Tf << " s";
    renderLine(ss.str(), px + 15, py, sf::Color(255, 200, 50));
}

// ═════════════════════════════════════════════════════════════
int main() {
    // ── Window setup ─────────────────────────────────────────
    const unsigned W = 1024, H = 640;
    ui::Fullscreen fullscreenMode;
    sf::RenderWindow window(
        sf::VideoMode(W, H),
        "MajoranaLab — Projectile Motion",
        sf::Style::Default
    );
    window.setFramerateLimit(60);

    // ── Font ─────────────────────────────────────────────────
    sf::Font font;
    if (!font.loadFromFile("assets/fonts/DejaVuSans-Bold.ttf")) {
        if (!font.loadFromFile("../../assets/fonts/DejaVuSans-Bold.ttf")) {
            if (!font.loadFromFile("/usr/share/fonts/TTF/DejaVuSans-Bold.ttf")) {
                if (!font.loadFromFile("/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf")) {
                    if (!font.loadFromFile("C:\\Windows\\Fonts\\arial.ttf")) {
                        if (!font.loadFromFile("/Library/Fonts/Arial.ttf")) {
                            std::cerr << "ERROR: No fonts found on your system!" << std::endl;
                        }
                    }
                }
            }
        }
    }
    Camera cam{60.f, H - 60.f, 1.f};

    // ── Simulation parameters ────────────────────────────────
    float v0        = 50.0f;           // m/s
    float theta_deg = 45.0f;           // degrees
    float g         = 9.81f;           // m/s²

    // ── State ────────────────────────────────────────────────
    bool launched = false;
    bool landed   = false;
    float simTime = 0.0f;


    majorana::Particle particle;
    std::vector<sf::Vector2f> trail;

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
            if (ev.type == sf::Event::Closed)
                return 0;

            if (ev.type == sf::Event::KeyPressed) {
                switch (ev.key.code) {
                    case sf::Keyboard::Escape:
                        return 0;

                    case sf::Keyboard::Space:
                        if (!launched || landed) {
                            // Launch
                            float theta = theta_deg * std::numbers::pi_v<float> / 180.0f;
                            particle = majorana::projectile::makeParticle(
                                {0,0}, v0, theta, 1.0, g);
                            trail.clear();
                            simTime  = 0.0f;
                            launched = true;
                            landed   = false;
                            clock.restart();
                        }
                        break;

                    case sf::Keyboard::Right:
                        if (!launched || landed) theta_deg = std::min(theta_deg + 1.0f, 89.0f);
                        break;

                    case sf::Keyboard::Left:
                        if (!launched || landed) theta_deg = std::max(theta_deg - 1.0f, 1.0f);
                        break;

                    case sf::Keyboard::Up:
                        if (!launched || landed) v0 = std::min(v0 + 1.0f, 200.0f);
                        break;

                    case sf::Keyboard::Down:
                        if (!launched || landed) v0 = std::max(v0 - 1.0f, 1.0f);
                        break;

                    case sf::Keyboard::G:
                        if (!launched || landed) {
                            if (ev.key.shift)
                                g = std::max(g - 0.5f, 0.5f);
                            else
                                g = std::min(g + 0.5f, 30.0f);
                        }
                        break;

                    case sf::Keyboard::R:
                        if (!launched || landed) {
                            v0 = 50.0f;
                            theta_deg = 45.0f;
                            g = 9.81f;
                        }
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
        const float angle = theta_deg * std::numbers::pi_v<float> / 180.f;
        const float range = v0 * v0 * std::sin(2 * angle) / g;
        const float peak = v0 * v0 * std::sin(angle) * std::sin(angle) / (2 * g);
        const float scale = std::min({(W - 110.f) / range, (H - 100.f) / peak, 100.f});
        if (landed && scale != cam.scale) {
            trail.clear();
            launched = landed = false;
            simTime = 0.f;
        }
        cam.scale = scale;
        const float worldW = (W - 90.f) / cam.scale;
        const float worldH = (H - 80.f) / cam.scale;
        const float gridStep = std::pow(10.f, std::ceil(std::log10(70.f / cam.scale)));

        // ── Physics update ───────────────────────────────────
        float dt = clock.restart().asSeconds();
        dt = std::min(dt, 0.05f); // cap for safety

        if (launched && !landed) {
            simTime += dt;
            majorana::integrateSymplecticEuler(particle, dt);

            trail.push_back(cam.toScreen(
                (float)particle.position.x,
                (float)particle.position.y));

            if (particle.position.y <= 0.0 && simTime > 0.05f) {
                landed = true;
                particle.position.y = 0.0;
            }
        }

        // ── Draw ─────────────────────────────────────────────
        window.clear(sf::Color(10, 10, 18));
        ui::Layout layout(window, {0, 0, 1024, 640}, {310, 390}, {550, 430});

        drawGrid(window, cam, worldW, worldH, gridStep);
        drawLabels(window, font, cam, worldW, worldH, gridStep);

        // Analytical preview (when not launched)
        if (!launched || landed) {
            drawAngleArc(window, cam, theta_deg);
            drawAngleArrow(window, cam, font, theta_deg, v0);
            auto preview = buildPreview();
            for (size_t i = 1; i < preview.size(); ++i) {
                sf::Vertex line[] = {
                    { preview[i-1], sf::Color(60, 100, 160, 180) },
                    { preview[i],   sf::Color(60, 100, 160, 180) }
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

        layout.showDetails();
        drawMathPanel(window, font, v0, theta_deg, g, simTime);

        window.display();
    }

    return 0;
}
