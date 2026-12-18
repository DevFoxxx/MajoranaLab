#include "Lab.hpp"
#include "modern/Duality.hpp"
#include <array>
#include <random>

namespace {
using namespace lab;
using namespace majorana::modern;
struct Beam {
    static constexpr int bins = 160;
    static constexpr double span = .0016;
    double energy = 100, gap = 500, length = 1, wavelength = 400, work = 2.3, power = 1;
    bool photo = false, recorded = false;
    std::array<int, bins> counts{};
    std::array<double, bins> probability{};
    std::mt19937 engine{1927};
    std::discrete_distribution<int> detector;
    std::vector<Point> hits;
    int total = 0;
    double carry = 0;

    double lambda() const { return matterWavelength(electronMass, energy * electronVolt); }
    double spacing() const { return length * lambda() / (gap * 1e-9); }
    Beam() { prepare(); }
    void prepare() {
        total = 0;
        carry = 0;
        counts.fill(0);
        hits.clear();
        for (int i = 0; i < bins; ++i)
            probability[i] =
                fringeWeight(((i + .5) / bins - .5) * span, span / bins, spacing(), recorded);
        detector = std::discrete_distribution<int>(probability.begin(), probability.end());
        auto normalized = detector.probabilities();
        std::copy(normalized.begin(), normalized.end(), probability.begin());
    }
    const majorana::study::Guide& guide() const {
        return photo ? majorana::study::photons : majorana::study::duality;
    }
    void topic(std::string_view id) { photo = id == "photoelectric"; }
    void preset(int i) {
        if (photo) {
            wavelength = i == 0 ? 400 : i == 1 ? 600 : 250;
            work = 2.3;
            power = i == 2 ? 5 : 1;
        } else {
            energy = i == 1 ? 400 : 100;
            gap = 500;
            length = 1;
            recorded = i == 2;
            prepare();
        }
    }
    void key(sf::Keyboard::Key k) {
        using K = sf::Keyboard;
        int dx = (k == K::Right) - (k == K::Left), dy = (k == K::Up) - (k == K::Down);
        if (k == K::M) {
            photo = !photo;
            return;
        }
        if (photo) {
            wavelength = std::clamp(wavelength + 10 * dx, 150., 900.);
            work = std::clamp(work + .1 * dy, 1., 6.);
            if (k == K::L)
                power = power == 1 ? 5 : power == 5 ? 10 : 1;
        } else if (dx || dy || k == K::L || k == K::S) {
            energy = std::clamp(energy + 10 * dx, 10., 500.);
            gap = std::clamp(gap + 50 * dy, 100., 1000.);
            if (k == K::L)
                length = length == 1 ? 2 : length == 2 ? .5 : 1;
            if (k == K::S)
                recorded = !recorded;
            prepare();
        }
    }
    void photons(Canvas& c) {
        double e = photonEnergy(wavelength * 1e-9);
        auto k = photoelectronEnergy(wavelength * 1e-9, work * electronVolt);
        const double cut = planck * majorana::modern::c / (work * electronVolt) * 1e9;
        auto at = [](double nm) { return float(75 + nm * .43); };
        auto y = [](double ev) { return float(465 - 43 * ev); };
        c.label(35, 104, "Stopping potential (V)   /   wavelength (nm)", 19, mint);
        c.line({75, 145}, {75, 465});
        c.line({75, 465}, {640, 465});
        for (int i = 0; i <= 7; ++i)
            c.label(45, y(i) - 10, number(i, 0), 14);
        for (int nm = 200; nm <= 1200; nm += 200)
            c.label(at(nm) - 14, 478, number(nm, 0), 14);
        for (int i = 151; i <= cut; ++i) {
            auto point = [&](int n) {
                return Point{at(n), y(photonEnergy(n * 1e-9) / electronVolt - work)};
            };
            c.line(point(i - 1), point(i), mint);
        }
        c.line({at(cut), 150}, {at(cut), 465}, blue);
        c.line({at(wavelength), 150}, {at(wavelength), 465}, gold);
        if (k)
            c.dot({at(wavelength), y(*k / electronVolt)}, 5, gold);
        c.label(40, 521,
                "Blue   threshold       Gold   incident light       Mint   allowed emission", 15);
        c.showDetails();
        c.label(734, 122, "Photoelectric effect", 23, mint);
        c.label(734, 177, "λ    " + number(wavelength, 0) + " nm");
        c.label(734, 212, "Work function    " + number(work) + " eV");
        c.label(734, 247, "Cutoff    " + number(cut, 1) + " nm", 17, mint);
        c.label(734, 282, "Photon energy    " + number(e / electronVolt, 3) + " eV");
        c.label(734, 317, "Power    " + number(power, 0) + " mW");
        c.label(734, 352, number(power * 1e-18 / e, 3) + " × 10¹⁵ photons/s");
        c.label(734, 413, k ? "Vstop    " + number(*k / electronVolt, 3) + " V" : "Below threshold",
                20, gold);
        c.label(734, 468, "Single photons, ideal surface", 16);
        c.label(734, 499, "Arrows   λ / work      L   power", 15);
        c.formula("Kmax = hc / λ − φ     (hc / λ ≥ φ)", k ? number(e / electronVolt, 3) + " − " +
                                                                number(work) + " = " +
                                                                number(*k / electronVolt, 3) + " eV"
                                                          : "No emitted beam. Vstop is undefined.");
    }
    void draw(Canvas& c, double dt) {
        if (photo) {
            photons(c);
            return;
        }
        carry += dt * 1500;
        while (carry >= 1) {
            --carry;
            int bin = detector(engine);
            ++counts[bin];
            ++total;
            Point hit{float(32 + 4 * bin + 2),
                      std::uniform_real_distribution<float>(146, 242)(engine)};
            if (hits.size() < 2500)
                hits.push_back(hit);
            else
                hits[total % hits.size()] = hit;
        }
        c.label(32, 101, "Electron screen   /   most recent 2,500 detections", 19, mint);
        c.box({32, 143}, {640, 102}, Color(20, 40, 68));
        for (auto hit : hits)
            c.dot(hit, 1.35, gold);
        const double peak =
            std::max(double(*std::max_element(counts.begin(), counts.end())),
                     total*(*std::max_element(probability.begin(), probability.end())));
        c.label(32, 266, "Counts per bin    /    scale 0 – " + number(peak, 0), 16);
        Point last;
        for (int i = 0; i < bins; ++i) {
            const float scale = 177 / std::max(1., peak);
            float h = counts[i] * scale;
            c.box({float(32 + 4 * i), 488 - h}, {3, h}, blue);
            Point p{float(34 + 4 * i), float(488 - total * probability[i] * scale)};
            if (i)
                c.line(last, p, mint);
            last = p;
        }
        c.line({32, 488}, {672, 488});
        c.label(32, 496, "−0.8 mm", 15);
        c.label(348, 496, "0", 15);
        c.label(598, 496, "+0.8 mm", 15);
        c.label(32, 530, "Blue   counts      Mint   predicted mean       Bin width 10 µm", 15);
        c.showDetails();
        c.label(734, 123, recorded ? "Path recorded" : "Coherent paths", 22, mint);
        c.label(734, 178, "K    " + number(energy, 0) + " eV");
        c.label(734, 214, "Slit gap    " + number(gap, 0) + " nm");
        c.label(734, 250, "Distance    " + number(length, 1) + " m");
        c.label(734, 286, "λ    " + number(lambda() * 1e12, 2) + " pm", 18, gold);
        c.label(734, 322,
                recorded ? "No fringes" : "Spacing    " + number(spacing() * 1e3, 3) + " mm");
        c.label(734, 368, std::to_string(total) + " electrons", 20, mint);
        c.label(734, 425, "Equal point sources, small angles", 15);
        c.label(734, 460, "Arrows   K / gap      L   distance", 15);
        c.label(734, 495, "S   Toggle path record", 15);
        c.formula("λ = h / √(2mK + K²/c²)     Δy ≈ Lλ / d",
                  recorded ? "Constant density   p = 1/160"
                           : "Δy ≈ " + number(spacing() * 1e6, 1) +
                                 " µm     N = " + std::to_string(total));
    }
};
} // namespace
int run_duality_demo(sf::RenderWindow& window, std::string_view topic) {
    return lab::run<Beam>(
        window, topic, majorana::study::duality, "Wave–particle duality",
        "M   Electrons / photons     Arrows   parameters     L   distance / power     S   path");
}
