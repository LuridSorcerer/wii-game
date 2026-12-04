#include <cmath>

#include "physics.h"
#include "player.h"
#include "block.h"

void Physics::applyFriction(float& velocity, float frictionAmount) {
	if (velocity > frictionAmount) {
		velocity -= frictionAmount;
	} else if (velocity < -frictionAmount) {
		velocity += frictionAmount;
	} else {
		velocity = 0.0f;
	}
}

bool Physics::isColliding(const Box& pl, const Box& b) {
	return pl.left()   < b.right()  &&
		   pl.right()  > b.left()   &&
		   pl.top()    < b.bottom() &&
		   pl.bottom() > b.top();
}

void Physics::resolveCollision(Box& pl, const Box& b) {
	// store the x-axis and y-axis overlap amounts
	float overlapX = 0.0f;
	float overlapY = 0.0f;

	// calculate x-axis overlap
	if ( pl.left() < b.left() ) {
		overlapX = pl.right() - b.left();
	} else {
		overlapX = pl.left() - b.right();
	}

	// calculate y-axis overlap
	if ( pl.top() < b.top() ) {
		overlapY = pl.bottom() - b.top();
	} else {
		overlapY = pl.top()  - b.bottom();
	}

	// move on the shorter intrusion axis
	if ( std::fabs(overlapX) < std::fabs(overlapY) ) {
		pl.location.x -= overlapX;
		pl.velocity.x = 0;
	} else {
		if (pl.top() < b.top()) { pl.onground = true; }
		pl.location.y -= overlapY;
		pl.velocity.y = 0;
	}
}
