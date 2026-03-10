#pragma once
#include "Topic.hpp"
#include "chapters/kinematics.hpp"
#include <vector>
#include <algorithm>

namespace majorana::handbook {

class TopicRegistry {
public:
    TopicRegistry() { populate(); }

    const std::vector<Topic>& all() const { return topics_; }

    const Topic* find(const std::string& id) const {
        auto it = std::find_if(topics_.begin(), topics_.end(),
            [&](const Topic& t){ return t.id == id; });
        return it != topics_.end() ? &(*it) : nullptr;
    }

    std::vector<const Topic*> search(const std::string& query) const {
        std::vector<const Topic*> results;
        std::string q = toLower(query);
        for (const auto& t : topics_)
            if (toLower(t.title).find(q) != std::string::npos ||
                toLower(t.summary).find(q) != std::string::npos)
                results.push_back(&t);
        return results;
    }

private:
    std::vector<Topic> topics_;

    static std::string toLower(std::string s) {
        for (auto& c : s) c = static_cast<char>(std::tolower(c));
        return s;
    }

    void populate() {
        for (auto& t : kinematicsTopics())
            topics_.push_back(t);
        // future: dynamicsTopics(), energyTopics(), ...
    }
};

} // namespace majorana::handbook
