#pragma once
// =============================================================
//  MajoranaLab :: handbook/TopicRegistry.hpp
//
//  Central registry of all handbook topics.
//  Add new chapters by calling their factory function here.
// =============================================================

#include "Topic.hpp"
#include "chapters/kinematics.hpp"
#include "chapters/dynamics.hpp"
#include <vector>
#include <string>
#include <algorithm>

namespace majorana::handbook {

class TopicRegistry {
public:
    TopicRegistry() {
        // ── Phase I: Classical Mechanics ──────────────────
        for (auto& t : kinematicsTopics()) topics_.push_back(std::move(t));
        for (auto& t : dynamicsTopics())   topics_.push_back(std::move(t));
        // Phase II, III ... added here as chapters are completed
    }

    // All topics
    const std::vector<Topic>& all() const { return topics_; }

    // Find by exact id
    const Topic* find(const std::string& id) const {
        for (const auto& t : topics_)
            if (t.id == id) return &t;
        return nullptr;
    }

    // Case-insensitive search in id, title, summary
    std::vector<const Topic*> search(const std::string& query) const {
        std::string q = query;
        std::transform(q.begin(), q.end(), q.begin(), ::tolower);

        std::vector<const Topic*> results;
        for (const auto& t : topics_) {
            auto lower = [](std::string s) {
                std::transform(s.begin(), s.end(), s.begin(), ::tolower);
                return s;
            };
            if (lower(t.id).find(q)      != std::string::npos ||
                lower(t.title).find(q)   != std::string::npos ||
                lower(t.summary).find(q) != std::string::npos)
            {
                results.push_back(&t);
            }
        }
        return results;
    }

private:
    std::vector<Topic> topics_;
};

} // namespace majorana::handbook
