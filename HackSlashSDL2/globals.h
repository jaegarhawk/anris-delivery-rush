#ifndef GLOBALS
#define GLOBALS

#include <iostream>
#include <SDL.h>
#include "randomNumber.h"

using namespace std;

class Globals {
public:
	// math helpers
	static const float PI;

	// dev helpers
	static bool bDebugMode;

	// sdl related 
	static int ScreenWidth, ScreenHeight, ScreenScale;
	static SDL_Renderer* renderer;

	static const int TileSize;

	// clips off header. e.g. "clip: 50 114 44 49" turns into "50 114 44 49"
	static string clipOffDataHeader(string data);

	// camera
	static SDL_Rect camera;
};

#endif