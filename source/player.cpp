#include "player.h"
#include "utils.h"
#include "constants.h"

Player::Player()
	: box(vec2(),32,48) {
	respawn();
}

void Player::update(float deltaTime) {
	// limit player speed
	velocity.x = clamp(velocity.x, -RUNSPEED, RUNSPEED);
	velocity.y = clamp(velocity.y, MAXRISESPEED, MAXFALLSPEED);
	// future player state updates go here
}

void Player::respawn() {
	box.location = vec2(100.0f, 100.0f);
	velocity = vec2(0.0f, 0.0f);
	onground = false;
	facing = FACING_RIGHT;
}
