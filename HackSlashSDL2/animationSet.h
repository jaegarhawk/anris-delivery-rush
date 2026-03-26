#ifndef ANIMATIONSET
#define ANIMATIONSET

#include "animation.h"

using namespace std;

class AnimationSet {

public:
	string imageName;
	SDL_Texture* spriteSheet; // holds the spritesheet image for all of our animations
	SDL_Texture* whiteSpriteSheet = NULL; // I use this spritesheet to show damage
	list<Animation> animations;

	~AnimationSet(); // properly cleans up any dynamic memory e.g. textures

	Animation* GetAnimation(string name);

	void LoadAnimationSet(string fileName, list<DataGroupType>& groupTypes, bool setColorKey = false, int transparentPixelIndex = 0, bool createWhiteTexture = false);

};

#endif
