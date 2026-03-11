#include <iostream>
// =============================================================
//  MajoranaLab :: demos/InclinedPlane/main.cpp
//
//  Interactive Inclined Plane simulator.
//
//  Shows:
//    - Body sliding on an inclined surface
//    - Weight vector W (yellow, downward)
//    - Normal force N (cyan, perpendicular to slope)
//    - Friction force fk or fs (orange, along slope)
//    - Net force arrow (white)
//    - Static vs kinetic friction regime indicator
//    - Real-time v(t) mini-graph (bottom center)
//    - Trail fading over time
//    - Full analytics panel (right)
//
//  Controls:
//    Up / Down       — increase / decrease angle θ (1° step)
//    K / Shift+K     — increase / decrease μk (0.01 step)
//    S / Shift+S     — increase / decrease μs (0.01 step)
//    M / Shift+M     — increase / decrease mass (0.5 kg step)
//    Space           — launch / reset
//    R               — reset all to defaults
//    F11             — fullscreen toggle
//    Escape          — quit
// =============================================================

#include <SFML/Graphics.hpp>
#include "core/dynamics/InclinedPlane.hpp"
#include "core/dynamics/Friction.hpp"
#include "core/dynamics/Weight.hpp"
#include "core/dynamics/NewtonLaws.hpp"
#include <cmath>
#include <numbers>
#include <sstream>
#include <iomanip>
#include <vector>
#include <deque>
#include <algorithm>

using namespace majorana;

// ── Arrow helper ──────────────────────────────────────────────
void drawArrow(sf::RenderWindow& win,
               sf::Vector2f origin, sf::Vector2f dir,
               sf::Color col, float thickness = 2.f) {
    float len = std::sqrt(dir.x*dir.x + dir.y*dir.y);
    if (len < 1.f) return;

    sf::Vertex line[] = { {origin, col}, {origin + dir, col} };
    win.draw(line, 2, sf::Lines);

    float angle = std::atan2(dir.y, dir.x);
    float hs = 9.f;
    sf::ConvexShape head(3);
    head.setPoint(0, {0,0});
    head.setPoint(1, {-hs,  hs*0.4f});
    head.setPoint(2, {-hs, -hs*0.4f});
    head.setFillColor(col);
    head.setPosition(origin + dir);
    head.setRotation(angle * 180.f / std::numbers::pi_v<float>);
    win.draw(head);
    (void)thickness;
}

// ── HUD (left panel) ──────────────────────────────────────────
void drawHUD(sf::RenderWindow& win, const sf::Font& font,
             float theta_deg, float mu_s, float mu_k, float mass,
             float v, float t_sim, bool launched, bool sliding,
             bool paused, bool at_bottom) {

    sf::RectangleShape panel({310.f, 520.f});
    panel.setFillColor(sf::Color(15,15,25,225));
    panel.setOutlineColor(sf::Color(100,100,255));
    panel.setOutlineThickness(2);
    panel.setPosition(15, 15);
    win.draw(panel);

    auto txt = [&](const std::string& s, float x, float y,
                   sf::Color col, int sz = 14) {
        sf::Text t(s, font, sz);
        t.setFillColor(col);
        t.setPosition(x, y);
        win.draw(t);
    };
    auto sep = [&](float y) {
        sf::RectangleShape s({270.f, 1.f});
        s.setFillColor(sf::Color(60,60,80));
        s.setPosition(25, y);
        win.draw(s);
    };

    float x = 25.f, y = 22.f;
    txt("MajoranaLab", x, y, sf::Color(100,200,255), 17); y += 28;
    txt("Inclined Plane Simulator", x, y, sf::Color(160,160,180), 13); y += 22;
    sep(y); y += 10;

    // Parameters
    txt("PARAMETERS", x, y, sf::Color(200,200,100), 12); y += 18;
    {
        std::ostringstream ss;
        ss << std::fixed << std::setprecision(1) << theta_deg << " deg";
        txt("theta : ", x, y, sf::Color(180,180,200)); txt(ss.str(), x+75, y, sf::Color(255,220,80)); y+=18;
    }
    {
        std::ostringstream ss;
        ss << std::fixed << std::setprecision(3) << mu_s;
        txt("mu_s  : ", x, y, sf::Color(180,180,200)); txt(ss.str(), x+75, y, sf::Color(255,180,80)); y+=18;
    }
    {
        std::ostringstream ss;
        ss << std::fixed << std::setprecision(3) << mu_k;
        txt("mu_k  : ", x, y, sf::Color(180,180,200)); txt(ss.str(), x+75, y, sf::Color(255,140,60)); y+=18;
    }
    {
        std::ostringstream ss;
        ss << std::fixed << std::setprecision(1) << mass << " kg";
        txt("mass  : ", x, y, sf::Color(180,180,200)); txt(ss.str(), x+75, y, sf::Color(200,220,255)); y+=18;
    }
    sep(y); y += 10;

    // Regime indicator
    txt("FRICTION REGIME", x, y, sf::Color(200,200,100), 12); y += 18;
    bool will_slide = incline::isInEquilibrium(
        theta_deg * std::numbers::pi_v<float> / 180.f, mu_s) == false;

    if (!launched) {
        if (will_slide)
            txt("WILL SLIDE  (tan(th) > mu_s)", x, y, sf::Color(255,100,80)); 
        else
            txt("STATIC  (tan(th) <= mu_s)", x, y, sf::Color(80,220,120));
        y += 18;
    } else {
        if (sliding)
            txt("KINETIC FRICTION", x, y, sf::Color(255,140,60));
        else
            txt("AT REST", x, y, sf::Color(80,220,120));
        y += 18;
    }
    sep(y); y += 10;

    // Live values
    txt("LIVE VALUES", x, y, sf::Color(200,200,100), 12); y += 18;
    if (launched) {
        std::ostringstream ss;
        ss << std::fixed << std::setprecision(3) << v << " m/s";
        txt("v     : ", x, y, sf::Color(180,180,200)); txt(ss.str(), x+75, y, sf::Color(80,220,120)); y+=18;
        ss.str(""); ss << std::fixed << std::setprecision(2) << t_sim << " s";
        txt("t     : ", x, y, sf::Color(180,180,200)); txt(ss.str(), x+75, y, sf::Color(200,200,220)); y+=18;
        if (at_bottom) { txt("REACHED BOTTOM", x, y, sf::Color(255,220,50)); y+=18; }
    } else {
        txt("-- press Space to launch --", x, y, sf::Color(100,100,130)); y+=18;
    }
    sep(y); y += 10;

    // Controls
    auto hint = [&](const std::string& s, float yy) {
        txt(s, x, yy, sf::Color(90,90,120), 11);
    };
    hint("Up/Down    : theta +/- 1 deg", y); y+=14;
    hint("K/Shift+K  : mu_k  +/- 0.01", y); y+=14;
    hint("S/Shift+S  : mu_s  +/- 0.01", y); y+=14;
    hint("M/Shift+M  : mass  +/- 0.5 kg", y); y+=14;
    hint("Space      : launch / reset", y); y+=14;
    hint("R          : reset defaults", y); y+=14;
    hint("F11        : fullscreen", y); y+=14;
    hint("Esc        : quit", y);

    if (paused && launched) {
        txt("  PAUSED  ", x, y + 20, sf::Color(255,200,50), 16);
    }
}

// ── Analytics (right panel) ───────────────────────────────────
void drawAnalytics(sf::RenderWindow& win, const sf::Font& font,
                   float theta_deg, float mu_s, float mu_k,
                   float mass, float v, float t_sim, bool launched) {
    float pw = 470.f, ph = 420.f;
    float px = win.getSize().x - pw - 15.f, py = 15.f;

    sf::RectangleShape bg({pw, ph});
    bg.setFillColor(sf::Color(20,20,30,230));
    bg.setOutlineColor(sf::Color(255,150,50));
    bg.setOutlineThickness(2);
    bg.setPosition(px, py);
    win.draw(bg);

    auto txt = [&](const std::string& s, float x, float y,
                   sf::Color col, int sz = 13) {
        sf::Text t(s, font, sz);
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

    float theta = theta_deg * std::numbers::pi_v<float> / 180.f;
    float g = 9.81f;
    float N   = static_cast<float>(incline::normalForce(mass, theta, g));
    float Fd  = static_cast<float>(incline::drivingForce(mass, theta, g));
    float fk  = static_cast<float>(incline::kineticFrictionForce(mass, theta, mu_k, g));
    float fs_max = static_cast<float>(incline::maxStaticFriction(mass, theta, mu_s, g));
    float a   = static_cast<float>(incline::accelerationDown(g, theta, mu_k));
    bool  eq  = incline::isInEquilibrium(theta, mu_s);

    float x = px+15.f, y = py+12.f;
    std::ostringstream ss;

    txt("PHYSICS ANALYTICS  --  Inclined Plane", x, y, sf::Color(150,255,150), 16); y+=30;

    txt("Force decomposition:", x, y, sf::Color(255,255,100), 14); y+=20;
    ss << "  N     = m*g*cos(th) = " << std::fixed << std::setprecision(2)
       << mass << "*9.81*cos(" << std::setprecision(1) << theta_deg
       << "d) = " << std::setprecision(2) << N << " N";
    txt(ss.str(), x, y, sf::Color(100,220,255)); y+=16; ss.str("");

    ss << "  W||   = m*g*sin(th) = " << std::setprecision(2) << Fd << " N  [downhill]";
    txt(ss.str(), x, y, sf::Color(255,220,80)); y+=16; ss.str("");

    ss << "  fk    = mu_k*N      = " << std::setprecision(3) << mu_k
       << "*" << std::setprecision(2) << N << " = " << fk << " N";
    txt(ss.str(), x, y, sf::Color(255,140,60)); y+=16; ss.str("");

    ss << "  fs_max= mu_s*N      = " << std::setprecision(3) << mu_s
       << "*" << std::setprecision(2) << N << " = " << fs_max << " N";
    txt(ss.str(), x, y, sf::Color(255,180,100)); y+=16; ss.str("");

    sep(x, y); y+=12;

    txt("Equilibrium check:", x, y, sf::Color(255,255,100), 14); y+=20;
    ss << "  tan(" << std::setprecision(1) << theta_deg << "d) = "
       << std::setprecision(3) << std::tan(theta)
       << (eq ? "  <=  " : "  >   ") << "mu_s = " << mu_s
       << (eq ? "  -> STATIC" : "  -> SLIDES");
    txt(ss.str(), x, y, eq ? sf::Color(80,220,120) : sf::Color(255,100,80)); y+=20; ss.str("");

    sep(x, y); y+=12;

    txt("Acceleration (sliding down):", x, y, sf::Color(255,255,100), 14); y+=20;
    ss << "  a = g*(sin(th) - mu_k*cos(th))";
    txt(ss.str(), x, y, sf::Color(200,200,200)); y+=16; ss.str("");
    ss << "  a = 9.81*(" << std::setprecision(3) << std::sin(theta)
       << " - " << mu_k << "*" << std::setprecision(3) << std::cos(theta)
       << ") = " << std::setprecision(3) << a << " m/s2";
    txt(ss.str(), x, y, a > 0 ? sf::Color(255,140,60) : sf::Color(80,220,120)); y+=20; ss.str("");

    sep(x, y); y+=12;

    if (launched) {
        txt("Live equations:", x, y, sf::Color(255,255,100), 14); y+=20;
        float v_analytical = a * t_sim;
        float d_analytical = 0.5f * a * t_sim * t_sim;
        ss << "  v(t) = a*t = " << std::setprecision(3) << a
           << "*" << std::setprecision(2) << t_sim
           << " = " << std::setprecision(3) << v_analytical << " m/s";
        txt(ss.str(), x, y, sf::Color(80,220,120)); y+=16; ss.str("");
        ss << "  d(t) = 1/2*a*t^2 = " << std::setprecision(3) << d_analytical << " m";
        txt(ss.str(), x, y, sf::Color(200,200,220)); y+=16; ss.str("");
        ss << "  v_sim = " << std::setprecision(3) << v << " m/s";
        txt(ss.str(), x, y, sf::Color(120,200,120)); y+=16; ss.str("");
    } else {
        txt("Angle of repose:", x, y, sf::Color(255,255,100), 14); y+=20;
        float theta_repose = static_cast<float>(incline::angleOfRepose(mu_s));
        ss << "  theta_max = arctan(mu_s) = arctan(" << mu_s
           << ") = " << std::setprecision(1)
           << (theta_repose * 180.f / std::numbers::pi_v<float>) << " deg";
        txt(ss.str(), x, y, sf::Color(200,200,220)); y+=16; ss.str("");
        ss << "  Current theta = " << std::setprecision(1) << theta_deg
           << " deg  " << (theta_deg > theta_repose * 180.f / std::numbers::pi_v<float>
               ? "> threshold -> will slide" : "<= threshold -> static");
        txt(ss.str(), x, y, sf::Color(180,180,200));
    }
}

// ── v(t) mini-graph ───────────────────────────────────────────
void drawVelocityGraph(sf::RenderWindow& win, const sf::Font& font,
                       const std::deque<float>& v_history,
                       float t_sim, float v_max) {
    float gw = 260.f, gh = 90.f;
    float gx = win.getSize().x / 2.f - gw / 2.f;
    float gy = win.getSize().y - gh - 20.f;

    sf::RectangleShape bg({gw, gh});
    bg.setFillColor(sf::Color(15,15,25,220));
    bg.setOutlineColor(sf::Color(80,80,100));
    bg.setOutlineThickness(1);
    bg.setPosition(gx, gy);
    win.draw(bg);

    sf::Text lbl("v(t)  [m/s]", font, 10);
    lbl.setFillColor(sf::Color(150,150,170));
    lbl.setPosition(gx+4, gy+2);
    win.draw(lbl);

    if (v_history.size() < 2 || v_max < 0.001f) return;

    float pad = 10.f;
    for (size_t i = 1; i < v_history.size(); ++i) {
        float x0 = gx + pad + (float)(i-1) / v_history.size() * (gw - 2*pad);
        float x1 = gx + pad + (float)(i)   / v_history.size() * (gw - 2*pad);
        float y0 = gy + gh - pad - (v_history[i-1] / v_max) * (gh - 2*pad);
        float y1 = gy + gh - pad - (v_history[i]   / v_max) * (gh - 2*pad);
        float alpha = 100.f + 155.f * i / v_history.size();
        sf::Vertex line[] = {
            {{x0, y0}, sf::Color(80, 220, 120, (sf::Uint8)alpha)},
            {{x1, y1}, sf::Color(80, 220, 120, (sf::Uint8)alpha)}
        };
        win.draw(line, 2, sf::Lines);
    }

    // Axis labels
    std::ostringstream ss;
    ss << std::fixed << std::setprecision(1) << v_max << " m/s";
    sf::Text top_lbl(ss.str(), font, 9);
    top_lbl.setFillColor(sf::Color(100,100,120));
    top_lbl.setPosition(gx + gw - 55, gy + 2);
    win.draw(top_lbl);
}

// =============================================================
int main() {
    const unsigned W = 1200, H = 760;
    sf::RenderWindow window(sf::VideoMode(W, H),
        "MajoranaLab -- Inclined Plane",
        sf::Style::Titlebar | sf::Style::Close);
    window.setFramerateLimit(60);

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

    // ── Physics state ─────────────────────────────────────────
    float theta_deg = 30.f;
    float mu_s      = 0.40f;
    float mu_k      = 0.25f;
    float mass      = 5.0f;

    float body_pos  = 0.f;   // distance along slope from top [m]
    float body_vel  = 0.f;   // speed along slope [m/s]
    float t_sim     = 0.f;
    bool  launched  = false;
    bool  sliding   = false;
    bool  at_bottom = false;
    bool  paused    = false;
    bool  isFullscreen = false;

    const float SLOPE_LEN = 80.f;  // meters
    const float G = 9.81f;

    std::deque<float> v_history;
    float v_max_seen = 0.1f;

    // ── Geometry helpers ──────────────────────────────────────
    // Slope drawn from top-left to bottom-right in screen space.
    // Origin of slope (top end) at screen coords (ox, oy).
    // Direction down the slope: (cos(-theta), sin(-theta)) ... wait:
    // slope goes right and downward:
    //   down-slope unit vec in screen: (cos θ, sin θ)  [y down in screen]

    auto rebuildGeom = [&](sf::Vector2f& slope_origin,
                            sf::Vector2f& slope_dir_screen,
                            float& px_per_m) {
        float winW = (float)window.getSize().x;
        float winH = (float)window.getSize().y;
        float theta = theta_deg * std::numbers::pi_v<float> / 180.f;

        // Slope occupies center-left area between HUD and analytics
        float area_x0 = 340.f, area_x1 = winW - 500.f;
        float area_y0 = 80.f,  area_y1 = winH - 130.f;

        // Scale: fit slope_len px into available space
        float avail_x = area_x1 - area_x0;
        float avail_y = area_y1 - area_y0;
        float slope_px_x = SLOPE_LEN * std::cos(theta);
        float slope_px_y = SLOPE_LEN * std::sin(theta);
        float scale = std::min(avail_x / slope_px_x, avail_y / slope_px_y) * 0.8f;
        px_per_m = scale;

        // Origin: top of slope
        float total_x = SLOPE_LEN * std::cos(theta) * scale;
        float total_y = SLOPE_LEN * std::sin(theta) * scale;
        slope_origin = {
            area_x0 + (avail_x - total_x) / 2.f,
            area_y0 + (avail_y - total_y) / 2.f
        };
        slope_dir_screen = { std::cos(theta), std::sin(theta) };
    };

    sf::Vector2f slope_origin, slope_dir_screen;
    float px_per_m;
    rebuildGeom(slope_origin, slope_dir_screen, px_per_m);

    sf::Clock clock;

    auto resetSim = [&]() {
        body_pos = 0.f; body_vel = 0.f;
        t_sim = 0.f; launched = false; sliding = false;
        at_bottom = false; paused = false;
        v_history.clear(); v_max_seen = 0.1f;
    };

    while (window.isOpen()) {
        sf::Event ev;
        while (window.pollEvent(ev)) {
            if (ev.type == sf::Event::Closed) window.close();
            if (ev.type == sf::Event::KeyPressed) {
                switch (ev.key.code) {
                    case sf::Keyboard::Escape: window.close(); break;
                    case sf::Keyboard::Space:
                        if (!launched) {
                            float theta = theta_deg * std::numbers::pi_v<float> / 180.f;
                            sliding = !incline::isInEquilibrium(theta, mu_s);
                            launched = true; paused = false;
                            clock.restart();
                        } else resetSim();
                        break;
                    case sf::Keyboard::R:
                        theta_deg = 30.f; mu_s = 0.40f; mu_k = 0.25f; mass = 5.0f;
                        resetSim();
                        rebuildGeom(slope_origin, slope_dir_screen, px_per_m);
                        break;
                    case sf::Keyboard::Up:
                        theta_deg = std::min(theta_deg + 1.f, 89.f);
                        resetSim();
                        rebuildGeom(slope_origin, slope_dir_screen, px_per_m);
                        break;
                    case sf::Keyboard::Down:
                        theta_deg = std::max(theta_deg - 1.f, 1.f);
                        resetSim();
                        rebuildGeom(slope_origin, slope_dir_screen, px_per_m);
                        break;
                    case sf::Keyboard::K:
                        if (ev.key.shift) mu_k = std::max(mu_k - 0.01f, 0.0f);
                        else              mu_k = std::min(mu_k + 0.01f, 1.5f);
                        mu_k = std::min(mu_k, mu_s); // ensure mu_k <= mu_s
                        resetSim(); break;
                    case sf::Keyboard::S:
                        if (ev.key.shift) mu_s = std::max(mu_s - 0.01f, mu_k);
                        else              mu_s = std::min(mu_s + 0.01f, 1.5f);
                        resetSim(); break;
                    case sf::Keyboard::M:
                        if (ev.key.shift) mass = std::max(mass - 0.5f, 0.5f);
                        else              mass = std::min(mass + 0.5f, 50.f);
                        resetSim(); break;
                    case sf::Keyboard::F11:
                        isFullscreen = !isFullscreen;
                        if (isFullscreen)
                            window.create(sf::VideoMode::getDesktopMode(),
                                "MajoranaLab -- Inclined Plane", sf::Style::Fullscreen);
                        else
                            window.create(sf::VideoMode(W, H),
                                "MajoranaLab -- Inclined Plane",
                                sf::Style::Titlebar | sf::Style::Close);
                        window.setFramerateLimit(60);
                        rebuildGeom(slope_origin, slope_dir_screen, px_per_m);
                        break;
                    default: break;
                }
            }
        }

        float dt = clock.restart().asSeconds();
        dt = std::min(dt, 0.05f);

        float theta = theta_deg * std::numbers::pi_v<float> / 180.f;

        // ── Physics update ────────────────────────────────────
        if (launched && !paused && !at_bottom) {
            if (sliding) {
                float a = static_cast<float>(incline::accelerationDown(G, theta, mu_k));
                body_vel += a * dt;
                if (body_vel < 0.f) { body_vel = 0.f; sliding = false; }
                body_pos += body_vel * dt;
                t_sim += dt;
                if (body_pos >= SLOPE_LEN) {
                    body_pos = SLOPE_LEN; at_bottom = true;
                }
            }
            // Record velocity history
            v_history.push_back(body_vel);
            if (v_history.size() > 300) v_history.pop_front();
            v_max_seen = std::max(v_max_seen, body_vel);
        }

        // ── Body screen position ──────────────────────────────
        sf::Vector2f body_screen =
            slope_origin + slope_dir_screen * (body_pos * px_per_m);

        // ── Draw ──────────────────────────────────────────────
        window.clear(sf::Color(10, 10, 18));

        // Background grid (subtle)
        for (float x = 340; x < window.getSize().x - 490; x += 30) {
            sf::Vertex v[] = {
                {{x, 0}, sf::Color(25,25,35)},
                {{x, (float)window.getSize().y}, sf::Color(25,25,35)}
            };
            window.draw(v, 2, sf::Lines);
        }
        for (float y = 0; y < (float)window.getSize().y; y += 30) {
            sf::Vertex v[] = {
                {{340, y}, sf::Color(25,25,35)},
                {{(float)window.getSize().x - 490, y}, sf::Color(25,25,35)}
            };
            window.draw(v, 2, sf::Lines);
        }

        // ── Slope surface ─────────────────────────────────────
        sf::Vector2f slope_end = slope_origin + slope_dir_screen * (SLOPE_LEN * px_per_m);

        // Ground triangle fill
        sf::ConvexShape ground(4);
        ground.setPoint(0, slope_origin);
        ground.setPoint(1, slope_end);
        ground.setPoint(2, {slope_end.x, slope_end.y});
        ground.setPoint(3, {slope_origin.x, slope_end.y});
        ground.setFillColor(sf::Color(40, 35, 30, 180));
        window.draw(ground);

        // Slope surface line
        sf::Vertex slope_line[] = {
            {slope_origin, sf::Color(150, 120, 80)},
            {slope_end,    sf::Color(150, 120, 80)}
        };
        window.draw(slope_line, 2, sf::Lines);

        // Base line
        sf::Vertex base_line[] = {
            {slope_end,    sf::Color(120, 100, 60)},
            {{slope_origin.x, slope_end.y}, sf::Color(120, 100, 60)}
        };
        window.draw(base_line, 2, sf::Lines);

        // Vertical line (height indicator)
        sf::Vertex vert_line[] = {
            {slope_origin, sf::Color(60,60,80)},
            {{slope_origin.x, slope_end.y}, sf::Color(60,60,80)}
        };
        window.draw(vert_line, 2, sf::Lines);

        // Angle arc
        {
            int pts = 20;
            float arc_r = 35.f;
            sf::VertexArray arc(sf::LineStrip, pts+1);
            for (int i = 0; i <= pts; ++i) {
                float a = (float)i / pts * theta;
                // From base (rightward) rotating upward to slope direction
                float ax = slope_end.x - arc_r * std::cos(a);  // left from base
                float ay = slope_end.y - arc_r * std::sin(a);  // upward
                // Actually angle is at bottom-left corner of the triangle
                float bx = slope_origin.x + arc_r * std::cos(a);
                float by = slope_end.y    - arc_r * std::sin(a);
                // Use bottom corner
                arc[i].position = {
                    slope_end.x - arc_r * std::cos(a),
                    slope_end.y - arc_r * std::sin(a)
                };
                arc[i].color = sf::Color(200,200,100,180);
                (void)ax; (void)ay; (void)bx; (void)by;
            }
            window.draw(arc);

            std::ostringstream ss;
            ss << std::fixed << std::setprecision(0) << theta_deg << "d";
            sf::Text t(ss.str(), font, 12);
            t.setFillColor(sf::Color(200,200,100));
            t.setPosition(slope_end.x - 65.f, slope_end.y - 26.f);
            window.draw(t);
        }

        // ── Trail ─────────────────────────────────────────────
        // (store trail as distance along slope)
        static std::deque<float> trail_pos;
        if (launched && !at_bottom)
            trail_pos.push_back(body_pos);
        else if (!launched)
            trail_pos.clear();
        if (trail_pos.size() > 200) trail_pos.pop_front();

        for (size_t i = 1; i < trail_pos.size(); ++i) {
            sf::Vector2f p0 = slope_origin + slope_dir_screen * (trail_pos[i-1] * px_per_m);
            sf::Vector2f p1 = slope_origin + slope_dir_screen * (trail_pos[i]   * px_per_m);
            float alpha = 200.f * i / trail_pos.size();
            sf::Vertex ln[] = {
                {p0, sf::Color(200,180,100,(sf::Uint8)(alpha*0.4f))},
                {p1, sf::Color(200,180,100,(sf::Uint8)alpha)}
            };
            window.draw(ln, 2, sf::Lines);
        }

        // ── Force vectors (drawn at body center) ──────────────
        // Force scale: 1 N -> 1.5 px
        float fs = 1.5f;

        // Normal direction (perpendicular to slope, pointing away from surface)
        // In screen space: slope goes (cos θ, sin θ), normal is (-sin θ, cos θ)
        // But screen y is downward, so normal away from surface = (-sin θ, -cos θ) ... let's think:
        // slope_dir_screen = (cos θ, sin θ)  [right and down]
        // Normal to slope pointing UP-LEFT (away from surface) = (-sin θ, cos θ) rotated...
        // Perpendicular CCW to (cos θ, sin θ) = (-sin θ, cos θ)
        // But surface is below the body, so normal points UP relative to slope = (-sin θ, cos θ)
        // In standard screen coordinates (y down): (-sin θ, cos θ) points up-right = correct for slope going right-down
        // Actually we need the normal pointing AWAY from the filled ground triangle
        // Ground is below/right of slope line, so normal from body toward upper-left: (-sin θ, -cos θ)? Let's just
        // use perpendicular that has negative y component (points upward on screen = -y):
        sf::Vector2f n_dir(-std::sin(theta), -std::cos(theta)); // screen normal away from surface

        float N_mag   = static_cast<float>(incline::normalForce(mass, theta, G));
        float Fd_mag  = static_cast<float>(incline::drivingForce(mass, theta, G));
        float fk_mag  = static_cast<float>(incline::kineticFrictionForce(mass, theta, mu_k, G));
        float fs_mag  = std::min(Fd_mag, static_cast<float>(incline::maxStaticFriction(mass, theta, mu_s, G)));
        float W_mag   = mass * G;

        // Weight (straight down in screen)
        drawArrow(window, body_screen, {0.f, W_mag * fs},
                  sf::Color(255, 220, 50));

        // Normal force (perpendicular to slope, away from surface)
        drawArrow(window, body_screen, n_dir * (N_mag * fs),
                  sf::Color(100, 220, 255));

        // Friction (along slope, opposing motion = up the slope)
        float f_draw = sliding ? fk_mag : fs_mag;
        sf::Color f_col = sliding ? sf::Color(255,140,60) : sf::Color(255,180,100);
        drawArrow(window, body_screen, -slope_dir_screen * (f_draw * fs), f_col);

        // Net force along slope
        float net = Fd_mag - (sliding ? fk_mag : fs_mag);
        if (std::abs(net) > 0.5f)
            drawArrow(window, body_screen,
                      slope_dir_screen * (net * fs) * (net > 0 ? 1.f : -1.f),
                      sf::Color(255, 255, 255, 180));

        // ── Force labels ──────────────────────────────────────
        auto flabel = [&](const std::string& s, sf::Vector2f pos, sf::Color col) {
            sf::Text t(s, font, 11);
            t.setFillColor(col);
            t.setPosition(pos);
            window.draw(t);
        };
        flabel("W", body_screen + sf::Vector2f(4, W_mag * fs * 0.5f),
               sf::Color(255,220,50));
        flabel("N", body_screen + n_dir * (N_mag * fs) + sf::Vector2f(-14, -4),
               sf::Color(100,220,255));
        flabel(sliding ? "fk" : "fs",
               body_screen - slope_dir_screen * (f_draw * fs) - sf::Vector2f(4, 14),
               f_col);

        // ── Body ──────────────────────────────────────────────
        float block_hw = 14.f;
        sf::ConvexShape block(4);
        // Draw a square aligned with the slope
        sf::Vector2f perp(-std::sin(theta), -std::cos(theta)); // up from slope
        block.setPoint(0, body_screen - slope_dir_screen * block_hw - perp * block_hw);
        block.setPoint(1, body_screen + slope_dir_screen * block_hw - perp * block_hw);
        block.setPoint(2, body_screen + slope_dir_screen * block_hw + perp * block_hw);
        block.setPoint(3, body_screen - slope_dir_screen * block_hw + perp * block_hw);
        block.setFillColor(at_bottom ? sf::Color(180,140,80) : sf::Color(220,180,100));
        block.setOutlineColor(sf::Color(255,220,150));
        block.setOutlineThickness(1.5f);
        window.draw(block);

        // State label on block
        {
            sf::Text st(sliding ? ">" : "=", font, 14);
            st.setFillColor(sf::Color(40,40,30));
            st.setOrigin(st.getLocalBounds().width/2, st.getLocalBounds().height/2);
            st.setPosition(body_screen + sf::Vector2f(0, -2));
            window.draw(st);
        }

        // ── Panels ────────────────────────────────────────────
        drawVelocityGraph(window, font, v_history, t_sim, v_max_seen);
        drawHUD(window, font, theta_deg, mu_s, mu_k, mass,
                body_vel, t_sim, launched, sliding, paused, at_bottom);
        drawAnalytics(window, font, theta_deg, mu_s, mu_k, mass,
                      body_vel, t_sim, launched);

        // ── Legend ────────────────────────────────────────────
        {
            float lx = 340.f, ly = window.getSize().y - 115.f;
            sf::RectangleShape lb({240.f, 100.f});
            lb.setFillColor(sf::Color(15,15,25,210));
            lb.setOutlineColor(sf::Color(80,80,100));
            lb.setOutlineThickness(1);
            lb.setPosition(lx, ly);
            window.draw(lb);

            auto leg = [&](const std::string& s, float x, float y, sf::Color c) {
                sf::Text t(s, font, 11);
                t.setFillColor(c);
                t.setPosition(x, y);
                window.draw(t);
            };
            leg("FORCE LEGEND",          lx+8, ly+6,  sf::Color(180,180,180));
            leg("W  = Weight (gravity)", lx+8, ly+22, sf::Color(255,220,50));
            leg("N  = Normal force",     lx+8, ly+36, sf::Color(100,220,255));
            leg("fk = Kinetic friction", lx+8, ly+50, sf::Color(255,140,60));
            leg("fs = Static friction",  lx+8, ly+64, sf::Color(255,180,100));
            leg("-- = Net force",        lx+8, ly+78, sf::Color(255,255,255,180));
        }

        window.display();
    }
    return 0;
}