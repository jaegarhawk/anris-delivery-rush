#ifndef ROUND_KING
#define ROUND_KING

#include <cstdlib>
#include "character.h"
#include "soundManager.h"
#include "bullet.h"

class RoundKing : public Character {
public:
	// animations
	static const string ROUND_KING_ANIM_IDLE;
	static const string ROUND_KING_ANIM_CHARGE;
	static const string ROUND_KING_ANIM_SHOOT;
	static const string ROUND_KING_ANIM_SLAM;
	static const string ROUND_KING_ANIM_JUMP_TELEGRAPH;
	static const string ROUND_KING_ANIM_JUMP;
	static const string ROUND_KING_ANIM_DIE;

	// states
	static const int ROUND_KING_STATE_IDLE;
	static const int ROUND_KING_STATE_CHARGE;
	static const int ROUND_KING_STATE_SHOOT;
	static const int ROUND_KING_STATE_SLAM;
	static const int ROUND_KING_STATE_JUMP_TELEGRAPH;
	static const int ROUND_KING_STATE_JUMP;
	static const int ROUND_KING_STATE_DEAD;

	// phases
	static const int ROUND_KING_PHASE_NORMAL;
	static const int ROUND_KING_PHASE_DAMAGED;
	static const int ROUND_KING_PHASE_FRANTIC;
	
	// when zero, perform new action
	float thinkTimer = 0; 
	// how long to shoot for
	float shootTimer = 0; 
	// how long between bullets
	float shootInterval = 0;
	// who to chase/attack?
	Character* target = NULL;

	// current phase for boss
	int aiState = ROUND_KING_PHASE_NORMAL;

	// reference to bullet animations
	AnimationSet* bulletAnimSet;

	static int roundKingsKilled;

	RoundKing(AnimationSet* animSet, AnimationSet* bulletAnimSet);
	void Update();
	void UpdateShoot();
	void Think();
	void Charge();
	void Shoot();
	void Slam();
	void JumpTelegraph();
	void Jump();
	void Die();
	void ChangeAnimation(int newState, bool resetFrameToBeginning);
	void UpdateAnimation();
	void ProcessDamage();

	void FindNearestTarget();


};
#endif

