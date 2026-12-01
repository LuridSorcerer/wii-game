#ifndef TIMER_H
#define TIMER_H

class Timer {

private:
    float deltaTime;
    unsigned long int currentTicks, lastTicks;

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
    float getDeltaTime();

};

#endif
