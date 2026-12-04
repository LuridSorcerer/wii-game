#include "timer.h"

Timer::Timer() {
	deltaTime = 0.0f;
	currentTicks = lastTicks = gettime();
	update();
}

void Timer::update() {
	lastTicks = currentTicks;
	currentTicks = gettime();
	deltaTime = ((currentTicks - lastTicks) / (float)TB_TIMER_CLOCK ) / 1000;
	deltaTime = clamp(deltaTime, 0.0f, 0.03f);
}

float Timer::getDeltaTime() const {
	return deltaTime;
}
