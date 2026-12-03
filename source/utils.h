#ifndef UTILS_H
#define UTILS_H

/* clamp (const float& value, float min, float max
 * Determines if the given value is within the minimum and maximum
 * values provided. If so, the value is returned as-is, otherwise the 
 * minimum or maximum is returned. */
float clamp(const float& f, float min, float max);

#endif
