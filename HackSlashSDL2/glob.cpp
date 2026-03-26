#include "glob.h"
#include "roundking.h"

const string Glob::GLOB_ANIM_UP = "up";
const string Glob::GLOB_ANIM_DOWN = "down";
const string Glob::GLOB_ANIM_LEFT = "left";
const string Glob::GLOB_ANIM_RIGHT = "right";

const string Glob::GLOB_ANIM_IDLE_UP = "idleUp";
const string Glob::GLOB_ANIM_IDLE_DOWN = "idleDown";
const string Glob::GLOB_ANIM_IDLE_LEFT = "idleLeft";
const string Glob::GLOB_ANIM_IDLE_RIGHT = "idleRight";
const string Glob::GLOB_ANIM_ATTACK_UP = "attackUp";
const string Glob::GLOB_ANIM_ATTACK_DOWN = "attackDown";
const string Glob::GLOB_ANIM_ATTACK_LEFT = "attackLeft";
const string Glob::GLOB_ANIM_ATTACK_RIGHT = "attackRight";
const string Glob::GLOB_ANIM_TELEGRAPH_UP = "telegraphUp";
const string Glob::GLOB_ANIM_TELEGRAPH_DOWN = "telegraphDown";
const string Glob::GLOB_ANIM_TELEGRAPH_LEFT = "telegraphLeft";
const string Glob::GLOB_ANIM_TELEGRAPH_RIGHT = "telegraphRight";
const string Glob::GLOB_ANIM_DIE = "die";

const int Glob::GLOB_STATE_IDLE = 0;
const int Glob::GLOB_STATE_MOVE = 1;
const int Glob::GLOB_STATE_ATTACK = 2;
const int Glob::GLOB_STATE_TELEGRAPH = 3;
const int Glob::GLOB_STATE_DEAD = 4;

const int Glob::GLOB_AI_NORMAL = 0;
const int Glob::GLOB_AI_CHASE = 1;

int Glob::globsKilled = 0;

Glob::Glob(AnimationSet* animSet) {
	this->SetAnimSet(animSet);
	SetType("enemy");

	// defaults
	SetX(Globals::ScreenWidth / 2);
	SetY(Globals::ScreenHeight / 2);
	SetMoveSpeed(0.0f);
	SetMoveSpeedMax(20.0f);
	health = healthMax = 10 + (rand() % 20 + 1); //10-30
	damage = 0;
	SetCollisionBoxWidth(18); // collisionBoxW = 18
	SetCollisionBoxHeight(20); // collisionBoxH = 20
	SetColBoxW(GetCollisionBoxWidth()); // collisionBox.w = collisionBoxW
	SetColBoxH(GetCollisionBoxHeight()); // collisionBox.h = collisionBoxH
	SetCollisionBoxYOffset(-14);

	SetDirection(DIR_DOWN);
	ChangeAnimation(GLOB_STATE_IDLE, true);

	UpdateCollisionBox();

}

void Glob::Update() {
	// check if died
	if (health < 1 && GetState() != GLOB_STATE_DEAD) {
		ChangeAnimation(GLOB_STATE_DEAD, true);
		SetMoving(false);
		Die();
	}

	Think();

	UpdateCollisionBox();
	UpdateMovement();
	UpdateCollisions();
	UpdateHitbox();
	ProcessDamage();

	UpdateAnimation();
	UpdateInvincibleTimer();
}

void Glob::Think() {
	if (GetState() == GLOB_STATE_IDLE || GetState() == GLOB_STATE_MOVE) {
		thinkTimer -= TimeController::timeController.deltaTime;
		// time to choose an action
		if (thinkTimer <= 0) {
			// reset the timer
			thinkTimer = rand() % 5; // random number from 0-5 seconds
			int action = rand() % 10; // 0-9

			if (action < 3) { // normal AI
				SetMoving(false);
				aiState = GLOB_AI_NORMAL;
				ChangeAnimation(GLOB_STATE_IDLE, true);
			}
			else { // chase behavior
				FindNearestTarget();

				// found a target and its alive, lets eat it
				if (target != NULL && target->health > 0) {
					float dist = Entity::DistanceBetweenTwoEntities(this, target);
					// if in range, Attack
					if (dist < attackRange) {
						Telegraph(); // telegraph our attack first so players get chance to dodge
						aiState - GLOB_AI_NORMAL;
					}
					else
					{
						// otherwise move towards the player/target
						aiState = GLOB_AI_CHASE;
						SetMoving(true);
						ChangeAnimation(GLOB_STATE_MOVE, GetState() != GLOB_STATE_MOVE);
					}
				}
				else 
				{
					// no targets, go idle, could make this a roaming behavior...
					SetMoving(false);
					aiState = GLOB_AI_NORMAL;
					ChangeAnimation(GLOB_STATE_IDLE, true);
				}
			}
		}
	}
	// if chasing a target, then hunt them
	if (aiState == GLOB_AI_CHASE && health > 0 && GetActive()) {
		// get the angle between me and the target
		SetMoveAngle(Entity::AngleBetweenTwoEntities(this, target));
		// move at that angle
		Move(GetMoveAngle());
	}
}

void Glob::Telegraph() {
	SetMoving(false);
	SetFrameTimer(0.0f);
	ChangeAnimation(GLOB_STATE_TELEGRAPH, true);
}

void Glob::Attack() {
	SetMoving(false);
	SetFrameTimer(0.0f);
	SetSlideAmount(100.0f);
	SetSlideAngle(GetMoveAngle());
	ChangeAnimation(GLOB_STATE_ATTACK, true);
}

void Glob::Die() {
	SetMoving(false);
	SetState(GLOB_STATE_DEAD);
	ChangeAnimation(GetState(), true);
	SoundManager::soundManager.PlaySound("enemyDie");

	// add to our scorecount
	Glob::globsKilled++;
}

void Glob::FindNearestTarget() {
	target = NULL;
	// find closest target
	for (auto entity = Entity::entities.begin(); entity != Entity::entities.end(); entity++) {
		if ((*entity)->GetType() == "hero" && (*entity)->GetActive()) {
			// if hero found first in list, set them as target for now
			if (target == NULL) {
				target = (Character*)(*entity); // if cant cast to Character, throw casting exception
			}
			else
			{
				// otherwise, is this other hero closer than the previous target
				if (Entity::DistanceBetweenTwoEntities(this, (*entity)) < Entity::DistanceBetweenTwoEntities(this, target))
				{
					target = (Character*)(*entity);
				}
			}
		}
	}
}

void Glob::ChangeAnimation(int newState, bool resetFrameToBeginning) {
	SetState(newState);

	switch (GetState())
	{
	case GLOB_STATE_IDLE:
		if (GetDirection() == DIR_DOWN)
			SetCurrentAnim(GetAnimSet()->GetAnimation(GLOB_ANIM_IDLE_DOWN));
		else if (GetDirection() == DIR_UP)
			SetCurrentAnim(GetAnimSet()->GetAnimation(GLOB_ANIM_IDLE_UP));
		else if (GetDirection() == DIR_LEFT)
			SetCurrentAnim(GetAnimSet()->GetAnimation(GLOB_ANIM_IDLE_LEFT));
		else if (GetDirection() == DIR_RIGHT)
			SetCurrentAnim(GetAnimSet()->GetAnimation(GLOB_ANIM_IDLE_RIGHT));
		break;
	case GLOB_STATE_MOVE:
		if (GetDirection() == DIR_DOWN)
			SetCurrentAnim(GetAnimSet()->GetAnimation(GLOB_ANIM_DOWN));
		else if (GetDirection() == DIR_UP)
			SetCurrentAnim(GetAnimSet()->GetAnimation(GLOB_ANIM_UP));
		else if (GetDirection() == DIR_LEFT)
			SetCurrentAnim(GetAnimSet()->GetAnimation(GLOB_ANIM_LEFT));
		else if (GetDirection() == DIR_RIGHT)
			SetCurrentAnim(GetAnimSet()->GetAnimation(GLOB_ANIM_RIGHT));
		break;
	case GLOB_STATE_ATTACK:
		if (GetDirection() == DIR_DOWN)
			SetCurrentAnim(GetAnimSet()->GetAnimation(GLOB_ANIM_ATTACK_DOWN));
		else if (GetDirection() == DIR_UP)
			SetCurrentAnim(GetAnimSet()->GetAnimation(GLOB_ANIM_ATTACK_UP));
		else if (GetDirection() == DIR_LEFT)
			SetCurrentAnim(GetAnimSet()->GetAnimation(GLOB_ANIM_ATTACK_LEFT));
		else if (GetDirection() == DIR_RIGHT)
			SetCurrentAnim(GetAnimSet()->GetAnimation(GLOB_ANIM_ATTACK_RIGHT));
		break;
	case GLOB_STATE_TELEGRAPH:
		if (GetDirection() == DIR_DOWN)
			SetCurrentAnim(GetAnimSet()->GetAnimation(GLOB_ANIM_TELEGRAPH_DOWN));
		else if (GetDirection() == DIR_UP)
			SetCurrentAnim(GetAnimSet()->GetAnimation(GLOB_ANIM_TELEGRAPH_UP));
		else if (GetDirection() == DIR_LEFT)
			SetCurrentAnim(GetAnimSet()->GetAnimation(GLOB_ANIM_TELEGRAPH_LEFT));
		else if (GetDirection() == DIR_RIGHT)
			SetCurrentAnim(GetAnimSet()->GetAnimation(GLOB_ANIM_TELEGRAPH_RIGHT));
		break;
	case GLOB_STATE_DEAD:
		SetCurrentAnim(GetAnimSet()->GetAnimation(GLOB_ANIM_DIE));
		break;
	default: // idle as default
		if (GetDirection() == DIR_DOWN)
			SetCurrentAnim(GetAnimSet()->GetAnimation(GLOB_ANIM_IDLE_DOWN));
		else if (GetDirection() == DIR_UP)
			SetCurrentAnim(GetAnimSet()->GetAnimation(GLOB_ANIM_IDLE_UP));
		else if (GetDirection() == DIR_LEFT)
			SetCurrentAnim(GetAnimSet()->GetAnimation(GLOB_ANIM_IDLE_LEFT));
		else if (GetDirection() == DIR_RIGHT)
			SetCurrentAnim(GetAnimSet()->GetAnimation(GLOB_ANIM_IDLE_RIGHT));
		break;
	}

	if (resetFrameToBeginning)
		SetCurrentFrame(GetCurrentAnim()->GetFrame(0));
	else
		SetCurrentFrame(GetCurrentAnim()->GetFrame(GetCurrentFrame()->frameNumber));
}
void Glob::UpdateAnimation() {
	if (GetCurrentFrame() == NULL || GetCurrentAnim() == NULL)
		return;

	// if we're in movestate but not actually going anywhere then
	if (GetState() == GLOB_STATE_MOVE && !GetMoving()) {
		ChangeAnimation(GLOB_STATE_IDLE, true);
	}
	// if we're idle, but we're actually moving, then
	if (GetState() != GLOB_STATE_MOVE && GetMoving()) {
		ChangeAnimation(GLOB_STATE_MOVE, true);
	}

	SetFrameTimer(GetFrameTimer() + TimeController::timeController.deltaTime);
	// time to change frames
	if (GetFrameTimer() >= GetCurrentFrame()->duration) {
		// if at end of the animation
		if (GetCurrentFrame()->frameNumber == GetCurrentAnim()->GetEndFrameNumber()) {
			if (GetState() == GLOB_STATE_TELEGRAPH) {
				// done telegraphing, now attack
				Attack();
			}
			else if (GetState() == GLOB_STATE_ATTACK) {
				ChangeAnimation(GLOB_STATE_MOVE, true);
			}
			else if (GetState() == GLOB_STATE_DEAD) {
				SetFrameTimer(0);
				// if still alive, then change state to moving
				if (health > 0) {
					ChangeAnimation(GLOB_STATE_MOVE, true);
				}
				else {
					SetActive(false);
				}
			}
			else {
				// loop animation
				SetCurrentFrame(GetCurrentAnim()->GetFrame(0));
			}
		}
		else {
			// otherwise go ahead and move onto the next frame
			SetCurrentFrame(GetCurrentAnim()->GetNextFrame(GetCurrentFrame()));
		}
		SetFrameTimer(0);
	}
}
void Glob::ProcessDamage() {
	if (GetActive() && health > 0 && invincibleTimer <= 0) {
		for (auto entity = Entity::entities.begin(); entity != Entity::entities.end(); entity++) {
			if ((*entity)->GetActive() && (*entity)->GetType() == "hero") {
				// reference as Character, so we can access hitBox/damage
				Character* enemy = (Character*)(*entity);
				// if enemy hits me, then
				if (enemy->damage > 0 && Entity::CheckCollision(*GetCollisionBox(), enemy->hitBox)) {
					enemy->HitLanded(this); // let attacker know they hit
					health -= enemy->damage;

					if (health > 0) {
						SoundManager::soundManager.PlaySound("enemyHit");
						invincibleTimer = 0.1;
					}

					// angle from other entity, towards this entity (get thrown backwards)
					SetSlideAngle(Entity::AngleBetweenTwoEntities((*entity), this));
					SetSlideAmount(300); // adjust to change bounciness
				}
			}
		}
	}
}