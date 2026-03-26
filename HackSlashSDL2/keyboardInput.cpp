#include "keyboardInput.h"

KeyboardInput::KeyboardInput()
{
	// hardcoded keyboard buttons
	UP = SDL_SCANCODE_W;
	DOWN = SDL_SCANCODE_S;
	LEFT = SDL_SCANCODE_A;
	RIGHT = SDL_SCANCODE_D;
	SLASH = SDL_SCANCODE_K;
	DASH = SDL_SCANCODE_L;
	PUNCH = SDL_SCANCODE_J;
	// TODO: setup load scancodes from textfile
	// example for casting to sdl_scancode
	//int test = 82;
	//UP = (SDL_Scancode)test;
}

void KeyboardInput::Update(SDL_Event* e)
{
	// button presses
	if (e->type == SDL_KEYDOWN) {
		if (e->key.keysym.scancode == PUNCH) {
			hero->Punch();
		}
		//if (e->key.keysym.scancode == DASH) {
		//	hero->Slash();
		//}
	}

	// button holds
	// check for keys still being held
	const Uint8* keystates = SDL_GetKeyboardState(NULL);
	// if hero not to move or no direction buttons are being held down, then stop moving (slide to a halt)
	if ((hero->GetState() != Hero::HERO_STATE_MOVE && hero->GetState() != Hero::HERO_STATE_IDLE) 
		|| (!keystates[UP] && !keystates[DOWN] && !keystates[LEFT] && !keystates[RIGHT]))
	{
		hero->SetMoving(false);
	}
	else {
		// up
		if (keystates[UP]) {
			// upright
			if (keystates[RIGHT])
				hero->Move(270 + 45);
			else if (keystates[LEFT])
				hero->Move(270 - 45);
			else
				hero->Move(270);
		}
		// down
		if (keystates[DOWN]) {
			// downright
			if (keystates[RIGHT])
				hero->Move(90 - 45);
			else if (keystates[LEFT])
				hero->Move(90 + 45);
			else
				hero->Move(90);
		}
		// left
		if (!keystates[UP] && !keystates[DOWN] && !keystates[RIGHT] && keystates[LEFT])
			hero->Move(180);
		// right
		if (!keystates[UP] && !keystates[DOWN] && keystates[RIGHT] && !keystates[LEFT])
			hero->Move(0);
	}
}