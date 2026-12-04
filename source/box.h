#ifndef BOX_H
#define BOX_H

#include "vec2.h"

class Box {
public:
	vec2 location;
	vec2 velocity;
	float w, h;
	bool onground;

	Box();
	Box(vec2, float, float);

	/* left(void)
	 * Calculate and return the player's left edge x location */
	float left() const;

	/* right(void)
	 * Calculate and return the player's right edge x location */
	float right() const;

	/* top(void)
	 * Calculate and return the player's top edge y location */
	float top() const;

	/* bottom(void)
	 * Calculate and return the player's bottom edge y location */
	float bottom() const;
};

#endif
