#ifndef PHYSICS_H
#define PHYSICS_H

#include "box.h"

class Physics {
public:
	static void applyFriction(float&,float);
	static bool isColliding(const Box&, const Box&);
	static void resolveCollision(Box&, const Box&);
};

#endif
