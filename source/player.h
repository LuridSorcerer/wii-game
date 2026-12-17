#ifndef PLAYER_H
#define PLAYER_H

#include "box.h"

enum Facing {
	FACING_LEFT  = 0,
	FACING_RIGHT = 1
};

enum SpriteClip {
	SPRITE_STANDING,
	SPRITE_WALKING_1,
	SPRITE_WALKING_2,
	SPRITE_JUMPING
};

class Player {
public:
	Box box;
	vec2 velocity;
	bool onground;
	Facing facing;
	unsigned int tile; /* TODO: Create Enum for sprite names */
	float walkDistance;

	/* Player(void)
	 * Create player object. Values are initialized automatically, but
	 * this may change or be overloaded in the future based on the game
	 * parameters. */
	Player();

	/* update(float deltaTime)
	 * Update the player state based on the delta time since the last
	 * update. */
	void update(float /*deltaTime*/);

	/* respawn(void)
	 * Reset player velocity and position. */
	void respawn();

	/* updateSprite()
	 * Selects a sprite for rendering based on the player's current
	 * state (on ground, movement distance and direction, etc.) */
	 void updateSprite();
};

#endif
