#include "globals.h"

// math helpers
const float Globals::PI = 3.14159;

// dev helpers
bool Globals::bDebugMode = false;

// sdl related 
int Globals::ScreenWidth = 640, Globals::ScreenHeight = 352, Globals::ScreenScale = 2; // 640x352 is divisible by 32, the tile size for the game's visuals
SDL_Renderer* Globals::renderer = NULL;

const int Globals::TileSize = 32;

string Globals::clipOffDataHeader(string data)
{
	int pos = data.find(":", 0); // returns where we find the ":" in the string, otherwise, return -1
	if (pos != -1) {
		data = data.substr(pos + 1, data.length() - pos + 2);
	}
	return data;

}

SDL_Rect Globals::camera;
