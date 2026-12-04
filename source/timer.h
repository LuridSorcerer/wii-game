#ifndef TIMER_H
#define TIMER_H

#include <gccore.h>
#include <ogc/lwp_watchdog.h>

#include "utils.h"

class Timer {

private:
	float deltaTime;
	u64 currentTicks, lastTicks;

public:
	/* Timer(void)
	 * Create timer and initialize internal values */
	Timer();

	/* update(void)
	 * Measures time since last call and updates internal values.
	 * No return value. */
	void update();

	/* getDeltaTime(void)
	* Returns delta time in seconds. */
	float getDeltaTime() const;
};

#endif
