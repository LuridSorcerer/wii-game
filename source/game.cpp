#include "game.h"

Game::Game() { }

void Game::init() {
	// initialize devices
	GRRLIB_Init();
	WPAD_Init();

	blocks.push_back( Block(200,400,300,10) );
	blocks.push_back( Block(400,200,30,300) );
	blocks.push_back( Block(300,300,50, 50) );

	timer.update();
}

void Game::update() {
	// update delta time
	timer.update();

	// read controller state
	updateControls(p, timer.getDeltaTime());

	// apply gravity
	p.box.velocity.y += GRAVITY * timer.getDeltaTime();

	// move player
	p.update(timer.getDeltaTime());

	// check for collision
	for ( auto& b : blocks ) {
		if ( Physics::isColliding(p.box,b.box) ) {
			Physics::resolveCollision(p.box,b.box);
		}
	}

	// reset player if they fall off
	if(p.box.top() > SCREEN_HEIGHT) {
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
	float halfwidth  = p.box.w / 2;
	float halfheight = p.box.h / 2;
	GRRLIB_Rectangle(
		p.box.location.x - halfwidth,
		p.box.location.y - halfheight,
		p.box.w,
		p.box.h,
		SOLID_WHITE,
		true
	);
}

void Game::renderBlock(const Block& b) {
	float halfwidth  = b.box.w / 2;
	float halfheight = b.box.h / 2;
	GRRLIB_Rectangle(
		b.box.location.x - halfwidth,
		b.box.location.y - halfheight,
		b.box.w,
		b.box.h,
		SOLID_RED,
		true
	);
}

void Game::updateControls(Player& pl, float deltaTime) {
	WPAD_ScanPads();
	u32 pressed = WPAD_ButtonsDown(0);
	u32 held = WPAD_ButtonsHeld(0);

	float inputX = 0.0f;

	if (held & WPAD_BUTTON_LEFT ) { inputX -= 1.0f; }
	if (held & WPAD_BUTTON_RIGHT) { inputX += 1.0f; }

	if (pressed & WPAD_BUTTON_A ) {
		if ( pl.box.onground ) { pl.box.velocity.y = JUMPSPEED; }
	}

	pl.box.velocity.x += inputX * ACCEL * deltaTime;

	if (p.box.onground && inputX == 0.0f) {
		Physics::applyFriction(pl.box.velocity.x, FRICTION * deltaTime);
	}
}
