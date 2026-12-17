#include "../GuideView.hpp"
#include <iostream>
// =============================================================
//  MajoranaLab :: demos/UACM/main.cpp
//
//  Uniformly Accelerated Circular Motion
//
//  Shows:
//    - Particle on circle with growing ω
//    - Tangential acceleration aₜ (orange, tangent to circle)
//    - Centripetal acceleration aₙ (red, toward center)
//    - Total acceleration vector (white)
//    - ω(t) and θ(t) plots on right panel
//
//  Controls:
//    Up/Down     — increase/decrease α (angular acceleration)
//    R           — increase radius
//    Shift+R     — decrease radius
//    Space       — pause / resume / reset
//    Escape      — quit
// =============================================================

#include <SFML/Graphics.hpp>
#include "core/kinematics/PlaneMotion.hpp"
#include <cmath>
#include <numbers>
#include <sstream>
#include <iomanip>
#include <deque>

using namespace majorana;

struct Camera {
    float cx, cy, scale;
    sf::Vector2f toScreen(float wx, float wy) const {
        return { cx + wx*scale, cy - wy*scale };
    }
};

void drawCircleOutline(sf::RenderWindow& win, const Camera& cam, float R,
                       sf::Color col = sf::Color(60,80,130,180)) {
    sf::VertexArray c(sf::LineStrip, 121);
    for (int i=0; i<=120; ++i) {
        float a = 2.0f * std::numbers::pi_v<float> * i / 120;
        c[i].position = cam.toScreen(R*std::cos(a), R*std::sin(a));
        c[i].color = col;
    }
    win.draw(c);
}

void drawArrow(sf::RenderWindow& win, const Camera& cam,
               float wx, float wy, float dvx, float dvy,
               sf::Color col, float s=1.0f) {
    if (std::abs(dvx) < 1e-6f && std::abs(dvy) < 1e-6f) return;
    auto start = cam.toScreen(wx, wy);
    auto end   = cam.toScreen(wx+dvx*s, wy+dvy*s);
    sf::Vertex line[] = {{start,col},{end,col}};
    win.draw(line, 2, sf::Lines);
    float angle = std::atan2(-(end.y-start.y), end.x-start.x);
    float hs=8.0f;
    sf::ConvexShape head(3);
    head.setPoint(0,{0,0});
    head.setPoint(1,{-hs, hs*0.4f});
    head.setPoint(2,{-hs,-hs*0.4f});
    head.setFillColor(col);
    head.setPosition(end);
    head.setRotation(-angle*180.0f/std::numbers::pi_v<float>);
    win.draw(head);
}

void drawGrid(sf::RenderWindow& win, const Camera& cam,
              unsigned W, unsigned H, float step) {
    sf::Color g(40,40,52), a(70,70,90);
    for (float x=0; x*cam.scale<W; x+=step) {
        for (int s:{-1,1}) {
            sf::Color c=(x==0)?a:g;
            sf::Vertex l[]={
                {cam.toScreen(s*x,-(float)H/cam.scale),c},
                {cam.toScreen(s*x, (float)H/cam.scale),c}
            };
            win.draw(l,2,sf::Lines);
        }
    }
    for (float y=0; y*cam.scale<H; y+=step) {
        for (int s:{-1,1}) {
            sf::Color c=(y==0)?a:g;
            sf::Vertex l[]={
                {cam.toScreen(-(float)W/cam.scale,s*y),c},
                {cam.toScreen( (float)W/cam.scale,s*y),c}
            };
            win.draw(l,2,sf::Lines);
        }
    }
}

// Mini plot of ω over time
void drawOmegaPlot(sf::RenderWindow& win, const sf::Font& font,
                   const std::deque<float>& omega_hist,
                   float px, float py, float pw, float ph) {
    sf::RectangleShape bg({pw,ph});
    bg.setFillColor(sf::Color(15,15,25,200));
    bg.setOutlineColor(sf::Color(80,80,120));
    bg.setOutlineThickness(1);
    bg.setPosition(px,py);
    win.draw(bg);

    sf::Text lbl(ui::utf8("ω(t)  [rad/s]"), font, 12);
    lbl.setFillColor(sf::Color(150,200,255));
    lbl.setPosition(px+8, py+4);
    win.draw(lbl);

    if (omega_hist.size() < 2) return;
    float maxW = *std::max_element(omega_hist.begin(), omega_hist.end());
    if (maxW < 0.01f) return;

    sf::VertexArray plot(sf::LineStrip, omega_hist.size());
    for (size_t i=0; i<omega_hist.size(); ++i) {
        float fx = px + pw * i / (omega_hist.size()-1);
        float fy = py + ph - (omega_hist[i]/maxW)*(ph-20) - 5;
        plot[i].position = {fx, fy};
        plot[i].color = sf::Color(100,200,255);
    }
    win.draw(plot);
}

void drawHUD(sf::RenderWindow& win, const sf::Font& font,
             float R, float alpha, float omega, float theta,
             float at, float an, float atot,
             float T_current, bool paused) {

    sf::RectangleShape panel({300.f, 420.f});
    panel.setFillColor(sf::Color(15,15,25,225));
    panel.setOutlineColor(sf::Color(75,150,210));
    panel.setOutlineThickness(2);
    panel.setPosition(15,15);
    win.draw(panel);

    auto txt = [&](const std::string& s, float x, float y,
                   sf::Color col, int sz=15) {
        sf::Text t(ui::utf8(s), font, sz);
        t.setFillColor(col);
        t.setPosition(x,y);
        win.draw(t);
    };

    float x=25, y=22;
    std::ostringstream ss;

    txt("MajoranaLab", x, y, sf::Color(100,200,255),17); y+=28;
    txt("Unif. Accel. Circular Motion", x, y, sf::Color(160,160,180),13); y+=22;

    sf::RectangleShape sep({240,1});
    sep.setFillColor(sf::Color(60,60,80));
    sep.setPosition(x,y); win.draw(sep); y+=10;

    ss << std::fixed << std::setprecision(1) << R << " m";
    txt("R      : "+ss.str(), x, y, sf::Color(255,220,80)); y+=22; ss.str("");

    ss << std::fixed << std::setprecision(3) << alpha << " rad/s2";
    txt("alpha  : "+ss.str(), x, y, sf::Color(255,220,80)); y+=22; ss.str("");

    ss << std::fixed << std::setprecision(3) << omega << " rad/s";
    txt("omega  : "+ss.str(), x, y, sf::Color(255,220,80)); y+=22; ss.str("");

    ss << std::fixed << std::setprecision(1)
       << (theta*180.f/std::numbers::pi_v<float>) << " deg";
    txt("theta  : "+ss.str(), x, y, sf::Color(255,220,80)); y+=22; ss.str("");

    sep.setPosition(x,y); win.draw(sep); y+=10;

    ss << std::fixed << std::setprecision(3) << at << " m/s2";
    txt("at     : "+ss.str(), x, y, sf::Color(255,160,30)); y+=20; ss.str("");

    ss << std::fixed << std::setprecision(3) << an << " m/s2";
    txt("an     : "+ss.str(), x, y, sf::Color(255,80,80)); y+=20; ss.str("");

    ss << std::fixed << std::setprecision(3) << atot << " m/s2";
    txt("|a|    : "+ss.str(), x, y, sf::Color(220,220,220)); y+=20; ss.str("");

    ss << std::fixed << std::setprecision(2) << (R*omega) << " m/s";
    txt("|v|    : "+ss.str(), x, y, sf::Color(80,220,120)); y+=22; ss.str("");

    sep.setPosition(x,y); win.draw(sep); y+=10;

    auto hint = [&](const std::string& s, float yy) {
        txt(s, x, yy, sf::Color(164,178,205),11);
    };
    hint("Up/Down: alpha +/-", y); y+=14;
    hint("R/Shift+R: radius +/-", y); y+=14;
    hint("Space: start / pause", y); y+=14;
    hint("F1 Guide   F11 Fullscreen", y); y += 14;
    hint("Esc: quit", y);

    if (paused) {
        txt("  PAUSED", x, y+20, sf::Color(255,200,50),17);
    }
}

void drawAnalytics(sf::RenderWindow& win, const sf::Font& font,
                   float R, float alpha, float omega,
                   float at, float an, float atot, float t) {
    float pw=480.f, ph=400.f;
    float px=15.f, py=15;

    sf::RectangleShape bg({pw,ph});
    bg.setFillColor(sf::Color(20,20,30,225));
    bg.setOutlineColor(sf::Color(65,195,172));
    bg.setOutlineThickness(2);
    bg.setPosition(px,py);
    win.draw(bg);

    auto txt = [&](const std::string& s, float x, float y,
                   sf::Color col, int sz=13) {
        sf::Text t(ui::utf8(s), font, sz);
        t.setFillColor(col);
        t.setPosition(x,y);
        win.draw(t);
    };

    float x=px+15, y=py+15;
    std::ostringstream ss;

    txt("PHYSICS ANALYTICS — UACM", x, y, sf::Color(150,255,150),17); y+=32;

    txt("Angular equations:", x, y, sf::Color(255,255,100),14); y+=20;
    txt("omega(t) = omega0 + alpha*t", x+10,y,sf::Color(200,200,200)); y+=16;
    txt("theta(t) = theta0 + omega0*t + 1/2*alpha*t^2", x+10,y,sf::Color(200,200,200)); y+=22;

    txt("Acceleration decomposition:", x, y, sf::Color(255,255,100),14); y+=20;
    txt("at = R * alpha     (tangential, changes speed)", x+10,y,sf::Color(255,160,30)); y+=16;
    txt("an = omega^2 * R   (centripetal, changes dir.)", x+10,y,sf::Color(255,80,80)); y+=16;
    txt("|a| = sqrt(at^2 + an^2)", x+10,y,sf::Color(220,220,220)); y+=22;

    sf::RectangleShape sep({pw-30,1});
    sep.setFillColor(sf::Color(80,80,80));
    sep.setPosition(x,y); win.draw(sep); y+=12;

    txt("Live values:", x, y, sf::Color(255,255,100),14); y+=20;

    ss << "at  = R*alpha = " << std::fixed << std::setprecision(1)
       << R << " * " << std::setprecision(3) << alpha
       << " = " << std::setprecision(3) << at << " m/s2";
    txt(ss.str(), x+10,y,sf::Color(255,160,30)); y+=16; ss.str("");

    ss << "an  = w^2*R = " << std::fixed << std::setprecision(3)
       << (omega*omega) << " * " << std::setprecision(1)
       << R << " = " << std::setprecision(3) << an << " m/s2";
    txt(ss.str(), x+10,y,sf::Color(255,80,80)); y+=16; ss.str("");

    ss << "|a| = sqrt(" << std::fixed << std::setprecision(2)
       << at << "^2 + " << an << "^2) = " << std::setprecision(3) << atot << " m/s2";
    txt(ss.str(), x+10,y,sf::Color(220,220,220)); y+=16; ss.str("");

    ss << "|v| = w*R = " << std::fixed << std::setprecision(3)
       << omega << " * " << std::setprecision(1)
       << R << " = " << std::setprecision(2) << (omega*R) << " m/s";
    txt(ss.str(), x+10,y,sf::Color(80,220,120)); y+=22; ss.str("");

    sep.setPosition(x,y); win.draw(sep); y+=10;

    txt("Vectors:", x, y, sf::Color(255,255,100),14); y+=18;
    txt("at (orange) — tangent, same dir as v if alpha>0", x+10,y,sf::Color(255,160,30)); y+=16;
    txt("an (red)    — centripetal, toward center", x+10,y,sf::Color(255,80,80)); y+=16;
    txt("|a| (white) — total acceleration vector", x+10,y,sf::Color(220,220,220));
}

int main() {
    const unsigned W=1200, H=700;
    ui::Fullscreen fullscreenMode;
    sf::RenderWindow window(sf::VideoMode(W,H),
        "MajoranaLab — UACM",
        sf::Style::Default);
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

    Camera cam;
    cam.cx = W / 2.0f;
    cam.cy = H / 2.0f;
    cam.scale = 3.6f;

    float R     = 40.0f;
    float alpha = 0.2f;   // rad/s²
    float omega = 0.0f;
    float theta = 0.0f;
    float simTime = 0.0f;
    bool  paused  = false;
    bool  started = false;

    std::deque<sf::Vector2f> trail;
    std::deque<float> omega_hist;
    const size_t TRAIL_MAX = 400;
    const size_t HIST_MAX  = 300;

    bool showGuide = false;
    sf::Clock clock;

    auto reset = [&]() {
        omega=0; theta=0; simTime=0;
        trail.clear(); omega_hist.clear();
        started=false; paused=false;
        clock.restart();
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
            if (ev.type == sf::Event::Closed) return 0;
            if (ev.type == sf::Event::KeyPressed) {
                switch (ev.key.code) {
                    case sf::Keyboard::Escape: return 0;

                    case sf::Keyboard::Space:
                        if (!started) { started=true; clock.restart(); }
                        else if (paused) { paused=false; clock.restart(); }
                        else paused=true;
                        break;

                    case sf::Keyboard::Up:
                        alpha = std::min(alpha+0.05f, 5.0f);
                        break;
                    case sf::Keyboard::Down:
                        alpha = std::max(alpha-0.05f, 0.01f);
                        break;

                    case sf::Keyboard::R:
                        if (ev.key.shift) R = std::max(R-2.0f, 10.0f);
                        else if (!started) R = std::min(R+2.0f, 80.0f);
                        if (!started) { trail.clear(); omega_hist.clear(); }
                        break;

                    case sf::Keyboard::F11:
                        fullscreenMode.toggle(window, "MajoranaLab — UACM");
                        break;

                    case sf::Keyboard::BackSpace:
                        reset(); break;

                    default: break;
                }
            }
        }
        if (showGuide) {
            ui::drawGuide(window, font, majorana::study::accelerated);
            continue;
        }


        float dt = clock.restart().asSeconds();
        dt = std::min(dt, 0.05f);

        if (started && !paused) {
            simTime += dt;
            omega   += alpha * dt;
            theta   += omega * dt;
            if (theta > 2.0f*std::numbers::pi_v<float>)
                theta -= 2.0f*std::numbers::pi_v<float>;

            float px = R*std::cos(theta);
            float py = R*std::sin(theta);
            trail.push_back(cam.toScreen(px,py));
            if (trail.size() > TRAIL_MAX) trail.pop_front();

            omega_hist.push_back(omega);
            if (omega_hist.size() > HIST_MAX) omega_hist.pop_front();
        }

        float px = R*std::cos(theta);
        float py = R*std::sin(theta);

        // Tangential direction: (-sinθ, cosθ)
        float at = R * alpha;
        float atx = -std::sin(theta) * at;
        float aty =  std::cos(theta) * at;

        // Centripetal: toward center
        float an = omega*omega * R;
        float anx = -std::cos(theta) * an;
        float any = -std::sin(theta) * an;

        // Total
        float atot = std::sqrt(at*at + an*an);
        float totx = atx + anx;
        float toty = aty + any;

        // ── Draw ─────────────────────────────────────────────
        window.clear(sf::Color(10,10,18));
        ui::Layout layout(window, {250, 0, 700, 700}, {340, 610}, {510, 430});

        drawGrid(window, cam, W, H, 10.0f);
        drawCircleOutline(window, cam, R);

        // Trail — color shifts from blue to cyan as ω grows
        for (size_t i=1; i<trail.size(); ++i) {
            float frac = (float)i/trail.size();
            sf::Uint8 alpha_ch = (sf::Uint8)(60 + 195*frac);
            sf::Vertex line[] = {
                {trail[i-1], sf::Color(60,(sf::Uint8)(100+80*frac),255,alpha_ch)},
                {trail[i],   sf::Color(80,(sf::Uint8)(150+80*frac),255,alpha_ch)}
            };
            window.draw(line, 2, sf::Lines);
        }

        // Center
        sf::CircleShape ctr(4);
        ctr.setFillColor(sf::Color(200,200,200));
        ctr.setOrigin(4,4);
        ctr.setPosition(cam.toScreen(0,0));
        window.draw(ctr);

        // Radius line
        sf::Vertex rl[] = {
            {cam.toScreen(0,0), sf::Color(50,50,70)},
            {cam.toScreen(px,py), sf::Color(50,50,70)}
        };
        window.draw(rl, 2, sf::Lines);

        if (started) {
            // Velocity vector (green)
            float vx = -std::sin(theta)*omega*R;
            float vy =  std::cos(theta)*omega*R;
            drawArrow(window, cam, px, py, vx, vy, sf::Color(80,220,120), 0.15f);

            // Tangential acceleration (orange)
            drawArrow(window, cam, px, py, atx, aty, sf::Color(255,160,30), 0.4f);

            // Centripetal acceleration (red)
            drawArrow(window, cam, px, py, anx, any, sf::Color(255,80,80), 0.4f);

            // Total acceleration (white)
            drawArrow(window, cam, px, py, totx, toty, sf::Color(220,220,220), 0.4f);
        }

        // Particle
        sf::CircleShape ball(7);
        ball.setFillColor(sf::Color(120,180,255));
        ball.setOutlineColor(sf::Color(200,220,255));
        ball.setOutlineThickness(1.5f);
        ball.setOrigin(7,7);
        ball.setPosition(cam.toScreen(px,py));
        window.draw(ball);

        if (!started) {
            sf::Text msg("Press SPACE to start   |   BackSpace to reset",
                         font, 14);
            msg.setFillColor(sf::Color(180,180,180));
            msg.setPosition(W/2.0f - 200, H-30);
            window.draw(msg);
        }

        layout.showControls();
        drawOmegaPlot(window, font, omega_hist,
                      15, 455.f, 300.f, 140.f);
        drawHUD(window, font, R, alpha, omega, theta,
                at, an, atot, simTime, paused);
        layout.showDetails();
        drawAnalytics(window, font, R, alpha, omega, at, an, atot, simTime);

        window.display();
    }
    return 0;
}
