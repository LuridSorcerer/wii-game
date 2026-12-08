#include "player.h"
#include "utils.h"
#include "constants.h"

Player::Player()
	: box(vec2(),32,48) {
	respawn();
	velocity = vec2{0.0f, 0.0f};
	onground = false;
}

void Player::update(float deltaTime) {
	// limit player speed
	velocity.x = clamp(velocity.x, -RUNSPEED, RUNSPEED);
	velocity.y = clamp(velocity.y, MAXRISESPEED, MAXFALLSPEED);
}

void Player::respawn() {
	box.location = vec2(100.0f, 100.0f);
	velocity = vec2(0.0f, 0.0f);
	onground = false;
}
