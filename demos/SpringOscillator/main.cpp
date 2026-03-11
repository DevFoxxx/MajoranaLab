#include <iostream>
// =============================================================
//  MajoranaLab :: demos/SpringOscillator/main.cpp
//
//  Interactive Spring-Mass Oscillator (SHM) simulator.
//
//  Shows:
//    - Horizontal spring-mass system with Hooke's law
//    - Animated coil spring rendering
//    - Force vector F = -k*x (Hooke, red)
//    - Real-time KE/PE/Total energy bars + plot
//    - Phase portrait (x vs v) drawn in real time
//    - Damping toggle (underdamped, critically damped)
//
//  Controls:
//    Left/Right     — change initial displacement x0 (+/- 0.1 m)
//    K / Shift+K    — change spring constant k (+/- 5 N/m)
//    M / Shift+M    — change mass (+/- 0.1 kg)
//    D / Shift+D    — change damping coefficient b (+/- 0.05)
//    Space          — launch / reset
//    R              — reset all defaults
//    F11            — fullscreen toggle
//    Escape         — quit
// =============================================================

#include <SFML/Graphics.hpp>
#include "core/dynamics/Spring.hpp"
#include <cmath>
#include <numbers>
#include <sstream>
#include <iomanip>
#include <vector>
#include <deque>
#include <algorithm>

using namespace majorana;

static const float PI = std::numbers::pi_v<float>;

// ── Arrow helper ──────────────────────────────────────────────
void drawArrow(sf::RenderWindow& win,
               sf::Vector2f origin, sf::Vector2f dir,
               sf::Color col) {
    float len = std::sqrt(dir.x*dir.x + dir.y*dir.y);
    if (len < 2.f) return;
    sf::Vertex ln[] = {{origin, col}, {origin+dir, col}};
    win.draw(ln, 2, sf::Lines);
    float ang = std::atan2(dir.y, dir.x);
    sf::ConvexShape head(3);
    float hs = 8.f;
    head.setPoint(0,{0,0});
    head.setPoint(1,{-hs, hs*0.4f});
    head.setPoint(2,{-hs,-hs*0.4f});
    head.setFillColor(col);
    head.setPosition(origin+dir);
    head.setRotation(ang*180.f/PI);
    win.draw(head);
}

// ── Animated coil spring ──────────────────────────────────────
void drawSpring(sf::RenderWindow& win,
                float x_anchor, float y,
                float x_mass, float coils = 14.f) {
    float total_len = x_mass - x_anchor;
    float amplitude = 14.f;
    int pts = (int)(coils * 20);
    sf::VertexArray va(sf::LineStrip, pts+1);
    for (int i = 0; i <= pts; ++i) {
        float t = (float)i / pts;
        float px = x_anchor + t * total_len;
        float py = y + amplitude * std::sin(t * coils * 2.f * PI);
        float brightness = 160 + (int)(80.f * std::abs(std::sin(t * coils * PI)));
        va[i].position = {px, py};
        va[i].color = sf::Color(brightness, brightness, 90, 220);
    }
    win.draw(va);
}

// ── HUD left panel ────────────────────────────────────────────
void drawHUD(sf::RenderWindow& win, const sf::Font& font,
             float k, float mass, float b_damp,
             float x, float v, float t_sim,
             bool launched, float x0, float omega0) {

    sf::RectangleShape panel({310.f, 560.f});
    panel.setFillColor(sf::Color(15,15,25,225));
    panel.setOutlineColor(sf::Color(100,100,255));
    panel.setOutlineThickness(2);
    panel.setPosition(15, 15);
    win.draw(panel);

    auto txt = [&](const std::string& s, float px, float py,
                   sf::Color col, int sz = 14) {
        sf::Text t(s, font, sz);
        t.setFillColor(col);
        t.setPosition(px, py);
        win.draw(t);
    };
    auto sep = [&](float y) {
        sf::RectangleShape s({270.f, 1.f});
        s.setFillColor(sf::Color(60,60,80));
        s.setPosition(25, y);
        win.draw(s);
    };

    std::ostringstream ss;
    float px = 25.f, py = 22.f;
    txt("MajoranaLab", px, py, sf::Color(100,200,255), 17); py+=28;
    txt("Spring Oscillator", px, py, sf::Color(160,160,180), 13); py+=22;
    sep(py); py+=10;

    txt("PARAMETERS", px, py, sf::Color(200,200,100), 12); py+=18;
    ss << std::fixed << std::setprecision(2) << x0 << " m";
    txt("x0    : ", px, py, sf::Color(180,180,200)); txt(ss.str(), px+75, py, sf::Color(255,220,80)); py+=18; ss.str("");
    ss << std::fixed << std::setprecision(1) << k << " N/m";
    txt("k     : ", px, py, sf::Color(180,180,200)); txt(ss.str(), px+75, py, sf::Color(100,220,255)); py+=18; ss.str("");
    ss << std::fixed << std::setprecision(2) << mass << " kg";
    txt("mass  : ", px, py, sf::Color(180,180,200)); txt(ss.str(), px+75, py, sf::Color(200,220,255)); py+=18; ss.str("");
    ss << std::fixed << std::setprecision(3) << b_damp << " N*s/m";
    txt("b     : ", px, py, sf::Color(180,180,200)); txt(ss.str(), px+75, py, sf::Color(255,160,120)); py+=18; ss.str("");
    sep(py); py+=10;

    txt("SHM QUANTITIES", px, py, sf::Color(200,200,100), 12); py+=18;
    ss << std::fixed << std::setprecision(3) << omega0 << " rad/s";
    txt("omega0: ", px, py, sf::Color(180,180,200)); txt(ss.str(), px+80, py, sf::Color(200,200,255)); py+=18; ss.str("");
    float T = (omega0 > 0.01f) ? 2.f*PI/omega0 : 0.f;
    ss << std::fixed << std::setprecision(3) << T << " s";
    txt("T     : ", px, py, sf::Color(180,180,200)); txt(ss.str(), px+80, py, sf::Color(180,180,255)); py+=18; ss.str("");
    float f0 = (T > 0.001f) ? 1.f/T : 0.f;
    ss << std::fixed << std::setprecision(3) << f0 << " Hz";
    txt("f     : ", px, py, sf::Color(180,180,200)); txt(ss.str(), px+80, py, sf::Color(160,160,255)); py+=18; ss.str("");

    float crit = 2.f * std::sqrt(k * mass);
    ss << std::fixed << std::setprecision(3) << crit << " N*s/m";
    txt("b_crit: ", px, py, sf::Color(180,180,200)); txt(ss.str(), px+80, py, sf::Color(200,160,200)); py+=18; ss.str("");

    std::string regime;
    sf::Color rcol;
    if (b_damp < crit - 0.01f)      { regime = "UNDERDAMPED";   rcol = sf::Color(80,220,120); }
    else if (b_damp < crit + 0.01f) { regime = "CRITICAL";      rcol = sf::Color(255,220,50); }
    else                              { regime = "OVERDAMPED";   rcol = sf::Color(255,100,80); }
    txt(regime, px, py, rcol, 13); py+=20;
    sep(py); py+=10;

    if (launched) {
        txt("LIVE", px, py, sf::Color(200,200,100), 12); py+=18;
        ss << std::fixed << std::setprecision(4) << x << " m";
        txt("x(t)  : ", px, py, sf::Color(180,180,200)); txt(ss.str(), px+75, py, sf::Color(100,220,255)); py+=18; ss.str("");
        ss << std::fixed << std::setprecision(4) << v << " m/s";
        txt("v(t)  : ", px, py, sf::Color(180,180,200)); txt(ss.str(), px+75, py, sf::Color(80,220,120)); py+=18; ss.str("");
        ss << std::fixed << std::setprecision(2) << t_sim << " s";
        txt("t     : ", px, py, sf::Color(180,180,200)); txt(ss.str(), px+75, py, sf::Color(200,200,200)); py+=18; ss.str("");
        sep(py); py+=10;
    } else {
        txt("Press Space to launch", px, py, sf::Color(100,100,130)); py+=22;
        sep(py); py+=10;
    }

    // Controls
    auto hint = [&](const std::string& s, float yy) {
        txt(s, px, yy, sf::Color(90,90,120), 11);
    };
    hint("Left/Right : x0  +/- 0.1 m",  py); py+=14;
    hint("K/Shift+K  : k   +/- 5 N/m",  py); py+=14;
    hint("M/Shift+M  : mass+/- 0.1 kg",  py); py+=14;
    hint("D/Shift+D  : b   +/- 0.05",    py); py+=14;
    hint("Space      : launch / reset",   py); py+=14;
    hint("R          : reset defaults",   py); py+=14;
    hint("F11        : fullscreen",       py); py+=14;
    hint("Esc        : quit",             py);
}

// ── Analytics right panel ─────────────────────────────────────
void drawAnalytics(sf::RenderWindow& win, const sf::Font& font,
                   float k, float mass, float b_damp,
                   float x, float v, float x0, float t_sim, bool launched) {
    float pw = 430.f, ph = 520.f;
    float px = win.getSize().x - pw - 15.f, py = 15.f;

    sf::RectangleShape bg({pw, ph});
    bg.setFillColor(sf::Color(20,20,30,230));
    bg.setOutlineColor(sf::Color(255,150,50));
    bg.setOutlineThickness(2);
    bg.setPosition(px, py);
    win.draw(bg);

    auto txt = [&](const std::string& s, float x2, float y2,
                   sf::Color col, int sz = 13) {
        sf::Text t(s, font, sz);
        t.setFillColor(col);
        t.setPosition(x2, y2);
        win.draw(t);
    };
    auto sep = [&](float x2, float y2) {
        sf::RectangleShape s({pw-30.f, 1.f});
        s.setFillColor(sf::Color(80,80,80));
        s.setPosition(x2, y2);
        win.draw(s);
    };

    float xe = px+15.f, ye = py+12.f;
    std::ostringstream ss;

    txt("PHYSICS ANALYTICS  --  SHM", xe, ye, sf::Color(150,255,150), 16); ye+=30;

    float omega0 = std::sqrt(k / mass);
    float KE = 0.5f * mass * v * v;
    float PE = static_cast<float>(spring::potentialEnergy(k, x));
    float E  = KE + PE;
    float E0 = static_cast<float>(spring::potentialEnergy(k, x0)); // initial (v0=0)

    txt("Energy breakdown:", xe, ye, sf::Color(255,255,100), 14); ye+=20;
    ss << "  KE = 1/2*m*v^2 = " << std::fixed << std::setprecision(3)
       << KE << " J";
    txt(ss.str(), xe, ye, sf::Color(80,220,120)); ye+=16; ss.str("");
    ss << "  PE = 1/2*k*x^2 = " << std::fixed << std::setprecision(3)
       << PE << " J";
    txt(ss.str(), xe, ye, sf::Color(255,180,80)); ye+=16; ss.str("");
    ss << "  E  = KE + PE   = " << std::fixed << std::setprecision(3)
       << E  << " J";
    txt(ss.str(), xe, ye, sf::Color(200,220,255)); ye+=16; ss.str("");
    ss << "  E0 (initial)   = " << std::fixed << std::setprecision(3)
       << E0 << " J";
    txt(ss.str(), xe, ye, sf::Color(150,150,180)); ye+=20; ss.str("");
    sep(xe, ye); ye+=12;

    // Energy bars
    txt("Energy visualisation:", xe, ye, sf::Color(255,255,100), 14); ye+=20;
    float bar_max_w = pw - 30.f;
    auto drawBar = [&](const std::string& lbl, float val, float maxv,
                       sf::Color col, float& yb) {
        sf::Text t(lbl, font, 11);
        t.setFillColor(sf::Color(200,200,200));
        t.setPosition(xe, yb);
        win.draw(t);

        ss.str(""); ss << std::fixed << std::setprecision(3) << val << " J";
        sf::Text vt(ss.str(), font, 10);
        vt.setFillColor(sf::Color(220,220,220));
        float textWidth = vt.getLocalBounds().width;
        vt.setPosition(xe + bar_max_w - textWidth, yb); 
        win.draw(vt);

        sf::RectangleShape bg2({bar_max_w, 12.f});
        bg2.setFillColor(sf::Color(30,30,40));
        bg2.setPosition(xe, yb+16);
        win.draw(bg2);

        float fill = (maxv > 0) ? std::clamp(val / maxv, 0.f, 1.f) : 0.f;
        sf::RectangleShape bar({bar_max_w * fill, 12.f});
        bar.setFillColor(col);
        bar.setPosition(xe, yb+16);
        win.draw(bar);

        yb += 38;
    };
    float maxE = std::max(E0, 0.01f);
    drawBar("KE (kinetic)", KE, maxE, sf::Color(80,200,100,200), ye);
    drawBar("PE (elastic)", PE, maxE, sf::Color(255,180,80,200), ye);
    drawBar("E  (total)",   E,  maxE, sf::Color(120,150,255,200), ye);
    sep(xe, ye); ye+=12;

    txt("Hooke's law:", xe, ye, sf::Color(255,255,100), 14); ye+=20;
    float Fspring = static_cast<float>(spring::force1D(k, x));
    ss << "  F = -k*x = -" << std::fixed << std::setprecision(1)
       << k << "*" << std::setprecision(3) << x
       << " = " << std::setprecision(3) << Fspring << " N";
    txt(ss.str(), xe, ye, sf::Color(255,100,100)); ye+=16; ss.str("");
    sep(xe, ye); ye+=12;

    txt("ODE and analytical solution:", xe, ye, sf::Color(255,255,100), 14); ye+=20;
    txt("  m*x'' + b*x' + k*x = 0", xe, ye, sf::Color(200,200,200)); ye+=16;
    ss << "  omega0 = sqrt(k/m) = " << std::fixed << std::setprecision(3) << omega0 << " rad/s";
    txt(ss.str(), xe, ye, sf::Color(180,180,255)); ye+=16; ss.str("");

    float crit = 2.f * std::sqrt(k * mass);
    if (b_damp < crit - 0.01f) {
        float wd = std::sqrt(omega0*omega0 - (b_damp/(2*mass))*(b_damp/(2*mass)));
        ss << "  omega_d = " << std::fixed << std::setprecision(3) << wd << " rad/s (damped)";
        txt(ss.str(), xe, ye, sf::Color(150,220,150)); ye+=16; ss.str("");
        txt("  x(t) = A*e^(-bt/2m)*cos(omega_d*t)", xe, ye, sf::Color(180,180,200)); ye+=16;
    } else {
        txt("  Critically/overdamped: no oscillation", xe, ye, sf::Color(255,180,80)); ye+=16;
    }
}

// ── Phase portrait ────────────────────────────────────────────
void drawPhasePortrait(sf::RenderWindow& win, const sf::Font& font,
                       const std::deque<sf::Vector2f>& phase_hist,
                       float x_max, float v_max) {
    float pw = 200.f, ph = 200.f;
    float px = (win.getSize().x - pw) / 2.f;
    float py = win.getSize().y - ph - 20.f;

    sf::RectangleShape bg({pw, ph});
    bg.setFillColor(sf::Color(15,15,25,220));
    bg.setOutlineColor(sf::Color(80,80,100));
    bg.setOutlineThickness(1);
    bg.setPosition(px, py);
    win.draw(bg);

    // Axes
    float cx = px + pw/2.f, cy = py + ph/2.f;
    sf::Vertex ax[] = {{{px+5, cy}, sf::Color(60,60,80)}, {{px+pw-5, cy}, sf::Color(60,60,80)}};
    sf::Vertex ay[] = {{{cx, py+5}, sf::Color(60,60,80)}, {{cx, py+ph-5}, sf::Color(60,60,80)}};
    win.draw(ax, 2, sf::Lines);
    win.draw(ay, 2, sf::Lines);

    sf::Text lbl("Phase (x,v)", font, 9);
    lbl.setFillColor(sf::Color(120,120,140));
    lbl.setPosition(px+3, py+2);
    win.draw(lbl);

    sf::Text xl("x", font, 9);
    xl.setFillColor(sf::Color(100,100,130));
    xl.setPosition(px+pw-14, cy-12);
    win.draw(xl);

    sf::Text yl("v", font, 9);
    yl.setFillColor(sf::Color(100,100,130));
    yl.setPosition(cx+3, py+3);
    win.draw(yl);

    if (phase_hist.size() < 2 || x_max < 0.001f || v_max < 0.001f) return;

    float pad = 12.f;
    for (size_t i = 1; i < phase_hist.size(); ++i) {
        auto toScreen = [&](sf::Vector2f p) -> sf::Vector2f {
            return {
                cx + (p.x / x_max) * (pw/2.f - pad),
                cy - (p.y / v_max) * (ph/2.f - pad)
            };
        };
        float alpha = 80.f + 175.f * i / phase_hist.size();
        float hue = (float)i / phase_hist.size();
        sf::Vertex ln[] = {
            {toScreen(phase_hist[i-1]),
             sf::Color((sf::Uint8)(100+hue*155), (sf::Uint8)(220-hue*120), 255, (sf::Uint8)alpha)},
            {toScreen(phase_hist[i]),
             sf::Color((sf::Uint8)(100+hue*155), (sf::Uint8)(220-hue*120), 255, (sf::Uint8)alpha)}
        };
        win.draw(ln, 2, sf::Lines);
    }
}

// ── x(t) mini-graph ───────────────────────────────────────────
void drawXGraph(sf::RenderWindow& win, const sf::Font& font,
                const std::deque<float>& x_hist, float x_max_abs) {
    float gw = 220.f, gh = 90.f;
    // Position left of phase portrait
    float gx = (win.getSize().x - 200.f) / 2.f - gw - 20.f;
    float gy = win.getSize().y - gh - 65.f;

    sf::RectangleShape bg({gw, gh});
    bg.setFillColor(sf::Color(15,15,25,220));
    bg.setOutlineColor(sf::Color(80,80,100));
    bg.setOutlineThickness(1);
    bg.setPosition(gx, gy);
    win.draw(bg);

    sf::Text lbl("x(t)  [m]", font, 10);
    lbl.setFillColor(sf::Color(150,150,170));
    lbl.setPosition(gx+4, gy+2);
    win.draw(lbl);

    // Zero line
    float cy = gy + gh / 2.f;
    sf::Vertex zl[] = {{{gx+5, cy}, sf::Color(50,50,70)}, {{gx+gw-5, cy}, sf::Color(50,50,70)}};
    win.draw(zl, 2, sf::Lines);

    if (x_hist.size() < 2 || x_max_abs < 0.001f) return;
    float pad = 10.f;
    for (size_t i = 1; i < x_hist.size(); ++i) {
        float x0 = gx + pad + (float)(i-1) / x_hist.size() * (gw - 2*pad);
        float x1 = gx + pad + (float)(i)   / x_hist.size() * (gw - 2*pad);
        float y0 = cy - (x_hist[i-1] / x_max_abs) * (gh/2.f - pad);
        float y1 = cy - (x_hist[i]   / x_max_abs) * (gh/2.f - pad);
        float alpha = 80.f + 175.f * i / x_hist.size();
        sf::Vertex line[] = {
            {{x0,y0}, sf::Color(100,200,255,(sf::Uint8)alpha)},
            {{x1,y1}, sf::Color(100,200,255,(sf::Uint8)alpha)}
        };
        win.draw(line, 2, sf::Lines);
    }
}

// =============================================================
int main() {
    const unsigned W = 1280, H = 800;
    sf::RenderWindow window(sf::VideoMode(W, H),
        "MajoranaLab -- Spring Oscillator",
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

    bool isFullscreen = false;

    // ── Physics state ─────────────────────────────────────────
    float k      = 20.f;  // N/m
    float mass   = 1.0f;  // kg
    float b_damp = 0.1f;  // N*s/m (very light damping)
    float x0     = 1.5f;  // m initial displacement

    float x = 0.f, v = 0.f;
    float t_sim = 0.f;
    bool launched = false;

    std::deque<float>         x_hist;
    std::deque<sf::Vector2f>  phase_hist;
    float x_max_abs = 0.01f;
    float v_max_abs = 0.01f;

    auto resetSim = [&]() {
        x = 0.f; v = 0.f; t_sim = 0.f; launched = false;
        x_hist.clear(); phase_hist.clear();
        x_max_abs = 0.01f; v_max_abs = 0.01f;
    };

    // ── Screen geometry ───────────────────────────────────────
    // Wall on left, mass on right, spring between
    // Equilibrium position of mass centre in screen space
    auto eqPos = [&]() -> float {
        float area_x0 = 340.f;
        float area_x1 = (float)window.getSize().x - 450.f;
        return (area_x0 + area_x1) / 2.f;
    };

    // Scale: 1 m = 120 px
    float px_per_m = 120.f;
    float wall_x  = 340.f;
    float mass_y  = 320.f; // vertical centre of mass
    float mass_hw = 28.f;  // half-width of mass block

    sf::Clock clock;

    while (window.isOpen()) {
        sf::Event ev;
        while (window.pollEvent(ev)) {
            if (ev.type == sf::Event::Closed) window.close();
            if (ev.type == sf::Event::KeyPressed) {
                switch (ev.key.code) {
                    case sf::Keyboard::Escape: window.close(); break;
                    case sf::Keyboard::Space:
                        if (!launched) {
                            x = x0; v = 0.f; t_sim = 0.f;
                            launched = true;
                            x_hist.clear(); phase_hist.clear();
                            x_max_abs = std::abs(x0) + 0.01f;
                            v_max_abs = 0.01f;
                        } else resetSim();
                        break;
                    case sf::Keyboard::R:
                        k=20.f; mass=1.0f; b_damp=0.1f; x0=1.5f;
                        resetSim(); break;
                    case sf::Keyboard::Right:
                        x0 = std::min(x0 + 0.1f, 2.5f); resetSim(); break;
                    case sf::Keyboard::Left:
                        x0 = std::max(x0 - 0.1f, 0.1f); resetSim(); break;
                    case sf::Keyboard::K:
                        if (ev.key.shift) k = std::max(k - 5.f, 1.f);
                        else              k = std::min(k + 5.f, 200.f);
                        resetSim(); break;
                    case sf::Keyboard::M:
                        if (ev.key.shift) mass = std::max(mass - 0.1f, 0.1f);
                        else              mass = std::min(mass + 0.1f, 10.f);
                        resetSim(); break;
                    case sf::Keyboard::D:
                        if (ev.key.shift) b_damp = std::max(b_damp - 0.05f, 0.f);
                        else              b_damp = std::min(b_damp + 0.05f, 20.f);
                        resetSim(); break;
                    case sf::Keyboard::F11:
                        isFullscreen = !isFullscreen;
                        if (isFullscreen)
                            window.create(sf::VideoMode::getDesktopMode(),
                                "MajoranaLab -- Spring Oscillator", sf::Style::Fullscreen);
                        else
                            window.create(sf::VideoMode(W, H),
                                "MajoranaLab -- Spring Oscillator",
                                sf::Style::Titlebar | sf::Style::Close);
                        window.setFramerateLimit(60);
                        resetSim();
                        break;
                    default: break;
                }
            }
        }

        float dt = clock.restart().asSeconds();
        dt = std::min(dt, 0.05f);

        // ── Physics (RK4) ─────────────────────────────────────
        if (launched) {
            const int SUB = 16;
            float sdt = dt / SUB;
            for (int s = 0; s < SUB; ++s) {
                // dx/dt = v
                // dv/dt = (-k*x - b*v) / m
                auto dv = [&](float xi, float vi) {
                    return (-k * xi - b_damp * vi) / mass;
                };
                // RK4
                float k1x = v,             k1v = dv(x, v);
                float k2x = v+sdt/2*k1v,   k2v = dv(x+sdt/2*k1x, v+sdt/2*k1v);
                float k3x = v+sdt/2*k2v,   k3v = dv(x+sdt/2*k2x, v+sdt/2*k2v);
                float k4x = v+sdt*k3v,     k4v = dv(x+sdt*k3x,   v+sdt*k3v);
                x += sdt/6.f * (k1x + 2*k2x + 2*k3x + k4x);
                v += sdt/6.f * (k1v + 2*k2v + 2*k3v + k4v);
            }
            t_sim += dt;

            x_hist.push_back(x);
            if (x_hist.size() > 400) x_hist.pop_front();
            phase_hist.push_back({x, v});
            if (phase_hist.size() > 600) phase_hist.pop_front();
            x_max_abs = std::max(x_max_abs, std::abs(x));
            v_max_abs = std::max(v_max_abs, std::abs(v));
        }

        // ── Draw ──────────────────────────────────────────────
        window.clear(sf::Color(10, 10, 18));

        float disp_x = launched ? x : x0;
        float eq_x   = eqPos();
        float mass_screen_x = eq_x + disp_x * px_per_m;

        // Grid
        for (float gx2 = 340.f; gx2 < window.getSize().x - 440.f; gx2 += 30.f) {
            sf::Vertex gv[] = {{{gx2,0},{25,25,35}},{{gx2,(float)window.getSize().y},{25,25,35}}};
            window.draw(gv, 2, sf::Lines);
        }
        for (float gy2 = 0.f; gy2 < (float)window.getSize().y; gy2 += 30.f) {
            sf::Vertex gv[] = {{{340,gy2},{25,25,35}},{{(float)window.getSize().x-440,gy2},{25,25,35}}};
            window.draw(gv, 2, sf::Lines);
        }

        // Wall (left anchor)
        sf::RectangleShape wall({20.f, 120.f});
        wall.setFillColor(sf::Color(80,60,50));
        wall.setOutlineColor(sf::Color(120,100,80));
        wall.setOutlineThickness(2);
        wall.setPosition(wall_x - 20.f, mass_y - 60.f);
        window.draw(wall);
        // Wall hatch lines
        for (int i = 0; i < 7; ++i) {
            sf::Vertex h[] = {
                {{wall_x - 20.f, mass_y - 60.f + i*18.f}, sf::Color(60,50,40)},
                {{wall_x - 5.f,  mass_y - 60.f + i*18.f - 12.f}, sf::Color(60,50,40)}
            };
            window.draw(h, 2, sf::Lines);
        }

        // Equilibrium marker
        sf::Vertex eq_mark[] = {
            {{eq_x, mass_y - 60.f}, sf::Color(60,60,80)},
            {{eq_x, mass_y + 60.f}, sf::Color(60,60,80)}
        };
        window.draw(eq_mark, 2, sf::Lines);
        {
            sf::Text em("x=0", font, 10);
            em.setFillColor(sf::Color(60,60,80));
            em.setPosition(eq_x + 3, mass_y - 58.f);
            window.draw(em);
        }

        // Spring (wall anchor → left face of mass)
        float spring_end = mass_screen_x - mass_hw;
        if (spring_end > wall_x + 5.f)
            drawSpring(window, wall_x, mass_y, spring_end);

        // Displacement arrow (from eq to mass)
        if (std::abs(disp_x) > 0.02f) {
            drawArrow(window, {eq_x, mass_y - 50.f},
                      {disp_x * px_per_m, 0.f},
                      sf::Color(200, 200, 100, 180));
            std::ostringstream ss;
            ss << "x=" << std::fixed << std::setprecision(2) << disp_x << "m";
            sf::Text xl(ss.str(), font, 10);
            xl.setFillColor(sf::Color(200,200,100));
            xl.setPosition(eq_x + disp_x * px_per_m * 0.5f - 15.f, mass_y - 66.f);
            window.draw(xl);
        }

        // Hooke force arrow (on mass, toward eq)
        float F_spring = static_cast<float>(spring::force1D(k, disp_x));
        float F_draw   = -F_spring * px_per_m * 0.3f; // direction toward eq
        drawArrow(window,
                  {mass_screen_x + (F_draw > 0 ? mass_hw : -mass_hw), mass_y},
                  {F_draw, 0.f},
                  sf::Color(255, 100, 100));

        // Velocity arrow
        if (launched && std::abs(v) > 0.01f) {
            drawArrow(window,
                      {mass_screen_x, mass_y + mass_hw + 6.f},
                      {v * px_per_m * 0.3f, 0.f},
                      sf::Color(80, 220, 120));
        }

        // Mass block
        sf::RectangleShape block({mass_hw*2.f, mass_hw*2.f});
        block.setOrigin(mass_hw, mass_hw);
        block.setPosition(mass_screen_x, mass_y);
        // Colour based on speed
        float spd_norm = std::min(std::abs(v) / 5.f, 1.f);
        block.setFillColor(sf::Color(
            (sf::Uint8)(60  + spd_norm*80),
            (sf::Uint8)(100 + spd_norm*40),
            (sf::Uint8)(200 + spd_norm*55)
        ));
        block.setOutlineColor(sf::Color(180, 200, 255));
        block.setOutlineThickness(2.f);
        window.draw(block);
        {
            std::ostringstream ss;
            ss << std::fixed << std::setprecision(1) << mass << "kg";
            sf::Text ml(ss.str(), font, 10);
            ml.setFillColor(sf::Color(220,220,255));
            ml.setOrigin(ml.getLocalBounds().width/2, ml.getLocalBounds().height/2);
            ml.setPosition(mass_screen_x, mass_y);
            window.draw(ml);
        }

        // Friction track
        sf::RectangleShape track({spring_end - wall_x + mass_hw*2.f, 4.f});
        track.setFillColor(sf::Color(60,55,50));
        track.setPosition(wall_x, mass_y + mass_hw);
        window.draw(track);

        // Force legend
        {
            float lx = 340.f, ly = window.getSize().y - 85.f;
            sf::RectangleShape lb({200.f, 72.f});
            lb.setFillColor(sf::Color(15,15,25,210));
            lb.setOutlineColor(sf::Color(80,80,100));
            lb.setOutlineThickness(1);
            lb.setPosition(lx, ly);
            window.draw(lb);
            auto leg = [&](const std::string& s, float x2, float y2, sf::Color c) {
                sf::Text t(s, font, 11);
                t.setFillColor(c);
                t.setPosition(x2, y2);
                window.draw(t);
            };
            leg("FORCE LEGEND",        lx+6, ly+5,  sf::Color(180,180,180));
            leg("Red   = F = -k*x",    lx+6, ly+20, sf::Color(255,100,100));
            leg("Green = velocity v",   lx+6, ly+34, sf::Color(80,220,120));
            leg("Yellow= displacement", lx+6, ly+48, sf::Color(200,200,100));
        }

        drawXGraph(window, font, x_hist, x_max_abs);
        drawPhasePortrait(window, font, phase_hist, x_max_abs, v_max_abs);
        drawHUD(window, font, k, mass, b_damp, x, v, t_sim, launched,
                x0, std::sqrt(k/mass));
        drawAnalytics(window, font, k, mass, b_damp, x, v, x0, t_sim, launched);

        window.display();
    }
    return 0;
}