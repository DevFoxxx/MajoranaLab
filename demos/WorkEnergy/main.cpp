// =============================================================
//  MajoranaLab :: demos/WorkEnergy/main.cpp
//
//  Interactive Work-Energy Theorem simulator.
//
//  Shows:
//    - Kinetic Energy (Ek) and its change due to net work
//    - Real-time power calculation (P = F·v)
//    - Work decomposition: Applied Work vs Friction Work
//    - Visual verification of W_net = ΔK with dynamic initial energy
//    - Energy graphs (Ek and W_net vs time)
//    - Force vs Position graph (Area = Work) - concetto fondamentale!
//    - Impulse "kick" button for initial velocity
//    - Spring force toggle for variable force demonstration
//    - Force vectors and velocity arrow
//    - Position and velocity readouts
//    - Total system energy (Ek + heat dissipated)
//
//  Controls:
//    Left/Right     — apply force to left/right (magnitude F_app)
//    K / Shift+K    — increase/decrease applied force magnitude (±5 N)
//    M / Shift+M    — increase/decrease mass (±0.5 kg)
//    F / Shift+F    — increase/decrease kinetic friction coefficient μk (±0.05)
//    S              — toggle spring on/off (variable force)
//    C              — kick (impulse) - gives initial velocity
//    T              — toggle friction on/off
//    Space          — reset block position (keeps accumulated work)
//    R              — reset all defaults
//    F11            — toggle fullscreen
//    Escape         — quit
// =============================================================

#include <SFML/Graphics.hpp>
#include "core/dynamics/RigidBody2D.hpp"
#include "core/dynamics/Friction.hpp"
#include <cmath>
#include <numbers>
#include <deque>
#include <iomanip>
#include <sstream>
#include <iostream>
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

// ── Energy bar helper ─────────────────────────────────────────
void drawEnergyBar(sf::RenderWindow& win, float x, float y, 
                   float val, float maxVal, sf::Color col,
                   const std::string& label, const sf::Font& font) {
    float barW = 200.f, barH = 12.f;
    
    // Background
    sf::RectangleShape bg({barW, barH});
    bg.setFillColor(sf::Color(30,30,40));
    bg.setPosition(x, y);
    win.draw(bg);
    
    // Fill (usa valore assoluto per barre che rappresentano magnitudo)
    float absVal = std::abs(val);
    float fill = (maxVal > 0) ? std::clamp(absVal / maxVal, 0.f, 1.f) : 0.f;
    sf::RectangleShape bar({barW * fill, barH});
    bar.setFillColor(col);
    bar.setPosition(x, y);
    win.draw(bar);
    
    // Label - mostra il valore reale (anche negativo)
    std::ostringstream ss;
    ss << label << ": " << std::fixed << std::setprecision(1) << val << " J";
    sf::Text txt(ss.str(), font, 10);
    txt.setFillColor(sf::Color(220,220,220));
    txt.setPosition(x + barW + 5, y - 2);
    win.draw(txt);
}

// ── Time graph helper ─────────────────────────────────────────
void drawTimeGraph(sf::RenderWindow& win, const sf::Font& font,
                   const std::deque<float>& data, float maxVal,
                   float x, float y, float w, float h,
                   const std::string& title, sf::Color col) {
    sf::RectangleShape bg({w, h});
    bg.setFillColor(sf::Color(15,15,25,220));
    bg.setOutlineColor(sf::Color(80,80,100));
    bg.setOutlineThickness(1);
    bg.setPosition(x, y);
    win.draw(bg);
    
    sf::Text ttl(title, font, 10);
    ttl.setFillColor(sf::Color(150,150,170));
    ttl.setPosition(x+4, y+2);
    win.draw(ttl);
    
    if (data.size() < 2 || maxVal < 0.001f) return;
    
    float pad = 8.f;
    float graphW = w - 2*pad;
    float graphH = h - 2*pad - 15.f;
    float baseY = y + h - pad - 5.f;
    
    for (size_t i = 1; i < data.size(); ++i) {
        float tPrev = (i-1) / float(data.size()-1);
        float tCurr = i / float(data.size()-1);
        float xPrev = x + pad + tPrev * graphW;
        float xCurr = x + pad + tCurr * graphW;
        float valPrev = std::clamp(std::abs(data[i-1]) / maxVal, 0.f, 1.f);
        float valCurr = std::clamp(std::abs(data[i]) / maxVal, 0.f, 1.f);
        float yPrev = baseY - valPrev * graphH;
        float yCurr = baseY - valCurr * graphH;
        
        float alpha = 80.f + 175.f * i / data.size();
        sf::Vertex line[] = {
            {{xPrev, yPrev}, sf::Color(col.r, col.g, col.b, (sf::Uint8)alpha)},
            {{xCurr, yCurr}, sf::Color(col.r, col.g, col.b, (sf::Uint8)alpha)}
        };
        win.draw(line, 2, sf::Lines);
    }
}

// ── Force-Position graph (Area = Work) ───────────────────────
void drawForcePositionGraph(sf::RenderWindow& win, const sf::Font& font,
                           const std::deque<std::pair<float, float>>& forcePosHistory,
                           float maxForce, float minPos, float maxPos,
                           float x, float y, float w, float h) {
    
    sf::RectangleShape bg({w, h});
    bg.setFillColor(sf::Color(15,15,25,220));
    bg.setOutlineColor(sf::Color(80,80,100));
    bg.setOutlineThickness(1);
    bg.setPosition(x, y);
    win.draw(bg);
    
    sf::Text title("Force vs Position (Area = Work)", font, 10);
    title.setFillColor(sf::Color(150,150,170));
    title.setPosition(x+4, y+2);
    win.draw(title);
    
    if (forcePosHistory.size() < 2 || maxForce < 0.001f || maxPos - minPos < 0.001f) return;
    
    float pad = 10.f;
    float graphW = w - 2*pad;
    float graphH = h - 2*pad - 15.f;
    float zeroY = y + h - pad - 5.f - graphH/2;  // Linea dello zero
    
    // Disegna linea dello zero
    sf::Vertex zeroLine[] = {
        {{x+pad, zeroY}, sf::Color(60,60,80)},
        {{x+w-pad, zeroY}, sf::Color(60,60,80)}
    };
    win.draw(zeroLine, 2, sf::Lines);
    
    // Colora l'area sotto la curva (lavoro positivo in giallo, negativo in rosso)
    sf::VertexArray posArea(sf::TriangleStrip);
    sf::VertexArray negArea(sf::TriangleStrip);
    
    for (size_t i = 0; i < forcePosHistory.size(); ++i) {
        float posNorm = (forcePosHistory[i].first - minPos) / (maxPos - minPos);
        float forceNorm = forcePosHistory[i].second / maxForce;
        
        float px = x + pad + posNorm * graphW;
        float py = zeroY - forceNorm * graphH/2;
        
        if (forcePosHistory[i].second >= 0) {
            posArea.append(sf::Vertex({px, zeroY}, sf::Color(255,220,100,50)));
            posArea.append(sf::Vertex({px, py}, sf::Color(255,220,100,100)));
        } else {
            negArea.append(sf::Vertex({px, zeroY}, sf::Color(255,100,100,50)));
            negArea.append(sf::Vertex({px, py}, sf::Color(255,100,100,100)));
        }
    }
    win.draw(posArea);
    win.draw(negArea);
    
    // Disegna la linea della forza
    for (size_t i = 1; i < forcePosHistory.size(); ++i) {
        float posPrevNorm = (forcePosHistory[i-1].first - minPos) / (maxPos - minPos);
        float posCurrNorm = (forcePosHistory[i].first - minPos) / (maxPos - minPos);
        float forcePrevNorm = forcePosHistory[i-1].second / maxForce;
        float forceCurrNorm = forcePosHistory[i].second / maxForce;
        
        float xPrev = x + pad + posPrevNorm * graphW;
        float xCurr = x + pad + posCurrNorm * graphW;
        float yPrev = zeroY - forcePrevNorm * graphH/2;
        float yCurr = zeroY - forceCurrNorm * graphH/2;
        
        sf::Color lineColor = (forcePosHistory[i].second >= 0) ? 
                               sf::Color(255,220,100) : sf::Color(255,100,100);
        
        sf::Vertex line[] = {{{xPrev, yPrev}, lineColor},
                             {{xCurr, yCurr}, lineColor}};
        win.draw(line, 2, sf::Lines);
    }
}

// ── HUD left panel ────────────────────────────────────────────
void drawHUD(sf::RenderWindow& win, const sf::Font& font,
             double mass, double mu_k, double F_app_mag,
             double Ek, double workApplied, double workFriction,
             double Wnet, double power, double pos_x, double vel_x,
             double initialEk, bool frictionEnabled, bool springEnabled,
             double k_spring) {
    
    float panelW = 300.f, panelH = 650.f;
    sf::RectangleShape panel({panelW, panelH});
    panel.setFillColor(sf::Color(15,15,25,240));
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
        sf::RectangleShape s({panelW-20.f, 1.f});
        s.setFillColor(sf::Color(60,60,80));
        s.setPosition(25, y);
        win.draw(s);
    };
    
    std::ostringstream ss;
    float px = 25.f, py = 22.f;
    
    // Header
    txt("MajoranaLab", px, py, sf::Color(100,200,255), 18); py += 28;
    txt("Work-Energy Theorem", px, py, sf::Color(160,160,180), 14); py += 24;
    sep(py); py += 12;
    
    // Parameters
    txt("PARAMETERS", px, py, sf::Color(200,200,100), 13); py += 20;
    ss << std::fixed << std::setprecision(1) << mass << " kg";
    txt("mass m : ", px, py, sf::Color(180,180,200));
    txt(ss.str(), px+100, py, sf::Color(200,220,255)); py += 18; ss.str("");
    
    ss << std::fixed << std::setprecision(2) << mu_k;
    txt("μk     : ", px, py, sf::Color(180,180,200));
    txt(ss.str(), px+100, py, frictionEnabled ? sf::Color(200,160,160) : sf::Color(100,100,100)); 
    if (!frictionEnabled) txt("(off)", px+160, py-18, sf::Color(100,100,100), 11);
    py += 18; ss.str("");
    
    ss << std::fixed << std::setprecision(1) << F_app_mag << " N";
    txt("F_app  : ", px, py, sf::Color(180,180,200));
    txt(ss.str(), px+100, py, sf::Color(160,255,160)); py += 18; ss.str("");
    
    if (springEnabled) {
        ss << std::fixed << std::setprecision(1) << k_spring << " N/m";
        txt("k_spring: ", px, py, sf::Color(180,180,200));
        txt(ss.str(), px+100, py, sf::Color(255,180,80)); py += 18; ss.str("");
    }
    sep(py); py += 12;
    
    // Measurements
    txt("MEASUREMENTS", px, py, sf::Color(200,200,100), 13); py += 20;
    ss << std::fixed << std::setprecision(1) << Ek << " J";
    txt("Ek      : ", px, py, sf::Color(180,180,200));
    txt(ss.str(), px+100, py, sf::Color(80,220,255)); py += 18; ss.str("");
    
    ss << std::fixed << std::setprecision(1) << workApplied << " J";
    txt("W_app   : ", px, py, sf::Color(180,180,200));
    txt(ss.str(), px+100, py, sf::Color(160,255,160)); py += 18; ss.str("");
    
    ss << std::fixed << std::setprecision(1) << workFriction << " J";
    txt("W_fric  : ", px, py, sf::Color(180,180,200));
    txt(ss.str(), px+100, py, sf::Color(255,120,120)); py += 18; ss.str("");
    
    ss << std::fixed << std::setprecision(1) << Wnet << " J";
    txt("W_net   : ", px, py, sf::Color(180,180,200));
    txt(ss.str(), px+100, py, sf::Color(255,220,100)); py += 18; ss.str("");
    sep(py); py += 12;
    
    ss << std::fixed << std::setprecision(1) << power << " W";
    txt("Power P : ", px, py, sf::Color(180,180,200));
    txt(ss.str(), px+100, py, sf::Color(200,150,255)); py += 20; ss.str("");
    
    ss << std::fixed << std::setprecision(2) << pos_x - 400.f << " m";
    txt("pos x   : ", px, py, sf::Color(180,180,200));
    txt(ss.str(), px+100, py, sf::Color(200,200,200)); py += 18; ss.str("");
    
    ss << std::fixed << std::setprecision(2) << vel_x << " m/s";
    txt("vel x   : ", px, py, sf::Color(180,180,200));
    txt(ss.str(), px+100, py, sf::Color(80,220,120)); py += 18; ss.str("");
    sep(py); py += 12;
    
    // Theorem check
    double deltaEk = Ek - initialEk;
    double diff = std::abs(Wnet - deltaEk);
    txt("THEOREM CHECK", px, py, sf::Color(200,200,100), 13); py += 20;
    ss.str("");
    ss << "W_net = " << std::fixed << std::setprecision(1) << Wnet << " J";
    txt(ss.str(), px, py, sf::Color(200,200,200)); py += 16; ss.str("");
    ss << "ΔEk   = " << std::fixed << std::setprecision(1) << deltaEk << " J";
    txt(ss.str(), px, py, sf::Color(200,200,200)); py += 16; ss.str("");
    
    if (std::abs(diff) < 0.5)
        txt("✓ W_net ≈ ΔEk", px, py, sf::Color(100,255,100));
    else
        txt("✗ W_net ≠ ΔEk", px, py, sf::Color(255,100,100));
    py += 20;
    
    if (initialEk != 0) {
        ss.str("");
        ss << "Ref Ek = " << std::fixed << std::setprecision(1) << initialEk << " J";
        txt(ss.str(), px, py-5, sf::Color(150,150,200), 11);
    }
    py += 15;
    sep(py); py += 10;
    
    // Controls
    txt("CONTROLS", px, py, sf::Color(200,200,100), 12); py += 18;
    auto hint = [&](const std::string& s, float y) {
        txt(s, px, y, sf::Color(100,100,130), 11);
    };
    hint("Left/Right : apply force", py); py += 14;
    hint("K/Shift+K  : F_app +/-5 N", py); py += 14;
    hint("M/Shift+M  : mass +/-0.5 kg", py); py += 14;
    hint("F/Shift+F  : μk +/-0.05", py); py += 14;
    hint("S          : toggle spring", py); py += 14;
    hint("C          : kick (impulse)", py); py += 14;
    hint("T          : toggle friction", py); py += 14;
    hint("Space      : reset position", py); py += 14;
    hint("R          : reset all", py); py += 14;
    hint("F11        : fullscreen", py); py += 14;
    hint("Esc        : quit", py);
}

// ── Analytics right panel ─────────────────────────────────────
void drawAnalytics(sf::RenderWindow& win, const sf::Font& font,
                   double mass, double mu_k, double F_app_mag,
                   double Ek, double workApplied, double workFriction,
                   double vel_x, double pos_x,
                   const std::deque<float>& ekHistory,
                   const std::deque<float>& netWorkHistory,
                   const std::deque<std::pair<float, float>>& forcePosHistory,
                   float maxEk, float maxNetWork, float maxForce,
                   float minPos, float maxPos,
                   bool frictionEnabled, bool springEnabled) {
    
    float panelW = 380.f, panelH = 650.f;
    float px = win.getSize().x - panelW - 15.f, py = 15.f;
    
    sf::RectangleShape panel({panelW, panelH});
    panel.setFillColor(sf::Color(20,20,30,240));
    panel.setOutlineColor(sf::Color(255,150,50));
    panel.setOutlineThickness(2);
    panel.setPosition(px, py);
    win.draw(panel);
    
    auto txt = [&](const std::string& s, float x2, float y2,
                   sf::Color col, int sz = 13) {
        sf::Text t(s, font, sz);
        t.setFillColor(col);
        t.setPosition(x2, y2);
        win.draw(t);
    };
    auto sep = [&](float y) {
        sf::RectangleShape s({panelW-30.f, 1.f});
        s.setFillColor(sf::Color(80,80,80));
        s.setPosition(px+15, y);
        win.draw(s);
    };
    
    float xe = px+15.f, ye = py+12.f;
    std::ostringstream ss;
    
    txt("PHYSICS ANALYTICS", xe, ye, sf::Color(150,255,150), 16); ye += 28;
    
    // Formulas
    txt("Work-Energy Theorem:", xe, ye, sf::Color(255,255,100), 14); ye += 20;
    txt("  W_net = ΔK = K_f - K_i", xe, ye, sf::Color(200,200,200)); ye += 16;
    txt("  W = ∫ F·dr", xe, ye, sf::Color(200,200,200)); ye += 16;
    txt("  Power P = F·v", xe, ye, sf::Color(200,200,200)); ye += 20;
    sep(ye); ye += 12;
    
    // Instantaneous values
    txt("INSTANTANEOUS", xe, ye, sf::Color(255,255,100), 14); ye += 20;
    
    // Applied force (from keyboard)
    double F_app_x = 0.0;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right)) F_app_x = F_app_mag;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left)) F_app_x = -F_app_mag;
    
    ss << "F_app = " << std::fixed << std::setprecision(1) << F_app_x << " N";
    txt(ss.str(), xe, ye, sf::Color(160,255,160)); ye += 18; ss.str("");
    
    double fk_current = (frictionEnabled && std::abs(vel_x) > 0.01) ? 
                        friction::kineticMagnitude(mu_k, mass*9.81) : 0.0;
    ss << "F_fric = " << std::fixed << std::setprecision(1) << fk_current << " N";
    txt(ss.str(), xe, ye, fk_current > 0 ? sf::Color(255,120,120) : sf::Color(100,100,100)); 
    ye += 18; ss.str("");
    
    if (springEnabled) {
        double F_spring = -50.0 * (pos_x - 400.0);  // k_spring = 50 N/m, anchor at 400
        ss << "F_spring = " << std::fixed << std::setprecision(1) << F_spring << " N";
        txt(ss.str(), xe, ye, sf::Color(255,180,80)); ye += 18; ss.str("");
    }
    
    ss << "v = " << std::fixed << std::setprecision(2) << vel_x << " m/s";
    txt(ss.str(), xe, ye, sf::Color(80,220,255)); ye += 22; ss.str("");
    sep(ye); ye += 12;
    
    // Energy bars
    float maxEnergy = std::max({(float)Ek, (float)workApplied, 
                                (float)std::abs(workFriction), 200.f});
    
    txt("ENERGY BREAKDOWN", xe, ye, sf::Color(255,255,100), 14); ye += 22;
    drawEnergyBar(win, xe, ye, (float)Ek, maxEnergy, sf::Color(80,220,255), "Ek", font); ye += 16;
    drawEnergyBar(win, xe, ye, (float)workApplied, maxEnergy, sf::Color(160,255,160), "W_app", font); ye += 16;
    drawEnergyBar(win, xe, ye, (float)workFriction, maxEnergy, sf::Color(255,120,120), "W_fric", font); ye += 16;
    
    // Energia totale del sistema (cinetica + calore dissipato)
    double totalSystemEnergy = Ek + std::abs(workFriction);
    drawEnergyBar(win, xe, ye, (float)totalSystemEnergy, maxEnergy*1.5f, 
                  sf::Color(200,200,100), "E_sys (Ek+Q)", font); 
    ye += 22;
    sep(ye); ye += 12;
    
    // Graphs
    drawTimeGraph(win, font, ekHistory, maxEk,
                  xe, ye, panelW-30, 90, "Kinetic Energy over time",
                  sf::Color(80, 220, 255));
    ye += 100;
    
    drawTimeGraph(win, font, netWorkHistory, maxNetWork,
                  xe, ye, panelW-30, 90, "Net Work over time",
                  sf::Color(255, 220, 100));
    ye += 100;
    
    // Force-Position graph (Area = Work)
    if (forcePosHistory.size() > 1) {
        drawForcePositionGraph(win, font, forcePosHistory, maxForce, minPos, maxPos,
                              xe, ye, panelW-30, 110);
        ye += 120;
    }
    
    // Force legend
    txt("FORCE LEGEND", xe, ye, sf::Color(180,180,180), 12); ye += 16;
    txt("Green = Applied force", xe, ye, sf::Color(160,255,160)); ye += 14;
    txt("Red   = Friction force", xe, ye, sf::Color(255,120,120)); ye += 14;
    txt("Cyan  = Velocity", xe, ye, sf::Color(80,220,255)); ye += 14;
    if (springEnabled)
        txt("Orange= Spring force", xe, ye, sf::Color(255,180,80));
}

// =============================================================
int main() {
    const unsigned W = 1600, H = 900;
    sf::RenderWindow window(sf::VideoMode(W, H),
        "MajoranaLab -- Work-Energy Theorem",
        sf::Style::Titlebar | sf::Style::Close);
    window.setFramerateLimit(60);
    window.setVerticalSyncEnabled(true);
    
    bool fullscreen = false;
    
    // Font - stesso approccio di SpringOscillator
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
    double mass      = 5.0;      // kg
    double mu_k      = 0.2;      // kinetic friction
    double F_app_mag = 40.0;     // N
    double k_spring  = 50.0;     // N/m (spring constant)
    bool frictionEnabled = true;
    bool springEnabled = false;
    double springAnchorX = 400.0;  // posizione del muro
    
    RigidBody2D block(mass, Vec2(400.0, 550.0));  // posizione iniziale
    
    double workApplied = 0.0;
    double workFriction = 0.0;
    double initialEk = 0.0;
    
    // History for graphs
    std::deque<float> ekHistory;
    std::deque<float> netWorkHistory;
    std::deque<std::pair<float, float>> forcePosHistory;  // (posizione, forza netta)
    const size_t MAX_HISTORY = 400;
    float maxEk = 1.0f;
    float maxNetWork = 1.0f;
    float maxForce = 100.0f;
    float minPos = 200.0f;
    float maxPos = 600.0f;
    
    // Reset function
    auto reset = [&](bool fullReset = true) {
        block = RigidBody2D(mass, Vec2(400.0, 550.0));
        block.velocity = Vec2(0, 0);
        if (fullReset) {
            workApplied = 0.0;
            workFriction = 0.0;
            initialEk = 0.0;
            ekHistory.clear();
            netWorkHistory.clear();
            forcePosHistory.clear();
            maxEk = 1.0f;
            maxNetWork = 1.0f;
            maxForce = 100.0f;
        }
    };
    
    reset(true);
    
    // Screen geometry
    float groundY = 550.f;
    float blockHalfW = 30.f;
    float blockHalfH = 20.f;
    
    sf::Clock clock;
    
    while (window.isOpen()) {
        sf::Event ev;
        while (window.pollEvent(ev)) {
            if (ev.type == sf::Event::Closed) window.close();
            if (ev.type == sf::Event::KeyPressed) {
                switch (ev.key.code) {
                    case sf::Keyboard::Escape: window.close(); break;
                    
                    case sf::Keyboard::Space:
                        reset(false);  // reset position only
                        break;
                        
                    case sf::Keyboard::R:
                        mass = 5.0; mu_k = 0.2; F_app_mag = 40.0;
                        frictionEnabled = true;
                        springEnabled = false;
                        reset(true);
                        break;
                        
                    case sf::Keyboard::K:
                        if (ev.key.shift) F_app_mag = std::max(5.0, F_app_mag - 5.0);
                        else F_app_mag = std::min(200.0, F_app_mag + 5.0);
                        break;
                        
                    case sf::Keyboard::M:
                        if (ev.key.shift) mass = std::max(0.5, mass - 0.5);
                        else mass = std::min(20.0, mass + 0.5);
                        block.mass = mass;
                        break;
                        
                    case sf::Keyboard::F:
                        if (ev.key.shift) mu_k = std::max(0.0, mu_k - 0.05);
                        else mu_k = std::min(1.0, mu_k + 0.05);
                        break;
                        
                    case sf::Keyboard::S:
                        springEnabled = !springEnabled;
                        forcePosHistory.clear();  // reset history per nuovo regime
                        break;
                        
                    case sf::Keyboard::C:  // Kick - impulso
                    {
                        double impulse = 10.0 * mass;  // v = 10 m/s
                        block.velocity.x += (impulse / mass);
                        break;
                    }
                        
                    case sf::Keyboard::T:
                        frictionEnabled = !frictionEnabled;
                        break;
                        
                    case sf::Keyboard::F11:
                        fullscreen = !fullscreen;
                        if (fullscreen)
                            window.create(sf::VideoMode::getDesktopMode(),
                                "MajoranaLab -- Work-Energy Theorem",
                                sf::Style::Fullscreen);
                        else
                            window.create(sf::VideoMode(W, H),
                                "MajoranaLab -- Work-Energy Theorem",
                                sf::Style::Titlebar | sf::Style::Close);
                        window.setFramerateLimit(60);
                        window.setVerticalSyncEnabled(true);
                        reset(false);
                        break;
                        
                    default: break;
                }
            }
        }
        
        float dt = clock.restart().asSeconds();
        dt = std::min(dt, 0.016f);
        
        // Applied force from keyboard
        Vec2 F_app(0.0, 0.0);
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right)) F_app.x = F_app_mag;
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left))  F_app.x = -F_app_mag;
        
        // ── Physics update ─────────────────────────────────────
        Vec2 oldPos = block.position;
        
        block.clearForces();
        
        // Normal force (for friction)
        double N = mass * 9.81;
        
        // Friction force (kinetic)
        Vec2 F_fric(0.0, 0.0);
        if (frictionEnabled && std::abs(block.velocity.x) > 0.01) {
            double fk_mag = friction::kineticMagnitude(mu_k, N);
            // Direction opposite to velocity
            if (block.velocity.x > 0) F_fric.x = -fk_mag;
            else if (block.velocity.x < 0) F_fric.x = fk_mag;
            block.addForce(Force(F_fric, ForceType::Friction, "Friction"));
        }
        
        // Applied force
        if (F_app.x != 0.0 || F_app.y != 0.0)
            block.addForce(Force(F_app, ForceType::Applied, "Applied"));
        
        // Spring force (if enabled)
        if (springEnabled) {
            double F_spring = -k_spring * (block.position.x - springAnchorX);
            block.addForce(Force({F_spring, 0.0}, ForceType::Spring, "Spring"));
        }
        
        // Integrate
        block.stepSymplectic(dt);
        
        // Calculate displacement and work
        Vec2 displacement = block.position - oldPos;
        workApplied += work(F_app, displacement);
        
        if (frictionEnabled && std::abs(block.velocity.x) > 0.01) {
            workFriction += work(F_fric, displacement);
        }
        
        // Update history
        double Ek = block.kineticEnergy();
        double Wnet = workApplied + workFriction;
        ekHistory.push_back((float)Ek);
        netWorkHistory.push_back((float)Wnet);
        
        // Force-Position history (per il grafico area = lavoro)
        double netForce = block.netForce().x;
        forcePosHistory.push_back({(float)block.position.x, (float)netForce});
        
        if (ekHistory.size() > MAX_HISTORY) ekHistory.pop_front();
        if (netWorkHistory.size() > MAX_HISTORY) netWorkHistory.pop_front();
        if (forcePosHistory.size() > MAX_HISTORY) forcePosHistory.pop_front();
        
        maxEk = std::max(maxEk, (float)Ek);
        maxNetWork = std::max(maxNetWork, (float)std::abs(Wnet));
        maxForce = std::max(maxForce, (float)std::abs(netForce));
        minPos = std::min(minPos, (float)block.position.x);
        maxPos = std::max(maxPos, (float)block.position.x);
        
        // Wrap around (con reset graduale)
        if (block.position.x > window.getSize().x - 200) block.position.x = 400;
        if (block.position.x < 200) block.position.x = 400;
        
        // ── Draw ──────────────────────────────────────────────
        window.clear(sf::Color(10, 10, 18));
        
        // Grid (simulation area only)
        float simLeft = 350.f;
        float simRight = window.getSize().x - 350.f;
        float simTop = 400.f;
        float simBottom = groundY + 50.f;
        
        for (float gx = simLeft; gx < simRight; gx += 40.f) {
            sf::Vertex gv[] = {{{gx, simTop}, {30,30,40}}, {{gx, simBottom}, {30,30,40}}};
            window.draw(gv, 2, sf::Lines);
        }
        for (float gy = simTop; gy < simBottom; gy += 40.f) {
            sf::Vertex gv[] = {{{simLeft, gy}, {30,30,40}}, {{simRight, gy}, {30,30,40}}};
            window.draw(gv, 2, sf::Lines);
        }
        
        // Spring anchor (if enabled)
        if (springEnabled) {
            sf::RectangleShape wall({10.f, 60.f});
            wall.setFillColor(sf::Color(80,60,50));
            wall.setOutlineColor(sf::Color(120,100,80));
            wall.setOutlineThickness(2);
            wall.setPosition(static_cast<float>(springAnchorX) - 5, groundY - 60);
            window.draw(wall);
            
            // Simple spring representation (just a line for now)
            sf::Vertex springLine[] = {
                {{static_cast<float>(springAnchorX), groundY - 30}, sf::Color(180,140,100)},
                {{static_cast<float>(block.position.x) - blockHalfW, groundY - 30}, sf::Color(180,140,100)}
            };
            window.draw(springLine, 2, sf::Lines);
        }
        
        // Floor
        sf::RectangleShape floor({simRight - simLeft, 8.f});
        floor.setFillColor(sf::Color(100,100,110));
        floor.setOutlineColor(sf::Color(150,150,160));
        floor.setOutlineThickness(1);
        floor.setPosition(simLeft, groundY - 4);
        window.draw(floor);
        
        // Start line
        sf::Vertex startLine[] = {{{400.f, groundY-30.f}, {60,60,80}}, {{400.f, groundY+10.f}, {60,60,80}}};
        window.draw(startLine, 2, sf::Lines);
        sf::Text startTxt("start", font, 10);
        startTxt.setFillColor(sf::Color(60,60,80));
        startTxt.setPosition(405, groundY-35);
        window.draw(startTxt);
        
        // Block
        float blockX = static_cast<float>(block.position.x);
        float blockY = groundY;
        
        sf::RectangleShape shape({blockHalfW*2, blockHalfH*2});
        shape.setOrigin(blockHalfW, blockHalfH*2);
        
        // Color based on velocity
        float spd_norm = std::min(std::abs(static_cast<float>(block.velocity.x)) / 10.f, 1.f);
        shape.setFillColor(sf::Color(
            static_cast<sf::Uint8>(100 + spd_norm*80),
            static_cast<sf::Uint8>(150 + spd_norm*50),
            static_cast<sf::Uint8>(200 + spd_norm*55)
        ));
        shape.setOutlineColor(sf::Color(180,200,255));
        shape.setOutlineThickness(2);
        shape.setPosition(blockX, blockY);
        window.draw(shape);
        
        // Mass label
        std::ostringstream ss;
        ss << std::fixed << std::setprecision(1) << mass << "kg";
        sf::Text massLabel(ss.str(), font, 10);
        massLabel.setFillColor(sf::Color(220,220,255));
        massLabel.setOrigin(massLabel.getLocalBounds().width/2, massLabel.getLocalBounds().height/2);
        massLabel.setPosition(blockX, blockY - blockHalfH*2 - 5);
        window.draw(massLabel);
        
        // Force arrows
        float arrowScale = 0.1f;
        
        // Applied force
        if (std::abs(F_app.x) > 0.1) {
            float dir = (F_app.x > 0) ? 1.f : -1.f;
            drawArrow(window,
                     {blockX + dir * blockHalfW, blockY - blockHalfH},
                     {static_cast<float>(F_app.x * arrowScale), 0.f},
                     sf::Color(100, 255, 100));
        }
        
        // Friction force
        if (frictionEnabled && std::abs(block.velocity.x) > 0.1) {
            double fk_mag = friction::kineticMagnitude(mu_k, mass * 9.81);
            float fricDir = (block.velocity.x > 0) ? -1.f : 1.f;
            drawArrow(window,
                     {blockX, blockY - blockHalfH - 15.f},
                     {fricDir * static_cast<float>(fk_mag * arrowScale), 0.f},
                     sf::Color(255, 100, 100));
        }
        
        // Spring force
        if (springEnabled) {
            double F_spring = -k_spring * (block.position.x - springAnchorX);
            drawArrow(window,
                     {blockX, blockY - blockHalfH - 30.f},
                     {static_cast<float>(F_spring * arrowScale * 0.5f), 0.f},
                     sf::Color(255, 180, 80));
        }
        
        // Velocity arrow
        if (std::abs(block.velocity.x) > 0.1) {
            drawArrow(window,
                     {blockX, blockY - blockHalfH - 45.f},
                     {static_cast<float>(block.velocity.x * arrowScale * 0.8f), 0.f},
                     sf::Color(80, 220, 255));
        }
        
        // Position marker
        sf::Vertex posLine[] = {{{blockX, groundY-40.f}, {150,150,150,100}},
                                 {{blockX, groundY-10.f}, {150,150,150,100}}};
        window.draw(posLine, 2, sf::Lines);
        
        // Panels
        drawHUD(window, font, mass, mu_k, F_app_mag,
                Ek, workApplied, workFriction, Wnet, block.power(),
                block.position.x, block.velocity.x, initialEk, 
                frictionEnabled, springEnabled, k_spring);
        
        drawAnalytics(window, font, mass, mu_k, F_app_mag,
                     Ek, workApplied, workFriction,
                     block.velocity.x, block.position.x,
                     ekHistory, netWorkHistory, forcePosHistory,
                     maxEk, maxNetWork, maxForce, minPos, maxPos,
                     frictionEnabled, springEnabled);
        
        // Status indicators
        if (!frictionEnabled) {
            sf::Text frictionTxt("FRICTION OFF", font, 24);
            frictionTxt.setFillColor(sf::Color(150,150,150,150));
            frictionTxt.setPosition(window.getSize().x/2 - 80, 200);
            window.draw(frictionTxt);
        }
        
        if (springEnabled) {
            sf::Text springTxt("SPRING FORCE ACTIVE", font, 18);
            springTxt.setFillColor(sf::Color(255,180,80,180));
            springTxt.setPosition(window.getSize().x/2 - 100, 250);
            window.draw(springTxt);
        }
        
        window.display();
    }
    
    return 0;
}