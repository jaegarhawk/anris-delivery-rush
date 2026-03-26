#ifndef BULLET
#define BULLET

#include <cstdlib>
#include "character.h"
#include "soundManager.h"

class Bullet : public Character {
public:
	static const string BULLET_ANIM_BULLET;

	Bullet(AnimationSet* animSet, int x, int y);
	void Update();
	void Die() {};
	void ChangeAnimation(int newState, bool resetFrameToBeginning);
	void UpdateAnimation();
	void ProcessDamage() { ; }
	void HitLanded(Character* character);
	virtual void CrashOntoSolid();
};

#endif
