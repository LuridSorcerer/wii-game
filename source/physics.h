#ifndef PHYSICS_H
#define PHYSICS_H

#include <cmath>

class Player;
class Block;

class Physics {
public:
	static void applyFriction(float&,float);
	static bool isColliding(const Player&, const Block&);
	static void resolveCollision(Player&, const Block&);
};

#endif
