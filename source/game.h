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

	Game();
	void init();
	void update();
	void render();
	void renderPlayer(const Player&);
	void renderBlock(const Block&);
	void applyFriction(float&,float);
	void updateControls(Player&,float);
	bool isColliding(const Player&, const Block&);
	void resolveCollision(Player&, const Block&);
};

#endif
