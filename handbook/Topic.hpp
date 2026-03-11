#pragma once
// =============================================================
//  MajoranaLab :: handbook/Topic.hpp
// =============================================================

#include <string>
#include <vector>

namespace majorana::handbook {

struct Formula {
    std::string name;
    std::string expression;
    std::string units;
    std::string derivation;
};

struct Topic {
    std::string id;
    std::string title;
    std::string icon;
    std::string summary;
    std::vector<Formula> formulas;
    std::vector<std::string> related;

    // Optional: relative path to the demo binary from the build root.
    // Empty string means no demo available for this topic.
    // Example: "demos/ProjectileMotion/projectile_demo"
    std::string demo_binary;
};

} // namespace majorana::handbook
