#ifndef KEYBOARDINPUT
#define KEYBOARDINPUT

#include "hero.h"

class KeyboardInput {
public:
	Hero* hero; // which hero to setup input for

	SDL_Scancode UP, DOWN, LEFT, RIGHT;
	SDL_Scancode SLASH, DASH, PUNCH;

	KeyboardInput();

	void Update(SDL_Event* e);

};


#endif
