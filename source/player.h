#ifndef PLAYER_H
#define PLAYER_H

#include "vec2.h"
#include "utils.h"
#include "physics.h"

class Player {
public:
	vec2 location, velocity;
	float w, h;
	bool onground;

	Player();
	void update(float deltaTime);

	float left() const;
	float right() const;
	float top() const;
	float bottom() const;
};

#endif
