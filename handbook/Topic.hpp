#pragma once
// =============================================================
//  MajoranaLab :: handbook/Topic.hpp
//
//  Core data structures for the physics handbook.
// =============================================================

#include <string>
#include <vector>

namespace majorana::handbook {

// A single "card" inside a topic: a formula block with description
struct Formula {
    std::string name;
    std::string expression;
    std::string units;
    std::string derivation;
};

// A complete topic (e.g. "Projectile Motion")
struct Topic {
    std::string id;
    std::string title;
    std::string icon;                      
    std::string summary;
    std::vector<Formula> formulas;
    std::vector<std::string> related;        
    std::string demo_binary;                  
    std::string example{};
    std::string reference{};
};

struct Chapter {
    std::string title;        
    std::vector<Topic> topics;
    bool extra = false;
};

} // namespace majorana::handbook
