#ifndef GAME_H
#define GAME_H

#include <gccore.h>
#include <wiiuse/wpad.h>
#include <ogc/lwp_watchdog.h>
#include <grrlib.h>
#include <vector>

#include "physics.h"
#include "constants.h"
#include "vec2.h"
#include "player.h"
#include "timer.h"
#include "utils.h"
#include "block.h"

class Game {
private:
	GRRLIB_texImg *pl_sprite;

public:
	Timer timer;
	Player p;
	std::vector<Block> blocks;

	/* Game(void)
	 * Create an instance of the game. */
	Game();

	/* ~Game(void)
	 * Destructor, frees dynamically allocated resources. */
	 ~Game();

	/* init(void)
	 * Initialize the game object. Any required objects and data will be
	 * created and initialized. */
	void init();

	/* update(void)
	 * Update the game state. Controller state is read, the time since
	 * the last update will be measured, then the objects in the game
	 * are updated based on this time delta. */
	void update();

	/* render(void)
	 * Draw the game state to the screen. The player and game objects
	 * are rendered to the display. */
	void render();

	/* renderBox(const Box&, u32 color)
	 * Draw the requested bounding box in the specified color. */
	void renderBox(const Box&, u32);

	/* updateControls(Player& player, float deltaTime)
	 * Read the game controller state and apply changes to the player.
	 * TODO: Is it really a good idea to directly edit player state in
	 * this way? */
	void updateControls(Player&,float);
};

#endif
