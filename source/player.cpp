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
		clamp(&velocity.x, -MAXSPEED, MAXSPEED);
		// clamp(&velocity.y, -MAXSPEED, MAXSPEED);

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
