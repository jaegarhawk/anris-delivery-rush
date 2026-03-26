#ifndef WALL
#define WALL

#include "entity.h"

class Wall : public Entity {
public :
	Wall(AnimationSet* animSet);
	void Update();
	void ChangeAnimation(int newState, bool resetFrameToBeginning);
	void UpdateCollisions() {
		// dont do anything. walls wont move or get pushed
	}
};


#endif
