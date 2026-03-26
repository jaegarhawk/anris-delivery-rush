#ifndef ENVELOPE
#define ENVELOPE

#include "entity.h"
#include "soundManager.h"

class Game;

class Envelope : public Entity {
public:
	
	Envelope(AnimationSet* animSet, Game* game);
	void Update();
	void ChangeAnimation(int newState, bool resetFrameToBeginning);
	void UpdateCollisions();

	static int envelopesRecovered;

	Game* gameRef; // reference to game to update gametimer
};
#endif
