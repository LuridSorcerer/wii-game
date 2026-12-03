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

	/* Player(void)
	 * Create player object. Values are initialized automatically, but
	 * this may change or be overloaded in the future based on the game
	 * parameters. */
	Player();

	/* update(float deltaTime)
	 * Update the player based on the provided delta time since the
	 * last update. This includes moving the player based on its
	 * current velocity. */
	void update(float deltaTime);

	/* left(void)
	 * Calculate and return the player's left edge x location */
	float left() const;

	/* right(void)
	 * Calculate and return the player's right edge x location */
	float right() const;

	/* top(void)
	 * Calculate and return the player's top edge y location */
	float top() const;

	/* bottom(void)
	 * Calculate and return the player's bottom edge y location */
	float bottom() const;

	/* respawn(void)
	 * Reset player velocity and position. */
	 void respawn();
};

#endif
