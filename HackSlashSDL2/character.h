#ifndef CHARACTER
#define CHARACTER

#include "entity.h"

// abstract class also
class Character : public Entity {
public:
	int health, healthMax;
	int damage = 0;
	SDL_Rect hitBox; // similar to collisionBox, but describes damaging area

	float invincibleTimer = 0; // if > 0, then can't be hurt

	// who to chase
	Character* target;

	virtual void UpdateHitbox();
	virtual void ProcessDamage() = 0; // how we get damaged by other things (up to each class to define)
	virtual void Die() = 0; // abstract, up to other classes to decide how they die
	virtual void UpdateInvincibleTimer();
	virtual void HitLanded(Character* character) { ; }

	void Draw(); // overriding entitites draw
};

#endif
