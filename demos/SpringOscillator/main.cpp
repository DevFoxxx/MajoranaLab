#include "../GuideView.hpp"
#include "../Plot.hpp"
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

namespace {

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
             float k, float mass, double b_damp,
             float x, float v, float t_sim,
             bool launched, float x0, float omega0) {

    sf::RectangleShape panel({310.f, 560.f});
    panel.setFillColor(ui::controlPanel);
    panel.setOutlineColor(ui::border);
    panel.setOutlineThickness(1);
    panel.setPosition(15, 15);
    win.draw(panel);

    auto txt = [&](const std::string& s, float px, float py,
                   sf::Color col, int sz = 14) {
        sf::Text t(ui::utf8(s), font, sz);
        t.setFillColor(col);
        t.setPosition(px, py);
        win.draw(t);
    };
    auto sep = [&](float y) {
        sf::RectangleShape s({270.f, 1.f});
        s.setFillColor(ui::border);
        s.setPosition(25, y);
        win.draw(s);
    };

    std::ostringstream ss;
    float px = 25.f, py = 22.f;
    txt("MajoranaLab", px, py, ui::accent, 17); py+=28;
    txt("Spring Oscillator", px, py, ui::secondary, 13); py+=22;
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
    txt("T0    : ", px, py, sf::Color(180,180,200)); txt(ss.str(), px+80, py, sf::Color(180,180,255)); py+=18; ss.str("");
    float f0 = (T > 0.001f) ? 1.f/T : 0.f;
    ss << std::fixed << std::setprecision(3) << f0 << " Hz";
    txt("f0    : ", px, py, sf::Color(180,180,200)); txt(ss.str(), px+80, py, sf::Color(160,160,255)); py+=18; ss.str("");

    double crit = 2. * std::sqrt(double(k) * mass);
    ss << std::fixed << std::setprecision(3) << crit << " N*s/m";
    txt("b_crit: ", px, py, sf::Color(180,180,200)); txt(ss.str(), px+80, py, sf::Color(200,160,200)); py+=18; ss.str("");

    std::string regime;
    sf::Color rcol;
    if (b_damp < crit - 1e-8)      { regime = "UNDERDAMPED";   rcol = sf::Color(80,220,120); }
    else if (b_damp < crit + 1e-8) { regime = "CRITICAL";      rcol = sf::Color(255,220,50); }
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
        txt("Press Space to launch", px, py, ui::secondary); py+=22;
        sep(py); py+=10;
    }

    // Controls
    auto hint = [&](const std::string& s, float yy) {
        txt(s, px, yy, ui::secondary, 11);
    };
    hint("Left/Right : x0  +/- 0.1 m",  py); py+=14;
    hint("K/Shift+K  : k   +/- 5 N/m",  py); py+=14;
    hint("M/Shift+M  : mass+/- 0.1 kg",  py); py+=14;
    hint("D/Shift+D  : b +/- 0.05   C : critical",    py); py+=14;
    hint("Space      : launch / reset",   py); py+=14;
    hint("R          : reset defaults",   py); py+=14;
    hint("F11   Fullscreen",       py); py+=14;
    hint("Esc        : back",             py);
}

// ── Analytics right panel ─────────────────────────────────────
void drawAnalytics(sf::RenderWindow& win, const sf::Font& font,
                   float k, float mass, double b_damp,
                   double x, double v, float x0, double t_sim) {
    float pw = 430.f, ph = 520.f;
    float px = 15.f, py = 15.f;

    sf::RectangleShape bg({pw, ph});
    bg.setFillColor(ui::dataPanel);
    bg.setOutlineColor(ui::border);
    bg.setOutlineThickness(1);
    bg.setPosition(px, py);
    win.draw(bg);

    auto txt = [&](const std::string& s, float x2, float y2,
                   sf::Color col, int sz = 13) {
        sf::Text t(ui::utf8(s), font, sz);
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

    txt("Energy breakdown:", xe, ye, ui::gold, 14); ye+=20;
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
    txt("Energy visualisation:", xe, ye, ui::gold, 14); ye+=20;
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

    txt("Hooke's law:", xe, ye, ui::gold, 14); ye+=20;
    float Fspring = static_cast<float>(spring::force1D(k, x));
    ss << "  F = -k*x = -" << std::fixed << std::setprecision(1)
       << k << "*" << std::setprecision(3) << x
       << " = " << std::setprecision(3) << Fspring << " N";
    txt(ss.str(), xe, ye, sf::Color(255,100,100)); ye+=16; ss.str("");
    sep(xe, ye); ye+=12;

    txt("ODE and analytical solution:", xe, ye, ui::gold, 14); ye+=20;
    txt("  m*x'' + b*x' + k*x = 0", xe, ye, sf::Color(200,200,200)); ye+=16;
    ss << "  omega0 = sqrt(k/m) = " << std::fixed << std::setprecision(3) << omega0 << " rad/s";
    txt(ss.str(), xe, ye, sf::Color(180,180,255)); ye+=16; ss.str("");

    double beta = b_damp / (2. * mass);
    double discriminant = double(k) / mass - beta*beta;
    txt("  B = b/(2m),  x(0) = x0,  v(0) = 0",xe,ye,sf::Color(200,200,220)); ye+=16;
    if (std::abs(discriminant)<1e-12) discriminant=0;
    if (discriminant > 0) {
        ss << "  w = sqrt(k/m - B²) = " << std::sqrt(discriminant) << " rad/s";
        txt(ss.str(), xe, ye, sf::Color(150,220,150)); ye+=16; ss.str("");
        txt("  x = x0 exp(-Bt) (cos wt + B sin(wt)/w)", xe, ye, sf::Color(180,180,200)); ye+=16;
    } else if (discriminant == 0) {
        txt("  x = x0 (1 + Bt) exp(-Bt)", xe, ye, sf::Color(255,180,80)); ye+=16;
    } else {
        txt("  d = sqrt(B² - k/m)", xe, ye, sf::Color(255,180,80)); ye+=16;
        txt("  x = x0 exp(-Bt) (cosh dt + B sinh(dt)/d)", xe, ye, sf::Color(180,180,200)); ye+=16;
    }
    const double exact = spring::dampedPosition(x0, k, mass, b_damp, t_sim);
    ss << "  Exact x = " << exact << " m    RK4 error = " << std::scientific << std::setprecision(1)
       << std::abs(x-exact) << " m";
    txt(ss.str(), xe, ye, sf::Color(100,220,255));

}

// ── Phase portrait ────────────────────────────────────────────
void drawPhasePortrait(sf::RenderWindow& win, const sf::Font& font,
                       const std::deque<sf::Vector2f>& phase_hist,
                       float x_max, float v_max) {
    float pw = 200.f, ph = 200.f;
    float px = 255.f;
    float py = 555.f;

    sf::RectangleShape bg({pw, ph});
    bg.setFillColor(ui::controlPanel);
    bg.setOutlineColor(sf::Color(80,80,100));
    bg.setOutlineThickness(1);
    bg.setPosition(px, py);
    win.draw(bg);

    // Axes
    float cx = px + pw/2.f, cy = py + ph/2.f;
    sf::Vertex ax[] = {{{px+5, cy}, ui::border}, {{px+pw-5, cy}, ui::border}};
    sf::Vertex ay[] = {{{cx, py+5}, ui::border}, {{cx, py+ph-5}, ui::border}};
    win.draw(ax, 2, sf::Lines);
    win.draw(ay, 2, sf::Lines);

    sf::Text lbl("Phase (x,v)", font, 9);
    lbl.setFillColor(sf::Color(120,120,140));
    lbl.setPosition(px+3, py+2);
    win.draw(lbl);

    sf::Text xl("x", font, 9);
    xl.setFillColor(ui::secondary);
    xl.setPosition(px+pw-14, cy-12);
    win.draw(xl);

    sf::Text yl("v", font, 9);
    yl.setFillColor(ui::secondary);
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

} // namespace

int run_spring_oscillator_demo(sf::RenderWindow& window, std::string_view topic) {
    const unsigned W = 1280, H = 800;
    ui::Fullscreen fullscreenMode;
    sf::Font font;
    ui::loadFont(font);


    // ── Physics state ─────────────────────────────────────────
    float k      = 20.f;  // N/m
    float mass   = 1.0f;  // kg
    double b_damp = 0.1f;  // N*s/m (very light damping)
    float x0     = 1.5f;  // m initial displacement

    double x = x0, v = 0;
    double t_sim = 0;
    if (topic == "shm_intro" || topic == "spring_hooke") b_damp = 0;
    bool launched = false;

    std::vector<sf::Vector2f> x_hist;
    std::deque<sf::Vector2f>  phase_hist;
    float x_max_abs = 0.01f;
    float v_max_abs = 0.01f;

    auto resetSim = [&]() {
        x = x0; v = 0.f; t_sim = 0.f; launched = false;
        x_hist.clear(); phase_hist.clear();
        x_max_abs = 0.01f; v_max_abs = 0.01f;
    };

    // ── Screen geometry ───────────────────────────────────────
    // Wall on left, mass on right, spring between
    // Equilibrium position of mass centre in screen space
    auto eqPos = [&]() -> float {
        float area_x0 = 340.f;
        float area_x1 = (float)W - 450.f;
        return (area_x0 + area_x1) / 2.f;
    };

    // Scale: 1 m = 120 px
    float px_per_m = 120.f;
    float wall_x  = 340.f;
    float mass_y  = 320.f; // vertical centre of mass
    float mass_hw = 28.f;  // half-width of mass block

    bool showGuide = false;
    sf::Clock clock;
    ui::Playback playback;

    auto preset = [&](int index) {
        k = 16; mass = 1; x0 = 1.5f;
        b_damp = index == 0 ? 0 : (index == 1 ? 8 : 12);
        resetSim();
        launched = true;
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
                    case sf::Keyboard::C:
                        b_damp = 2. * std::sqrt(double(k) * mass);
                        resetSim(); break;
                    case sf::Keyboard::D:
                        if (ev.key.shift) b_damp = std::max(b_damp - 0.05, 0.);
                        else              b_damp = std::min(b_damp + 0.05, 20.);
                        resetSim(); break;
                    case sf::Keyboard::F11:
                        fullscreenMode.toggle(window, "MajoranaLab -- Spring Oscillator");
                        break;
                    default: break;
                }
            }
        }
        if (showGuide) {
            ui::drawGuide(window, font, majorana::study::spring);
            continue;
        }


        if (playback.stepping) {
            if (!launched) x = x0;
            launched = true;
        }
        const double dt = playback.tick(clock);
        if (launched && dt > 0) {
            spring::advance(x, v, k, mass, b_damp, dt);
            t_sim += dt;

            x_hist.emplace_back(t_sim, x);
            if (x_hist.size() > 400) x_hist.erase(x_hist.begin());
            phase_hist.emplace_back(x,v);
            if (phase_hist.size() > 600) phase_hist.pop_front();
            x_max_abs = std::max(x_max_abs, float(std::abs(x)));
            v_max_abs = std::max(v_max_abs, float(std::abs(v)));
        }

        // ── Draw ──────────────────────────────────────────────
        window.clear(ui::background);
        ui::Layout layout(window, {300, 80, 600, 450}, {340, 690}, {470, 780});

        float disp_x = launched ? x : x0;
        float eq_x   = eqPos();
        px_per_m = std::min(120.f, 195.f / x0);
        float mass_screen_x = eq_x + disp_x * px_per_m;

        // Grid
        for (float gx2 = 340.f; gx2 < W - 440.f; gx2 += 30.f) {
            sf::Vertex gv[] = {{{gx2,0},{25,25,35}},{{gx2,(float)H},{25,25,35}}};
            window.draw(gv, 2, sf::Lines);
        }
        for (float gy2 = 0.f; gy2 < (float)H; gy2 += 30.f) {
            sf::Vertex gv[] = {{{340,gy2},{25,25,35}},{{(float)W-440,gy2},{25,25,35}}};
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
            {{eq_x, mass_y - 60.f}, ui::border},
            {{eq_x, mass_y + 60.f}, ui::border}
        };
        window.draw(eq_mark, 2, sf::Lines);
        {
            sf::Text em("x=0", font, 10);
            em.setFillColor(ui::border);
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
        float F_draw   = F_spring * (130.f / (k*x0));
        drawArrow(window,
                  {mass_screen_x + (F_draw > 0 ? mass_hw : -mass_hw), mass_y},
                  {F_draw, 0.f},
                  sf::Color(255, 100, 100));

        // Velocity arrow
        if (launched && std::abs(v) > 0.01f) {
            drawArrow(window,
                      {mass_screen_x, mass_y + mass_hw + 6.f},
                      {static_cast<float>(v * 85. / (x0*std::sqrt(k/mass))), 0.f},
                      sf::Color(80, 220, 120));
        }

        // Mass block
        sf::RectangleShape block({mass_hw*2.f, mass_hw*2.f});
        block.setOrigin(mass_hw, mass_hw);
        block.setPosition(mass_screen_x, mass_y);
        // Colour based on speed
        float spd_norm = std::min(std::abs(v) / 5., 1.);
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
            layout.showControls();
            float lx = 15.f, ly = 595.f;
            sf::RectangleShape lb({200.f, 72.f});
            lb.setFillColor(ui::controlPanel);
            lb.setOutlineColor(sf::Color(80,80,100));
            lb.setOutlineThickness(1);
            lb.setPosition(lx, ly);
            window.draw(lb);
            auto leg = [&](const std::string& s, float x2, float y2, sf::Color c) {
                sf::Text t(ui::utf8(s), font, 11);
                t.setFillColor(c);
                t.setPosition(x2, y2);
                window.draw(t);
            };
            leg("FORCE LEGEND",        lx+6, ly+5,  sf::Color(180,180,180));
            leg("Red   = F = -k*x",    lx+6, ly+20, sf::Color(255,100,100));
            leg("Green = velocity v",   lx+6, ly+34, sf::Color(80,220,120));
            leg("Yellow= displacement", lx+6, ly+48, sf::Color(200,200,100));
        }

        layout.showControls();
        drawHUD(window, font, k, mass, b_damp, x, v, t_sim, launched,
                x0, std::sqrt(k/mass));
        layout.showDetails();
        drawAnalytics(window, font, k, mass, b_damp, x, v, x0, t_sim);

        ui::plot(window,font,{15,568,225,172},"Displacement","s","m",{{x_hist,ui::accent}});
        drawPhasePortrait(window, font, phase_hist, x_max_abs, v_max_abs);
        playback.bar(window, font, !topic.empty());
        window.display();
    }
    return 0;
}