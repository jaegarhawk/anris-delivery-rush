#include "animationSet.h"

AnimationSet::~AnimationSet() {
	cleanup(spriteSheet);
	if (whiteSpriteSheet != NULL)
	{
		cleanup(whiteSpriteSheet);
	}
}

Animation* AnimationSet::GetAnimation(string name) {
	for (list<Animation>::iterator animation = animations.begin(); animation != animations.end(); animation++)
	{
		Animation* anim = &(*animation);

		// If we find a match on name, return that animation from the list
		if (name == anim->name)
		{
			return anim;
		}
	}

	return NULL;
}

/* Loads an fdset file, also takes a list of what types of data we can expect to see while loading.
// - If working with an 8bit and we know in that 8bit image what colored pixel in the palette
// - we would prefer to be transparent, then we can say yes to 'colorKeying' (make a color in the palette actually equal full transparency)
// - and then use hte index of that transparentPixel (e.g., if its the third color in the palette, then put in 2 as index starts at 0)
// - if we need an alternative white version of the sprite sheet, then make this last option true (could possibly move this out of the class?) */
void AnimationSet::LoadAnimationSet(string fileName, list<DataGroupType>& groupTypes, bool setColorKey, int transparentPixelIndex, bool createWhiteTexture)
{
	ifstream file;
	string resPath = getResourcePath();
	file.open(resPath + fileName);
	if (file.good())
	{
		getline(file, imageName);
		if (setColorKey)
		{
			SDL_Surface* spriteSurface = loadSurface(resPath + imageName, Globals::renderer);

			// for transparency, we will grab the [transparentPixelIndex] from the surface we just made
			SDL_Color* transparentPixel = &spriteSurface->format->palette->colors[transparentPixelIndex];
			SDL_SetColorKey(spriteSurface, 1, SDL_MapRGB(spriteSurface->format, transparentPixel->r, transparentPixel->g, transparentPixel->b));

			spriteSheet = convertSurfaceToTexture(spriteSurface, Globals::renderer, false);

			if (createWhiteTexture)
			{
				SDL_Surface* whiteSurface = loadSurface(resPath + "allwhite.png", Globals::renderer);
				surfacePaletteSwap(spriteSurface, whiteSurface);
				SDL_SetColorKey(spriteSurface, 1, SDL_MapRGB(spriteSurface->format, transparentPixel->r, transparentPixel->g, transparentPixel->b));
				whiteSpriteSheet = convertSurfaceToTexture(spriteSurface, Globals::renderer, false); //create the texture whilst destroying the surface

				cleanup(whiteSurface);
			}
			else {
				whiteSpriteSheet = NULL;
			}

			cleanup(spriteSurface);
		}
		else {
			spriteSheet = loadTexture(resPath + imageName, Globals::renderer);
		}

		string buffer;
		getline(file, buffer);
		stringstream ss;
		buffer = Globals::clipOffDataHeader(buffer);
		ss << buffer;
		int numberOfAnimations;
		ss >> numberOfAnimations;

		for (int i = 0; i < numberOfAnimations; i++)
		{
			Animation newAnimation;
			newAnimation.LoadAnimation(file, groupTypes);
			animations.push_back(newAnimation);
		}
	}
	file.close();
}
