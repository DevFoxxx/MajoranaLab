#pragma once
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
};

} // namespace majorana::handbook
