#pragma once
// =============================================================
//  MajoranaLab :: handbook/TopicRegistry.hpp
//
//  Central registry of all handbook topics, organized by chapters.
// =============================================================

#include "Topic.hpp"
#include "chapters/kinematics.hpp"
#include "chapters/dynamics.hpp"
#include "chapters/labs.hpp"
#include "chapters/light.hpp"
#include <vector>
#include <string>
#include <algorithm>
#include <cctype>

namespace majorana::handbook {

class TopicRegistry {
public:
    TopicRegistry() {
        chapters_.push_back(Chapter{
            "Chapter I — Kinematics: The Geometry of Motion",
            kinematicsTopics()
        });
        chapters_.push_back(Chapter{
            "Chapter II — Dynamics: Forces and Newton's Laws",
            dynamicsTopics()
        });
        chapters_.push_back(gravityChapter());
        chapters_.push_back(thermalChapter());
        chapters_.push_back(fluidChapter());
        chapters_.push_back(electromagnetismChapter());
        chapters_.push_back(lightChapter());
    }

    const std::vector<Chapter>& chapters() const { return chapters_; }

    const Topic* find(const std::string& id) const {
        for (const auto& ch : chapters_)
            for (const auto& t : ch.topics)
                if (t.id == id) return &t;
        return nullptr;
    }

    std::vector<const Topic*> search(const std::string& query) const {
        std::string q = query;
        std::transform(q.begin(), q.end(), q.begin(), ::tolower);
        std::vector<const Topic*> results;
        for (const auto& ch : chapters_) {
            for (const auto& t : ch.topics) {
                auto lower = [](std::string s) {
                    std::transform(s.begin(), s.end(), s.begin(), ::tolower);
                    return s;
                };
                if (lower(t.id).find(q)      != std::string::npos ||
                    lower(t.title).find(q)   != std::string::npos ||
                    lower(t.summary).find(q) != std::string::npos)
                    results.push_back(&t);
            }
        }
        return results;
    }

private:
    std::vector<Chapter> chapters_;
};

} // namespace majorana::handbook
