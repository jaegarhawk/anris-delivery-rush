#include "soundManager.h"


SoundManager::SoundManager()
{
	// leave empty
}

SoundManager::~SoundManager() {
	for (list<soundListing>::iterator sl = sounds.begin(); sl != sounds.end(); sl++) {
		Mix_FreeChunk(sl->sound);
	}
}

void SoundManager::LoadSound(string name, string file) {
	soundListing listing;
	listing.name = name;
	listing.sound = Mix_LoadWAV(file.c_str());

	sounds.push_back(listing);
}

void SoundManager::PlaySound(string name) {
	for (list<soundListing>::iterator sl = sounds.begin(); sl != sounds.end(); sl++) {
		if (sl->name == name) {
			Mix_PlayChannel(-1, sl->sound, 0);
			break;
		}
	}
}

SoundManager SoundManager::soundManager;