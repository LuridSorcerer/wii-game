#include "utils.h"

float clamp(const float& f, float min, float max) {
	// DEBUG
	// assert( min <= max);

	if (f < min) { return min;}
	if (f > max) { return max;}
	else { return f; }
}
