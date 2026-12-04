#include "player.h"
#include "utils.h"
#include "constants.h"

Player::Player() {
	box = Box( vec2(100.0,100.0), 32, 48 );
	respawn();
}

void Player::update(float deltaTime) {
	// limit player speed
	box.velocity.x = clamp(box.velocity.x, -RUNSPEED, RUNSPEED);
	box.velocity.y = clamp(box.velocity.y, MAXRISESPEED, MAXFALLSPEED);

	// move player
	box.location += (box.velocity * deltaTime);

	// assume player is not on ground
	// will be set to true while handling block collison
	box.onground = false;
}

void Player::respawn() {
	box.location = vec2(100.0f, 100.0f);
	box.velocity = vec2(0.0f, 0.0f);
	box.onground = false;
}
