#pragma once

class PlayLayer;

namespace sync {

void resetFrameClock(PlayLayer* playLayer);
void setFrameClock(PlayLayer* playLayer, double rawTick);
void advanceFrameClock(PlayLayer* playLayer);
void removeFrameClock(PlayLayer* playLayer);
int currentFrame(PlayLayer* playLayer);
double currentFrameExact(PlayLayer* playLayer);

} // namespace sync
