#include "game.h"

Game::Game() { }

void Game::init() {
	// initialize devices
	GRRLIB_Init();
	WPAD_Init();

	blocks.push_back( Block(200,400,300,10) );
	blocks.push_back( Block(400,200,30,300) );
	blocks.push_back( Block(300,300,50, 50) );
}

void Game::update() {
	// update delta time
	timer.update();

	// read controller state
	updateControls(p, timer.getDeltaTime());

	// apply gravity
	p.velocity.y += GRAVITY * timer.getDeltaTime();

	// move player
	p.update(timer.getDeltaTime());

	// check for collision
	for ( auto& b : blocks ) {
		if ( isColliding(p,b) ) {
			resolveCollision(p,b);
		}
	}

	// reset player if they fall off
	if(p.top() > SCREEN_HEIGHT) {
		p.respawn();
	}
}

void Game::render() {
	GRRLIB_FillScreen(SOLID_DARKGRAY);
	renderPlayer(p);
	for (const auto& b : blocks) {
		renderBlock(b);
	}
	GRRLIB_Render();
}

void Game::renderPlayer(const Player& p) {
	float halfwidth  = p.w / 2;
	float halfheight = p.h / 2;
	GRRLIB_Rectangle(
		p.location.x - halfwidth,
		p.location.y - halfheight,
		p.w,
		p.h,
		SOLID_WHITE,
		true
	);
}

void Game::renderBlock(const Block& b) {
	float halfwidth  = b.w / 2;
	float halfheight = b.h / 2;
	GRRLIB_Rectangle(
		b.location.x - halfwidth,
		b.location.y - halfheight,
		b.w,
		b.h,
		SOLID_RED,
		true
	);
}

void Game::applyFriction(float& velocity, float frictionAmount) {
	if (velocity > frictionAmount) {
		velocity -= frictionAmount;
	} else if (velocity < -frictionAmount) {
		velocity += frictionAmount;
	} else {
		velocity = 0.0f;
	}
}

void Game::updateControls(Player& pl, float deltaTime) {
	WPAD_ScanPads();
	u32 pressed = WPAD_ButtonsDown(0);
	u32 held = WPAD_ButtonsHeld(0);

	float inputX = 0.0f;

	if (held & WPAD_BUTTON_LEFT ) { inputX -= 1.0f; }
	if (held & WPAD_BUTTON_RIGHT) { inputX += 1.0f; }

	if (pressed & WPAD_BUTTON_A ) {
		if ( pl.onground ) { pl.velocity.y = JUMPSPEED; }
	}

	pl.velocity.x += inputX * ACCEL * deltaTime;

	if (p.onground && inputX == 0.0f) {
		applyFriction(pl.velocity.x, FRICTION * deltaTime);
	}
}

bool Game::isColliding(const Player& pl, const Block& b) {
	return pl.left()   < b.right()  &&
		   pl.right()  > b.left()   &&
		   pl.top()    < b.bottom() &&
		   pl.bottom() > b.top();
}

void Game::resolveCollision(Player& pl, const Block& b) {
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
