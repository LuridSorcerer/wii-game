#ifndef BLOCK_H
#define BLOCK_H

#include "vec2.h"

class Block {
public:
	vec2 location;
	float w, h;

	/* Block(float x, float y, float width, float height)
	 * Create a block with the specified location and size. */
	Block(float x, float y, float w, float h);

	/* left(void)
	 * Calculate and return the block's left edge x location */
	float left() const;

	/* right(void)
	 * Calculate and return the block's right edge x location */
	float right() const;

	/* top(void)
	 * Calculate and return the block's top edge y location */
	float top() const;

	/* bottom(void)
	 * Calculate and return the block's bottom edge y location */
	float bottom() const;
};

#endif
