#ifndef PLAYER_H
#define PLAYER_H

#include "vec2.h"
#include "utils.h"

constexpr float MAXSPEED = 200.0f;
constexpr float JUMP     = 5000.0f;
constexpr float MAXFALLSPEED = 500.0f;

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
