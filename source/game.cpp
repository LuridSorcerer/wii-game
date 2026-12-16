#include <cmath>

#include "game.h"
#include "placeholder_png.h"

Game::Game() {
	pl_sprite = nullptr;
	// initialize devices
	GRRLIB_Init();
	WPAD_Init();
}

Game::~Game() {
	// free textures
	if(pl_sprite) {GRRLIB_FreeTexture(pl_sprite); pl_sprite = nullptr;}
	// shut down devices
	WPAD_Shutdown();
	GRRLIB_Exit();
}

void Game::init() {
	blocks.push_back( Block(100,400,100,10) );
	blocks.push_back( Block(225,400,100,10) );
	blocks.push_back( Block(400,200,30,300) );
	blocks.push_back( Block(300,300,50, 50) );
	blocks.push_back( Block(300,200,20, 20) );

	timer.update();

	// load player texture
	pl_sprite = GRRLIB_LoadTexture(placeholder_png);
	GRRLIB_InitTileSet(pl_sprite, PSPRITE_W, PSPRITE_H, 0);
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
	u32 tile = 0;
	if (p.velocity.x == 0.0f) { /* leave tile = 0 */}
	else if ( ((u32)p.box.location.x/16) % 2 ) { tile = 1; }
	else { tile = 2; }
	if (p.facing == FACING_RIGHT) {
		GRRLIB_DrawTile(
			floorf(p.box.location.x-PSPRITE_W/2),
			floorf(p.box.location.y-PSPRITE_H/2),
			pl_sprite,0,1,1,SOLID_WHITE,tile);
	} else {
		GRRLIB_DrawTile(
			floorf(p.box.location.x+PSPRITE_W/2),
			floorf(p.box.location.y-PSPRITE_H/2),
			pl_sprite,0,-1,1,SOLID_WHITE,tile);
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

	if (held & WPAD_BUTTON_LEFT ) { inputX -= 1.0f; pl.facing = FACING_LEFT;  }
	if (held & WPAD_BUTTON_RIGHT) { inputX += 1.0f; pl.facing = FACING_RIGHT; }

	if (pressed & WPAD_BUTTON_A ) {
		if ( pl.onground ) { pl.velocity.y = JUMPSPEED; }
	}

	pl.velocity.x += inputX * ACCEL * deltaTime;

	if (pl.onground && inputX == 0.0f) {
		Physics::applyFriction(pl.velocity.x, FRICTION * deltaTime);
	}
}
