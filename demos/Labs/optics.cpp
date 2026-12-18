#include "Lab.hpp"
#include "optics/Light.hpp"
using namespace lab;
using namespace majorana::optics;
struct Optics {
    int angle = 45, index = 150, nm = 550, spacing = 30;
    int otherIndex = 100, widthPercent = 0, distanceCm = 100;
    double phase = 0;
    const majorana::study::Guide& guide() const {
        return slits ? majorana::study::slits : majorana::study::optics;
    }
    void topic(std::string_view id) { slits = id == "interference"; }
    void preset(int index) {
        *this = Optics{};
        if (index == 1)
            reverse = true;
        if (index == 2) {
            slits = true;
            widthPercent = 50;
        }
    }
    bool reverse = false, slits = false;
    void key(sf::Keyboard::Key k) {
        if (k == sf::Keyboard::M)
            slits = !slits;
        if (!slits && k == sf::Keyboard::S)
            reverse = !reverse;
        int horizontal = (k == sf::Keyboard::Right) - (k == sf::Keyboard::Left);
        int vertical = (k == sf::Keyboard::Up) - (k == sf::Keyboard::Down);
        if (slits) {
            nm = std::clamp(nm + 10 * horizontal, 400, 700);
            spacing = std::clamp(spacing + vertical, 10, 60);
            widthPercent = std::clamp(
                widthPercent + 10 * ((k == sf::Keyboard::W) - (k == sf::Keyboard::S)), 0, 80);
            distanceCm = std::clamp(
                distanceCm + 10 * ((k == sf::Keyboard::Q) - (k == sf::Keyboard::A)), 50, 200);
        } else {
            angle = std::clamp(angle + horizontal, 0, 85);
            index = std::clamp(index + 5 * vertical, 100, 250);
            otherIndex = std::clamp(
                otherIndex + 5 * ((k == sf::Keyboard::Q) - (k == sf::Keyboard::A)), 100, 250);
        }
    }
    void rays(Canvas& canvas) {
        double n1 = otherIndex / 100., n2 = index / 100.;
        if (reverse)
            std::swap(n1, n2);
        auto power = fresnel(n1, n2, angle * halfPi / 90);
        double rad = angle * halfPi / 90;
        auto out = refraction(n1, n2, rad);
        auto critical = criticalAngle(n1, n2);
        canvas.box({40, 320}, {620, 204}, Color(25, 49, 78));
        canvas.line({40, 320}, {660, 320}, muted);
        for (float y = 132; y < 517; y += 14)
            canvas.line({350, y}, {350, y + 7});
        auto ray = [&](double theta, int side, Color color, bool incoming = false) {
            Point d(std::sin(theta), side * std::cos(theta)), p(350, 320);
            canvas.line(p, p + d * 180.f, color);
            // Phase markers travel more slowly in the higher-index medium.
            double n = side < 0 ? n1 : n2;
            for (double i = incoming ? 1 - phase : phase; i * 36 < 180 * n; ++i)
                canvas.dot(p + d * float(i * 36 / n), 3, color);
            Point tip = p + d * (incoming ? 65.f : 125.f);
            Point normal(-d.y, d.x);
            for (float offset : {-5.f, 5.f})
                canvas.line(tip, tip + d * (incoming ? 11.f : -11.f) + normal * offset, color);
        };
        ray(-rad, -1, gold, true);
        if (power.unpolarized() > 0)
            ray(rad, -1, muted);
        if (out && power.unpolarized() < 1)
            ray(*out, 1, mint);
        canvas.dot({350, 320}, 4, sf::Color::White);
        canvas.label(42, 93, "Incident", 16, gold);
        if (power.unpolarized() > 0)
            canvas.label(545, 93, "Reflected", 16);
        canvas.label(42, 526,
                     !out                       ? "Total internal reflection"
                     : power.unpolarized() == 1 ? "Critical angle"
                                                : "Transmitted",
                     16, mint);
        canvas.showDetails();
        canvas.label(734, 123, "Snell's law", 22, mint);
        canvas.label(734, 165,
                     "Upper n    " + number(n1) + (reverse ? "     Up / Down" : "     Q / A"));
        canvas.label(734, 199,
                     "Lower n    " + number(n2) + (reverse ? "     Q / A" : "     Up / Down"));
        canvas.label(734, 251, "Incident     " + std::to_string(angle) + " deg");
        canvas.label(734, 286,
                     "Refracted  " + (out ? number(*out * 90 / halfPi) + " deg" : "none"));
        canvas.label(734, 321,
                     "Critical      " +
                         (critical ? number(*critical * 90 / halfPi) + " deg" : "none"));
        canvas.label(734, 371, "FRESNEL POWER   /   %", 15, gold);
        canvas.label(734, 403,
                     "Rs   " + number(power.s * 100) + "      Rp   " + number(power.p * 100), 16);
        double r = power.unpolarized();
        canvas.box({734, 446}, {295, 8}, mint);
        canvas.box({734, 446}, {float(295 * r), 8}, muted);
        canvas.label(734, 470, "R  " + number(100 * r) + "     T  " + number(100 * (1 - r)), 16);
        canvas.label(734, 500, "Unpolarized light", 14);
        canvas.formula("n1 sin(i) = n2 sin(t)",
                       number(n1 * std::sin(rad), 4) + (out ? " = " + number(n2 * std::sin(*out), 4)
                                                            : " > n2 = " + number(n2)));
    }

    void fringes(Canvas& canvas) {
        const double wavelength = nm * 1e-9, gap = spacing * 1e-6, L = distanceCm / 100.,
                     width = widthPercent * .01 * gap;
        const double delta = L * wavelength / gap;
        const double span = std::min(.15, 4 * delta);
        canvas.label(40, 100, "Intensity / central maximum", 17, mint);
        canvas.label(432, 100, "Point-slit reference", 15, muted);
        canvas.line({40, 355}, {640, 355});
        for (int x = 0; x <= 600; x++) {
            double y = (x - 300) * span / 300, theta = std::atan(y / L);
            double intensity = doubleSlit(wavelength, gap, theta, width);
            float px = 40 + x;
            canvas.line({px, 355}, {px, float(355 - 185 * intensity)}, mint);
            if (x % 3 == 0)
                canvas.dot({px, float(355 - 185 * doubleSlit(wavelength, gap, theta))}, 1.6f,
                           muted);
            canvas.line({px, 382}, {px, 467},
                        Color(255 * intensity, 190 * intensity, 92 * intensity));
        }
        canvas.label(40, 485, "-" + number(span * 1000, 1) + " mm", 15);
        canvas.label(334, 485, "0", 15);
        canvas.label(555, 485, number(span * 1000, 1) + " mm", 15);
        canvas.label(40, 525, "Screen position    /    gold encodes relative intensity", 15);
        canvas.showDetails();
        canvas.label(734, 123, "Double slit", 22, mint);
        canvas.label(734, 166, "Wavelength    " + std::to_string(nm) + " nm");
        canvas.label(734, 201, "Slit centers    " + std::to_string(spacing) + " um");
        canvas.label(734, 236, "Slit width       " + number(width * 1e6, 1) + " um");
        canvas.label(734, 271, "Screen           " + number(L) + " m");
        canvas.label(734, 326, "FIRST ORDER   /   point slits", 15, gold);
        canvas.label(734, 366, "Paraxial     " + number(1000 * delta) + " mm");
        canvas.label(734, 401,
                     "Angular      " + number(1000 * L * std::tan(std::asin(wavelength / gap))) +
                         " mm");
        canvas.label(734, 451, "Width / gap    " + std::to_string(widthPercent) + " %", 16, mint);
        canvas.label(734, 488, "M   return to refraction", 15);
        canvas.formula(
            "I/Imax = cos^2(pi d sin(theta)/lambda) sinc^2(beta)",
            "At order 1    I/Imax = " +
                number(doubleSlit(wavelength, gap, std::asin(wavelength / gap), width), 4));
    }
    void draw(Canvas& canvas, double dt) {
        phase = std::fmod(phase + 2 * dt, 1.0);
        if (slits)
            fringes(canvas);
        else
            rays(canvas);
    }
};
int run_optics_demo(sf::RenderWindow& window, std::string_view topic) {
    return lab::run<Optics>(window, topic, majorana::study::optics, "Light and waves",
                            "M mode   S swap   Arrows adjust   Q/A n or L   W/S width");
}
