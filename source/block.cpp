#include "block.h"

Block::Block(float newX, float newY, float newW, float newH) {
	box.location = vec2{newX, newY};
	box.velocity = vec2{0.0f, 0.0f};
	box.w = newW;
	box.h = newH;
}
