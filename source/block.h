#ifndef BLOCK_H
#define BLOCK_H

#include "box.h"
#include "vec2.h"

class Block {
public:
	Box box;

	/* Block(float x, float y, float width, float height)
	 * Create a block with the specified location and size. */
	Block(float x, float y, float w, float h);
};

#endif
