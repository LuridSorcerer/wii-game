#include "box.h"

Box::Box() {
	location = vec2{0.0f, 0.0f};
	velocity = vec2{0.0f, 0.0f};
	w = 1.0f;
	h = 1.0f;
	onground = false;
}

Box::Box(vec2 loc, float wi, float hi) {
	location = loc;
	velocity = vec2{0.0f, 0.0f};
	w = wi;
	h = hi;
	onground = false;
}

float Box::left()   const { return location.x - (w/2.0f); }

float Box::right()  const { return location.x + (w/2.0f); }

float Box::top()    const { return location.y - (h/2.0f); }

float Box::bottom() const { return location.y + (h/2.0f); }
