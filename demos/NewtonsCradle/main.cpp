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
//    E           — toggle energy loss (perfectly elastic vs 5% damping)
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

static const float PI  = std::numbers::pi_v<float>;
static const float G   = 9.81f;

// ── Pendulum ball ─────────────────────────────────────────────
struct Ball {
    float angle   = 0.f;   // radians from vertical
    float omega   = 0.f;   // angular velocity rad/s
    float length  = 200.f; // pendulum length px (treated as metres for physics)
    float radius  = 18.f;
    float mass    = 1.f;   // kg

    // pivot in screen coords
    float pivot_x = 0.f;
    float pivot_y = 0.f;

    // derived
    float x() const { return pivot_x + std::sin(angle) * length; }
    float y() const { return pivot_y + std::cos(angle) * length; }
    float speed() const { return std::abs(omega) * length; }
    float ke()    const { return 0.5f * mass * speed() * speed(); }
    float momentum() const { return mass * omega * length; }

    // trail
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
             const std::vector<Ball>& balls, bool elastic,
             int pulled_left, int pulled_right) {

    sf::RectangleShape panel({310.f, 530.f});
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
    txt("Newton's Cradle", x, y, sf::Color(160,160,180), 13); y += 22;
    sep(y); y += 10;

    txt("CONFIGURATION", x, y, sf::Color(200,200,100), 12); y += 18;
    txt("Balls  : 5", x, y, sf::Color(180,180,200)); y += 18;
    std::ostringstream ss;
    ss << "Mode   : " << (elastic ? "Perfectly elastic" : "Damped (5%)");
    txt(ss.str(), x, y, elastic ? sf::Color(80,220,120) : sf::Color(255,140,60)); y += 18;
    if (pulled_left > 0) {
        ss.str(""); ss << "Pulling : " << pulled_left << " ball(s) LEFT";
        txt(ss.str(), x, y, sf::Color(255,220,80)); y += 18;
    } else if (pulled_right > 0) {
        ss.str(""); ss << "Pulling : " << pulled_right << " ball(s) RIGHT";
        txt(ss.str(), x, y, sf::Color(255,180,100)); y += 18;
    } else {
        txt("Ready — press 1-5 to pull", x, y, sf::Color(100,100,130)); y += 18;
    }
    sep(y); y += 10;

    // Per-ball state
    txt("BALL STATE", x, y, sf::Color(200,200,100), 12); y += 18;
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
    txt("CONSERVATION", x, y, sf::Color(200,200,100), 12); y += 18;
    ss.str(""); ss << "p_total = " << std::fixed << std::setprecision(3) << p_total << " kg*m/s";
    txt(ss.str(), x, y, sf::Color(200,220,255)); y += 18;
    ss.str(""); ss << "KE_total= " << std::fixed << std::setprecision(3) << ke_total << " J";
    txt(ss.str(), x, y, sf::Color(255,200,100)); y += 18;
    sep(y); y += 10;

    // Controls
    auto hint = [&](const std::string& s, float yy) {
        txt(s, x, yy, sf::Color(90,90,120), 11);
    };
    hint("1-5        : pull N balls left",    y); y+=14;
    hint("Shift+1-5  : pull N balls right",   y); y+=14;
    hint("Space      : release / reset pull", y); y+=14;
    hint("R          : full reset",            y); y+=14;
    hint("E          : toggle damping",        y); y+=14;
    hint("F11        : fullscreen",            y); y+=14;
    hint("Esc        : quit",                  y);
}

// ── Analytics right panel ─────────────────────────────────────
void drawAnalytics(sf::RenderWindow& win, const sf::Font& font,
                   const std::vector<Ball>& balls, bool elastic,
                   double t_sim) {
    float pw = 470.f, ph = 480.f;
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

    float x = px+15.f, y = py+12.f;
    std::ostringstream ss;

    txt("PHYSICS ANALYTICS  --  Newton's Cradle", x, y, sf::Color(150,255,150), 16); y+=30;

    txt("Conservation laws:", x, y, sf::Color(255,255,100), 14); y+=20;

    float p_total = 0.f, ke_total = 0.f;
    for (auto& b : balls) { p_total += b.momentum(); ke_total += b.ke(); }

    ss << "  p = sum(m_i * v_i) = " << std::fixed << std::setprecision(4)
       << p_total << " kg*m/s";
    txt(ss.str(), x, y, sf::Color(200,220,255)); y+=16; ss.str("");
    ss << "  KE = sum(1/2*m_i*v_i^2) = " << std::fixed << std::setprecision(4)
       << ke_total << " J";
    txt(ss.str(), x, y, sf::Color(255,200,100)); y+=16; ss.str("");
    sep(x, y); y+=12;

    txt("Elastic collision rules (N balls):", x, y, sf::Color(255,255,100), 14); y+=20;
    txt("  For 2 identical masses (m1=m2=m):", x, y, sf::Color(200,200,200)); y+=16;
    txt("  v1_after = v2_before", x, y, sf::Color(200,200,200)); y+=16;
    txt("  v2_after = v1_before", x, y, sf::Color(200,200,200)); y+=16;
    txt("  -> velocities exchange completely", x, y, sf::Color(80,220,120)); y+=16;
    sep(x, y); y+=12;

    txt("Pendulum period:", x, y, sf::Color(255,255,100), 14); y+=20;
    float L_m = balls[0].length / 100.f; // px to m (assume 100px=1m)
    float T = 2.f * PI * std::sqrt(L_m / G);
    ss << "  T = 2*pi*sqrt(L/g) = 2*pi*sqrt("
       << std::fixed << std::setprecision(2) << L_m
       << "/" << G << ")";
    txt(ss.str(), x, y, sf::Color(200,200,200)); y+=16; ss.str("");
    ss << "  T = " << std::fixed << std::setprecision(3) << T << " s";
    txt(ss.str(), x, y, sf::Color(100,220,255)); y+=20; ss.str("");
    sep(x, y); y+=12;

    txt("Mode: " + std::string(elastic ? "Perfectly elastic" : "Damped (5% energy loss/bounce)"),
        x, y, elastic ? sf::Color(80,220,120) : sf::Color(255,140,60), 14); y+=20;
    if (!elastic) {
        txt("  KE_after = 0.95 * KE_before on each collision", x, y,
            sf::Color(200,200,200)); y+=16;
        txt("  Models air resistance + inelastic deformation", x, y,
            sf::Color(180,180,180)); y+=16;
    } else {
        txt("  KE_before = KE_after (no energy loss)", x, y,
            sf::Color(200,200,200)); y+=16;
        txt("  Real cradles lose ~1-2% per swing to air+heat", x, y,
            sf::Color(180,180,180)); y+=16;
    }
    sep(x, y); y+=12;

    ss << "Simulation time: " << std::fixed << std::setprecision(2) << t_sim << " s";
    txt(ss.str(), x, y, sf::Color(150,150,180));
}

// ── KE history graph ──────────────────────────────────────────
void drawKEGraph(sf::RenderWindow& win, const sf::Font& font,
                 const std::deque<float>& ke_hist, float ke_max) {
    float gw = 260.f, gh = 90.f;
    float gx = win.getSize().x / 2.f - gw / 2.f;
    float gy = win.getSize().y - gh - 20.f;

    sf::RectangleShape bg({gw, gh});
    bg.setFillColor(sf::Color(15,15,25,220));
    bg.setOutlineColor(sf::Color(80,80,100));
    bg.setOutlineThickness(1);
    bg.setPosition(gx, gy);
    win.draw(bg);

    sf::Text lbl("KE(t)  [J]", font, 10);
    lbl.setFillColor(sf::Color(150,150,170));
    lbl.setPosition(gx+4, gy+2);
    win.draw(lbl);

    if (ke_hist.size() < 2 || ke_max < 0.001f) return;
    float pad = 10.f;
    for (size_t i = 1; i < ke_hist.size(); ++i) {
        float x0 = gx + pad + (float)(i-1) / ke_hist.size() * (gw - 2*pad);
        float x1 = gx + pad + (float)(i)   / ke_hist.size() * (gw - 2*pad);
        float y0 = gy + gh - pad - (ke_hist[i-1] / ke_max) * (gh - 2*pad);
        float y1 = gy + gh - pad - (ke_hist[i]   / ke_max) * (gh - 2*pad);
        float alpha = 80.f + 175.f * i / ke_hist.size();
        sf::Vertex line[] = {
            {{x0,y0}, sf::Color(255,200,80,(sf::Uint8)alpha)},
            {{x1,y1}, sf::Color(255,200,80,(sf::Uint8)alpha)}
        };
        win.draw(line, 2, sf::Lines);
    }
}

// =============================================================
int main() {
    const unsigned W = 1200, H = 760;
    sf::RenderWindow window(sf::VideoMode(W, H),
        "MajoranaLab -- Newton's Cradle",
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
    bool elastic = true;

    // ── Ball colours ──────────────────────────────────────────
    static const sf::Color ball_cols[] = {
        sf::Color(255,100,100), sf::Color(255,180,80),
        sf::Color(255,255,80),  sf::Color(100,220,100),
        sf::Color(100,180,255)
    };

    // ── Build balls ───────────────────────────────────────────
    const int N = 5;
    const float BALL_R = 18.f;
    const float ROPE_L = 200.f; // px  — treat 1 px = 1 cm → L = 2 m
    const float DAMPING = 0.001f; // per-step angular damping (air resistance)

    auto initBalls = [&](std::vector<Ball>& balls) {
        balls.resize(N);
        float cx = (float)window.getSize().x / 2.f;
        float cy = 160.f; // pivot y
        float spacing = BALL_R * 2.f;

        for (int i = 0; i < N; ++i) {
            Ball& b = balls[i];
            b.angle  = 0.f;
            b.omega  = 0.f;
            b.length = ROPE_L;
            b.radius = BALL_R;
            b.mass   = 1.f;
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

    std::deque<float> ke_hist;
    float ke_max = 0.1f;
    float ke_initial = 0.f;

    auto pull = [&](int n_left, int n_right) {
        initBalls(balls);
        float pull_angle = 60.f * PI / 180.f;
        for (int i = 0; i < n_left;  ++i) balls[i].angle         = -pull_angle;
        for (int i = 0; i < n_right; ++i) balls[N-1-i].angle     =  pull_angle;
        pulled_left  = n_left;
        pulled_right = n_right;
        running = false; t_sim = 0.0;
        ke_hist.clear(); ke_max = 0.1f;
        // Compute initial KE (zero since held)
        ke_initial = 0.f;
    };

    auto release = [&]() {
        // Give initial velocity from pull angle (energy from PE)
        float pull_angle = 60.f * PI / 180.f;
        for (int i = 0; i < pulled_left; ++i)
            balls[i].omega =  std::sqrt(2.f * G / ROPE_L * (1.f - std::cos(pull_angle)));
        for (int i = 0; i < pulled_right; ++i)
            balls[N-1-i].omega = -std::sqrt(2.f * G / ROPE_L * (1.f - std::cos(pull_angle)));
        running = true;
        float ke = 0.f; for (auto& b : balls) ke += b.ke();
        ke_initial = ke; ke_max = std::max(ke_max, ke);
    };

    sf::Clock clock;

    while (window.isOpen()) {
        sf::Event ev;
        while (window.pollEvent(ev)) {
            if (ev.type == sf::Event::Closed) window.close();
            if (ev.type == sf::Event::KeyPressed) {
                bool shift = ev.key.shift;
                switch (ev.key.code) {
                    case sf::Keyboard::Escape: window.close(); break;
                    case sf::Keyboard::R:
                        initBalls(balls);
                        pulled_left = pulled_right = 0;
                        running = false; t_sim = 0.0;
                        ke_hist.clear(); ke_max = 0.1f;
                        break;
                    case sf::Keyboard::Space:
                        if (!running && (pulled_left > 0 || pulled_right > 0))
                            release();
                        else { initBalls(balls); pulled_left = pulled_right = 0; running = false; t_sim=0; }
                        break;
                    case sf::Keyboard::E:
                        elastic = !elastic;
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
                        isFullscreen = !isFullscreen;
                        if (isFullscreen)
                            window.create(sf::VideoMode::getDesktopMode(),
                                "MajoranaLab -- Newton's Cradle", sf::Style::Fullscreen);
                        else
                            window.create(sf::VideoMode(W, H),
                                "MajoranaLab -- Newton's Cradle",
                                sf::Style::Titlebar | sf::Style::Close);
                        window.setFramerateLimit(60);
                        initBalls(balls);
                        pulled_left = pulled_right = 0;
                        running = false;
                        break;
                    default: break;
                }
            }
        }

        float dt = clock.restart().asSeconds();
        dt = std::min(dt, 0.05f);

        // ── Physics ───────────────────────────────────────────
        if (running) {
            // Sub-step for accuracy
            const int SUB = 8;
            float sdt = dt / SUB;
            for (int s = 0; s < SUB; ++s) {
                // Pendulum ODE: omega' = -(g/L)*sin(theta) - damping*omega
                for (auto& b : balls) {
                    float alpha = -(G / b.length) * std::sin(b.angle) - DAMPING * b.omega;
                    b.omega += alpha * sdt;
                    b.angle += b.omega * sdt;
                }

                // Collision detection between adjacent balls at rest position
                // Simple model: when ball i and i+1 are both near angle=0 and heading toward each other,
                // exchange momenta for elastic case
                for (int i = 0; i < N-1; ++i) {
                    Ball& a = balls[i];
                    Ball& b = balls[i+1];

                    // Contact distance: sum of radii in angle space
                    float ax = a.pivot_x + std::sin(a.angle) * a.length;
                    float bx = b.pivot_x + std::sin(b.angle) * b.length;
                    float ay = a.pivot_y + std::cos(a.angle) * a.length;
                    float by = b.pivot_y + std::cos(b.angle) * b.length;

                    float dx = bx - ax, dy = by - ay;
                    float dist = std::sqrt(dx*dx + dy*dy);

                    if (dist < a.radius + b.radius) {
                        // Overlap: resolve by computing normal impulse
                        // 1D elastic collision along x (balls are nearly horizontal at contact)
                        // For equal masses: velocities swap
                        float va = a.omega * a.length; // tangential speed
                        float vb = b.omega * b.length;

                        if (va > vb) { // approaching
                            float va_new = vb;
                            float vb_new = va;
                            if (!elastic) {
                                float e = 0.95f; // coefficient of restitution
                                va_new = ((a.mass - e*b.mass)*va + (1+e)*b.mass*vb) / (a.mass+b.mass);
                                vb_new = ((b.mass - e*a.mass)*vb + (1+e)*a.mass*va) / (a.mass+b.mass);
                            }
                            a.omega = va_new / a.length;
                            b.omega = vb_new / b.length;

                            // Separate slightly
                            float overlap = (a.radius + b.radius) - dist;
                            a.angle -= std::asin(overlap * 0.5f / a.length);
                            b.angle += std::asin(overlap * 0.5f / b.length);
                        }
                    }
                }
            }
            t_sim += dt;

            // Trail update
            for (auto& b : balls) {
                b.trail.push_back({b.x(), b.y()});
                if (b.trail.size() > 120) b.trail.pop_front();
            }

            float ke = 0.f; for (auto& b : balls) ke += b.ke();
            ke_hist.push_back(ke);
            if (ke_hist.size() > 300) ke_hist.pop_front();
            ke_max = std::max(ke_max, ke);
        }

        // ── Draw ──────────────────────────────────────────────
        window.clear(sf::Color(10, 10, 18));

        // Ceiling bar
        {
            float cx = (float)window.getSize().x / 2.f;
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
            float speed_norm = std::min(b.speed() / 5.f, 1.f);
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
                          {vx * 0.3f, vy * 0.3f},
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
            float cx = (float)window.getSize().x / 2.f;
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

            sf::Text plbl("p", font, 10);
            plbl.setFillColor(sf::Color(150,150,200));
            plbl.setPosition(cx - bw/2.f - 18, by);
            window.draw(plbl);
        }

        drawKEGraph(window, font, ke_hist, ke_max);
        drawHUD(window, font, balls, elastic, pulled_left, pulled_right);
        drawAnalytics(window, font, balls, elastic, t_sim);

        window.display();
    }
    return 0;
}