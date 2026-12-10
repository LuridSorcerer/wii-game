#include "game.h"

#include "placeholder_png.h"

Game::Game() {
	pl_sprite = nullptr;
}

Game::~Game() {
	GRRLIB_FreeTexture(pl_sprite);
}

void Game::init() {
	// initialize devices
	GRRLIB_Init();
	WPAD_Init();

	blocks.push_back( Block(100,400,100,10) );
	blocks.push_back( Block(225,400,100,10) );
	blocks.push_back( Block(400,200,30,300) );
	blocks.push_back( Block(300,300,50, 50) );
	blocks.push_back( Block(300,200,20, 20) );

	timer.update();

	// load player texture
	pl_sprite = GRRLIB_LoadTexture(placeholder_png);
	GRRLIB_InitTileSet(pl_sprite, 64, 64, 0);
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
	Physics::moveWithCollision(p,blocks,timer.getDeltaTime());

	// reset player if they fall off
	if(p.box.top() > SCREEN_HEIGHT) {
		p.respawn();
	}
}

void Game::render() {
	// clear background
	GRRLIB_FillScreen(SOLID_DARKGRAY);
	// draw player
	if (!p.facing) {
		GRRLIB_DrawTile(p.box.location.x-32,p.box.location.y-32,pl_sprite,0,1,1,0xFFFFFFFF,0);
	} else {
		GRRLIB_DrawTile(p.box.location.x+32,p.box.location.y-32,pl_sprite,0,-1,1,0xFFFFFFFF,0);
	}
	// draw each box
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

	if (held & WPAD_BUTTON_LEFT ) { inputX -= 1.0f; pl.facing = true;  }
	if (held & WPAD_BUTTON_RIGHT) { inputX += 1.0f; pl.facing = false; }

	if (pressed & WPAD_BUTTON_A ) {
		if ( pl.onground ) { pl.velocity.y = JUMPSPEED; }
	}

	pl.velocity.x += inputX * ACCEL * deltaTime;

	if (pl.onground && inputX == 0.0f) {
		Physics::applyFriction(pl.velocity.x, FRICTION * deltaTime);
	}
}
