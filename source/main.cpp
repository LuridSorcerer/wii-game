#include "game.h"

int main(int argc, char **argv) {

	Game g;
	g.init();

	// game loop
	while(SYS_MainLoop()) {
		g.update();
		g.render();
	}

	WPAD_Shutdown();
	GRRLIB_Exit();

	return 0;
}
