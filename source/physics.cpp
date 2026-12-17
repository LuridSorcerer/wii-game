#include "physics.h"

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
	return pl.left()   < b.right()  - EPSILON &&
		   pl.right()  > b.left()   + EPSILON &&
		   pl.top()    < b.bottom() - EPSILON &&
		   pl.bottom() > b.top()    + EPSILON;
}

void Physics::moveWithCollision(Player& pl, const std::vector<Block>& blocks, float deltaTime) {
	// store actor's current velocity
	vec2 moving = pl.velocity;
	// move pl on the X-axis
	float moveDistance = pl.velocity.x * deltaTime;
	pl.box.location.x += moveDistance;
	pl.walkDistance += moveDistance;
	// check for and handle X-axis collision
	for (const auto& b : blocks) {
		if ( isColliding(pl.box,b.box) ) {
			resolveCollisionX(pl.box,b.box,moving.x);
			pl.velocity.x = 0.0f;
		}
	}
	// move pl on Y-axis
	pl.box.location.y += pl.velocity.y * deltaTime;
	// check for and handle Y-axis collision
	pl.onground = false;
	for (const auto& b : blocks) {
		if ( isColliding(pl.box,b.box) ) {
			resolveCollisionY(pl.box,b.box,moving.y);
			pl.velocity.y = 0.0f;
			if (moving.y > 0.0f) { pl.onground = true; }
		}
	}
}

void Physics::resolveCollisionX(Box& pl, const Box& b, float m) {
	// if moving right
	if ( m > 0.0f ) {
		// snap to block's left edge
		pl.location.x = ( b.left() - (pl.w / 2.0f) );
	}
	// if moving left
	else if ( m < 0.0f) {
		// snap to block's right edge
		pl.location.x = ( b.right() + (pl.w / 2.0f) );
	}
}

void Physics::resolveCollisionY(Box& pl, const Box& b, float m) {
	// if moving up
	if ( m < 0.0f ) {
		// snap to block's bottom edge
		pl.location.y = ( b.bottom() + (pl.h / 2.0f) );
	}
	// if moving down
	else if ( m > 0.0f) {
		// snap to block's top edge
		pl.location.y = ( b.top() - (pl.h / 2.0f) );
	}
}
