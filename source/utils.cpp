#include "utils.h"

float clamp(const float& f, float min, float max) {
	/* DEBUG: May want to define a custom macro for this so SYS_Report
	 *  can be used instead of standard output. */
	// assert( min <= max);

	if (f < min) { return min;}
	if (f > max) { return max;}
	else { return f; }
}
