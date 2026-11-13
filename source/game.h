#ifndef GAME_H
#define GAME_H

#include <gccore.h>
#include <wiiuse/wpad.h>
#include <ogc/lwp_watchdog.h>
#include <grrlib.h>
#include <vector>
#include <cmath>

#include "vec2.h"
#include "player.h"
#include "timer.h"
#include "utils.h"
#include "block.h"

constexpr u32 SCREEN_WIDTH  = 640;
constexpr u32 SCREEN_HEIGHT = 480;

constexpr u32 SOLID_RED      = 0xFF0000FF;
constexpr u32 SOLID_GREEN    = 0x00FF00FF;
constexpr u32 SOLID_BLUE     = 0x0000FFFF;
constexpr u32 SOLID_BLACK    = 0x000000FF;
constexpr u32 SOLID_DARKGRAY = 0x101010FF;
constexpr u32 SOLID_WHITE    = 0xFFFFFFFF;

constexpr float ACCEL    = 500.0f;
constexpr float FRICTION = 1000.0f;
constexpr float GRAVITY  = 1000.0f;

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
