#ifndef PLAYER_H
#define PLAYER_H

#include "box.h"

class Player {
public:
	Box box;
	vec2 velocity;
	bool onground;
	bool facing;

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

	/* respawn(void)
	 * Reset player velocity and position. */
	void respawn();
};

#endif
