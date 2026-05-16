#include "FrameClock.hpp"

#include <Geode/binding/PlayLayer.hpp>

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <unordered_map>

namespace sync {
namespace {

std::unordered_map<std::uintptr_t, double> g_rawTicks;

std::uintptr_t keyFor(PlayLayer* playLayer) {
    return reinterpret_cast<std::uintptr_t>(playLayer);
}

} // namespace

void resetFrameClock(PlayLayer* playLayer) {
    if (!playLayer) return;
    g_rawTicks[keyFor(playLayer)] = 0.0;
}

void setFrameClock(PlayLayer* playLayer, double rawTick) {
    if (!playLayer) return;
    g_rawTicks[keyFor(playLayer)] = std::max(0.0, rawTick);
}

void advanceFrameClock(PlayLayer* playLayer) {
    if (!playLayer) return;
    g_rawTicks[keyFor(playLayer)] += 1.0;
}

void removeFrameClock(PlayLayer* playLayer) {
    if (!playLayer) return;
    g_rawTicks.erase(keyFor(playLayer));
}

int currentFrame(PlayLayer* playLayer) {
    return static_cast<int>(std::llround(currentFrameExact(playLayer)));
}

double currentFrameExact(PlayLayer* playLayer) {
    if (!playLayer) return 0;
    auto it = g_rawTicks.find(keyFor(playLayer));
    if (it == g_rawTicks.end()) return 0;
    return it->second;
}

} // namespace sync
