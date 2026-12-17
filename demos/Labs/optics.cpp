#include "Lab.hpp"
#include "optics/Light.hpp"
using namespace lab;
using namespace majorana::optics;
struct Optics {
    int angle = 45, index = 150, nm = 550, spacing = 30;
    double phase = 0;
    bool reverse = false, slits = false;
    void key(sf::Keyboard::Key k) {
        if (k == sf::Keyboard::M)
            slits = !slits;
        if (k == sf::Keyboard::S)
            reverse = !reverse;
        int horizontal = (k == sf::Keyboard::Right) - (k == sf::Keyboard::Left);
        int vertical = (k == sf::Keyboard::Up) - (k == sf::Keyboard::Down);
        if (slits) {
            nm = std::clamp(nm + 10 * horizontal, 400, 700);
            spacing = std::clamp(spacing + vertical, 10, 60);
        } else {
            angle = std::clamp(angle + horizontal, 0, 85);
            index = std::clamp(index + 5 * vertical, 105, 200);
        }
    }
    void rays(Canvas &canvas) {
        double n1 = reverse ? index / 100. : 1, n2 = reverse ? 1 : index / 100.;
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
        ray(rad, -1, muted);
        if (out)
            ray(*out, 1, mint);
        canvas.dot({350, 320}, 4, sf::Color::White);
        canvas.label(42, 93, "Incident", 16, gold);
        canvas.label(545, 93, "Reflected", 16);
        canvas.label(50, 485, out ? "Transmitted" : "Total internal reflection", 16, mint);
        canvas.showDetails();
        canvas.label(734, 125, "Snell's law", 23, mint);
        canvas.label(734, 186, "Upper index    " + number(n1));
        canvas.label(734, 225, "Lower index    " + number(n2));
        canvas.label(734, 285, "Incident     " + std::to_string(angle) + " deg");
        canvas.label(734, 325,
                     "Refracted  " + (out ? number(*out * 90 / halfPi) + " deg" : "none"));
        canvas.label(734, 365,
                     "Critical      " +
                         (critical ? number(*critical * 90 / halfPi) + " deg" : "none"));
        canvas.label(734, 446, "Arrows   angle / index", 16, gold);
        canvas.label(734, 481, "Angles from the normal", 15);
    }
    void fringes(Canvas &canvas) {
        double wavelength = nm * 1e-9, gap = spacing * 1e-6;
        canvas.label(40, 109, "Relative intensity   /   I max = 1", 17, mint);
        canvas.line({40, 355}, {640, 355});
        for (int x = 0; x <= 600; x++) {
            double y = (x - 300) * .0002;
            double i = doubleSlit(wavelength, gap, std::atan(y));
            float px = 40 + x;
            canvas.line({px, 355}, {px, float(355 - 185 * i)}, mint);
            canvas.line({px, 382}, {px, 467}, Color(255 * i, 190 * i, 92 * i));
        }
        canvas.label(40, 485, "-60 mm", 15);
        canvas.label(334, 485, "0", 15);
        canvas.label(576, 485, "60 mm", 15);
        canvas.showDetails();
        canvas.label(734, 125, "Double slit", 23, mint);
        canvas.label(734, 185, "Wavelength    " + std::to_string(nm) + " nm");
        canvas.label(734, 225, "Slit gap           " + std::to_string(spacing) + " um");
        canvas.label(734, 265, "Screen            1 m away");
        canvas.label(734, 325, "Near-axis spacing", 16, gold);
        canvas.label(734, 360, number(1000 * wavelength / gap) + " mm", 23, mint);
        canvas.label(734, 446, "Arrows   wavelength / gap", 16, gold);
        canvas.label(734, 481, "Gold encodes intensity", 15);
    }
    void draw(Canvas &canvas, double dt) {
        phase = std::fmod(phase + 2 * dt, 1.0);
        if (slits)
            fringes(canvas);
        else
            rays(canvas);
    }
};
int main() {
    return run<Optics>(majorana::study::optics, "Light and waves",
                       "M   switch experiment     S   swap media     Arrows   adjust");
}
