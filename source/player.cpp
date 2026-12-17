#include <cmath>

#include "player.h"
#include "utils.h"
#include "constants.h"

Player::Player()
	: box(vec2(),32,48) {
	respawn();
}

void Player::update(float /*deltaTime*/) {
	// limit player speed
	velocity.x = clamp(velocity.x, -RUNSPEED, RUNSPEED);
	velocity.y = clamp(velocity.y, MAXRISESPEED, MAXFALLSPEED);
	// future player state updates go here
	if ( velocity.x == 0.0f ) {
		walkDistance = 0.0f;
	}
}

void Player::respawn() {
	box.location = vec2(100.0f, 100.0f);
	velocity = vec2(0.0f, 0.0f);
	onground = false;
	facing = FACING_RIGHT;
	tile = SPRITE_STANDING;
	walkDistance = 0.0f;
}

void Player::updateSprite() {
	if ( !onground ) {
		tile = SPRITE_JUMPING;
	} else if (velocity.x == 0.0f) {
		tile = SPRITE_STANDING;
	} else if ( ((signed int)walkDistance / STRIDE) % 2 ) {
		tile = SPRITE_WALKING_1;
	} else {
		tile = SPRITE_WALKING_2;
	}
}
