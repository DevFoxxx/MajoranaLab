#pragma once
#include <string_view>

namespace majorana::study {
struct Guide {
    std::string_view binary, title;
    struct Parameter {
        std::string_view symbol, meaning, unit;
    };
    Parameter parameters[5];
    std::string_view equation, explanation, experiment;
};
} // namespace majorana::study
