#pragma once
#include "TopicRegistry.hpp"
namespace majorana::handbook {
int openReader(const TopicRegistry& registry, const Topic* initial, bool startLab = false);
}
