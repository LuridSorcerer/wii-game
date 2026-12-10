#ifndef PHYSICS_H
#define PHYSICS_H

#include <vector>

#include "player.h"
#include "block.h"
#include "box.h"
#include "constants.h"

class Physics {
private:
	static void resolveCollisionX(Box&, const Box&, float);
	static void resolveCollisionY(Box&, const Box&, float);

public:
	static void applyFriction(float&,float);
	static bool isColliding(const Box&, const Box&);
	static void moveWithCollision(Player&, const std::vector<Block>&, float);
};

#endif
