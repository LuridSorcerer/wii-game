#include "vec2.h"

vec2::vec2() {
	x = 0.0f;
	y = 0.0f;
}

vec2::vec2(float xcoord, float ycoord) {
	x = xcoord;
	y = ycoord;
}

vec2 vec2::operator*(float f) const {
	return {x*f, y*f};
}

vec2 vec2::operator+(vec2 v) const {
	return { x+v.x, y+v.y };
}

vec2& vec2::operator+=(vec2 v) {
	x += v.x;
	y += v.y;
	return *this;
}
