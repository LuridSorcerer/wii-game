#ifndef GAME_H
#define GAME_H

#include <gccore.h>
#include <wiiuse/wpad.h>
#include <ogc/lwp_watchdog.h>
#include <grrlib.h>
#include <vector>
#include <cmath>

#include "physics.h"
#include "constants.h"
#include "vec2.h"
#include "player.h"
#include "timer.h"
#include "utils.h"
#include "block.h"

class Game {

public:
	Timer timer;
	Player p;
	std::vector<Block> blocks;

	/* Game(void)
	 * Create an instance of the game. */
	Game();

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

	/* renderPlayer(const Player&)
	 * Draw the player character to the screen. */
	void renderPlayer(const Player&);

	/* renderBlock(const Block&)
	 * Draw the requested block on the screen. */
	void renderBlock(const Block&);

	/* applyFriction(float& velocity, float frictionAmount)
	 * Applies the specified amount of friction to the given velocity.
	 * TODO: Change to const reference and return the new amount. */
	void applyFriction(float&,float);

	/* updateControls(Player& player, float deltaTime)
	 * Read the game controller state and apply changes to the player.
	 * TODO: Is it really a good idea to directly edit player state in
	 * this way? */
	void updateControls(Player&,float);

	/* isColliding(const Player&, const Block&)
	 * Check if the given player and block are overlapping. 
	 * Return true if collision is detected, false otherwise. */
	bool isColliding(const Player&, const Block&);

	/* resolveCollision(Player&, const Block&)
	 * Handle collision between the given player and block. Determines
	 * the direction of the smallest overlap and pushes the player out
	 * on that axis. 
	 * TODO: Is it a good idea to directly edit the player state in
	 * this function? Is there a better collision direction algorithm? 
	 * */
	void resolveCollision(Player&, const Block&);
};

#endif
