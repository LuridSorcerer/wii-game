#ifndef VEC2_H
#define VEC2_H

struct vec2 {
	float x, y;

	vec2();
	vec2(float,float);
	vec2 operator*(float f) const;
	vec2 operator+(vec2 v) const;
	vec2& operator+=(vec2 v);
};

#endif
