#include "player.h"

Player::Player() {
	location.x = 100.0f;
	location.y = 100.0f;
	velocity.x = 0.0f;
	velocity.y = 0.0f;
	w = 32;
	h = 48;
	onground = false;
}

void Player::update(float deltaTime) {
	// limit player speed
	velocity.x = clamp(velocity.x, -RUNSPEED, RUNSPEED);
	velocity.y = clamp(velocity.y, MAXRISESPEED, MAXFALLSPEED);

	// move player
	location += (velocity * deltaTime);

	// assume player is not on ground
	// will be set to true while handling block collison
	onground = false;
}

float Player::left()   const { return location.x - (w/2.0f); }

float Player::right()  const { return location.x + (w/2.0f); }

float Player::top()    const { return location.y - (h/2.0f); }

float Player::bottom() const { return location.y + (h/2.0f); }

void Player::respawn() {
	location = vec2(100.0f, 100.0f);
	velocity = vec2(0.0f, 0.0f);
	onground = false;
}
