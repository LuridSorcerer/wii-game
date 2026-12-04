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
	renderBox(p.box, SOLID_WHITE);
	for (const auto& b : blocks) {
		renderBox(b.box, SOLID_RED);
	}
	GRRLIB_Render();
}

void Game::renderBox(const Box& b, u32 color) {
	GRRLIB_Rectangle(
		b.left(),
		b.top(),
		b.w,
		b.h,
		color,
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

	if (pl.box.onground && inputX == 0.0f) {
		Physics::applyFriction(pl.box.velocity.x, FRICTION * deltaTime);
	}
}
