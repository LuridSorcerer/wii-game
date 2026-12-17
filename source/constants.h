#ifndef CONSTANTS_H
#define CONSTANTS_H

#include <gctypes.h>

constexpr u32 SCREEN_WIDTH  = 640;
constexpr u32 SCREEN_HEIGHT = 480;

constexpr float ACCEL    = 500.0f;
constexpr float FRICTION = 1000.0f;
constexpr float GRAVITY  = 1000.0f;

constexpr float RUNSPEED  = 200.0f;
constexpr float JUMPSPEED = -500.0f;
constexpr float MAXRISESPEED = -1000.0f;
constexpr float MAXFALLSPEED = 500.0f;

constexpr u32 SOLID_RED      = 0xFF0000FF;
constexpr u32 SOLID_GREEN    = 0x00FF00FF;
constexpr u32 SOLID_BLUE     = 0x0000FFFF;
constexpr u32 SOLID_BLACK    = 0x000000FF;
constexpr u32 SOLID_DARKGRAY = 0x101010FF;
constexpr u32 SOLID_WHITE    = 0xFFFFFFFF;

constexpr u32 PSPRITE_W = 64;
constexpr u32 PSPRITE_H = 64;

constexpr float EPSILON = 0.001f;

constexpr int STRIDE = 16;

#endif
