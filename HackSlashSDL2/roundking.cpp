#include "roundking.h"

// animations
const string RoundKing::ROUND_KING_ANIM_IDLE = "idle";
const string RoundKing::ROUND_KING_ANIM_CHARGE = "charge";
const string RoundKing::ROUND_KING_ANIM_SHOOT = "shoot";
const string RoundKing::ROUND_KING_ANIM_SLAM = "slam";
const string RoundKing::ROUND_KING_ANIM_JUMP_TELEGRAPH = "jumpTelegraph";
const string RoundKing::ROUND_KING_ANIM_JUMP = "jump";
const string RoundKing::ROUND_KING_ANIM_DIE = "die";

// states
const int RoundKing::ROUND_KING_STATE_IDLE = 0;
const int RoundKing::ROUND_KING_STATE_CHARGE = 1;
const int RoundKing::ROUND_KING_STATE_SHOOT = 2;
const int RoundKing::ROUND_KING_STATE_SLAM = 3;
const int RoundKing::ROUND_KING_STATE_JUMP_TELEGRAPH = 4;
const int RoundKing::ROUND_KING_STATE_JUMP = 5;
const int RoundKing::ROUND_KING_STATE_DEAD = 6;

// phases
const int RoundKing::ROUND_KING_PHASE_NORMAL = 0;
const int RoundKing::ROUND_KING_PHASE_DAMAGED = 1;
const int RoundKing::ROUND_KING_PHASE_FRANTIC = 2;

RoundKing::RoundKing(AnimationSet* animSet, AnimationSet* bulletAnimSet){
	this->SetAnimSet(animSet);
	this->bulletAnimSet = bulletAnimSet;

	SetType("enemy");

	SetX(Globals::ScreenWidth / 2);
	SetY(Globals::ScreenHeight / 2);
	SetMoveSpeed(0);
	SetMoveSpeedMax(20);
	health = healthMax = 500;
	damage = 0;
	SetCollisionBoxWidth(50);
	SetCollisionBoxHeight(30);

	SetColBoxW(GetCollisionBoxWidth());
	SetColBoxH(GetCollisionBoxHeight());

	SetCollisionBoxYOffset(-14);

	ChangeAnimation(ROUND_KING_STATE_IDLE, true);

	UpdateCollisionBox();

}

void RoundKing::Update() {
	// check if dead
	if (health < 1 && GetState() != ROUND_KING_STATE_DEAD) {
		ChangeAnimation(ROUND_KING_STATE_DEAD, true);
		SetMoving(false);
		Die();
	}

	Think();

	UpdateShoot();

	UpdateCollisionBox();

	UpdateMovement();

	UpdateCollisions();

	UpdateHitbox();
	
	ProcessDamage();

	UpdateAnimation();

	UpdateInvincibleTimer();
}

void RoundKing::UpdateShoot() {
	// update shooting stuff
	if (GetState() == ROUND_KING_STATE_SHOOT) {
		shootTimer -= TimeController::timeController.deltaTime;
		shootInterval -= TimeController::timeController.deltaTime;

		// if shooting time is over, stop shooting
		if (shootTimer <= 0)
		{
			ChangeAnimation(ROUND_KING_STATE_IDLE, true);
		}
		else if (shootInterval <= 0) // otherwise if still shooting and time to fire again
		{
			shootInterval = 0.5;
			Bullet* bullet = new Bullet(bulletAnimSet, GetX(), GetY());
			SoundManager::soundManager.PlaySound("shoot");
			bullet->SetMoveAngle(GetMoveAngle());
			Entity::entities.push_back(bullet);
		}
	}
}
void RoundKing::Think() {
	// find hero
	FindNearestTarget();

	// if there's a targetable hero, contunue
	if (target != NULL) {
		// only tick down think timer if in idle state
		if (GetState() == ROUND_KING_STATE_IDLE)
			thinkTimer -= TimeController::timeController.deltaTime;

		// keep setting angle to point towards target
		SetMoveAngle(Entity::AngleBetweenTwoEntities(this, target));

		// check which phase we're in
		if (health > 250)
			aiState = ROUND_KING_PHASE_NORMAL;
		else if (health > 100)
			aiState = ROUND_KING_PHASE_DAMAGED;
		else
			aiState = ROUND_KING_PHASE_FRANTIC;

		// if thinkTimer is up, work out what to do next
		if (thinkTimer <= 0 && GetState() == ROUND_KING_STATE_IDLE) {
			// reset animations, we're about to do something new
			SetFrameTimer(0);

			// in normal phase do
			if (aiState == ROUND_KING_PHASE_NORMAL) {
				// reset timer
				thinkTimer = 2;

				// randomly select either slam or charge
				int action = getRandomNumber(4);
				if (action % 2 == 0) {
					Slam();
				}
				else
				{
					Charge();
				}
			}
			else if (aiState == ROUND_KING_PHASE_DAMAGED) // damaged phase
			{
				// reset timer
				thinkTimer = 1.5;

				// randomly select either slam, charge, or jump
				int action = getRandomNumber(6);
				if (action < 2)
					Slam();
				else if (action < 4)
					Charge();
				else
					JumpTelegraph();
			}
			else // assuming we're in frantic phase
			{
				// reset timer
				thinkTimer = 1;

				int action = getRandomNumber(4);
				if (action % 2 == 0)
					JumpTelegraph();
				else
					Charge();
			}
		}
	}
	else
	{
		// if targeting no one
		SetMoving(false);
		ChangeAnimation(ROUND_KING_STATE_IDLE, (GetState() != ROUND_KING_STATE_IDLE));
	}
}

void RoundKing::FindNearestTarget() {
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

void RoundKing::Charge() {
	SetMoving(false);
	SoundManager::soundManager.PlaySound("laugh");
	ChangeAnimation(ROUND_KING_STATE_CHARGE, true);
}
void RoundKing::Shoot() {
	SetMoving(false);

	// 5 seconds of shooting at the player
	shootTimer = 5;
	// take first shot immediately
	shootInterval = 0;
	// if damaged, have a shorter shooting time
	if (aiState != ROUND_KING_PHASE_NORMAL) {
		shootTimer = 3;
	}

	ChangeAnimation(ROUND_KING_STATE_SHOOT, true);
}
void RoundKing::Slam() {
	SetMoving(false);
	ChangeAnimation(ROUND_KING_STATE_SLAM, true);
}
void RoundKing::JumpTelegraph() {
	SetMoving(false);
	SetFrameTimer(0);
	ChangeAnimation(ROUND_KING_STATE_JUMP_TELEGRAPH, true);
}
void RoundKing::Jump() {
	SetMoving(false);
	SetFrameTimer(0);
	SetSlideAmount(100);
	SetSlideAngle(GetMoveAngle());
	ChangeAnimation(ROUND_KING_STATE_JUMP, true);
}
void RoundKing::Die() {
	SetMoving(false);
	ChangeAnimation(ROUND_KING_STATE_DEAD, true);
	SoundManager::soundManager.PlaySound("enemyDie");

	roundKingsKilled++;
}

void RoundKing::ChangeAnimation(int newState, bool resetFrameToBeginning) {
	SetState(newState);

	if (GetState() == ROUND_KING_STATE_IDLE)
		SetCurrentAnim(GetAnimSet()->GetAnimation(ROUND_KING_ANIM_IDLE));
	if (GetState() == ROUND_KING_STATE_CHARGE)
		SetCurrentAnim(GetAnimSet()->GetAnimation(ROUND_KING_ANIM_CHARGE));
	if (GetState() == ROUND_KING_STATE_SHOOT)
		SetCurrentAnim(GetAnimSet()->GetAnimation(ROUND_KING_ANIM_SHOOT));
	if (GetState() == ROUND_KING_STATE_SLAM)
		SetCurrentAnim(GetAnimSet()->GetAnimation(ROUND_KING_ANIM_SLAM));
	if (GetState() == ROUND_KING_STATE_JUMP_TELEGRAPH)
		SetCurrentAnim(GetAnimSet()->GetAnimation(ROUND_KING_ANIM_JUMP_TELEGRAPH));
	if (GetState() == ROUND_KING_STATE_JUMP)
		SetCurrentAnim(GetAnimSet()->GetAnimation(ROUND_KING_ANIM_JUMP));
	if (GetState() == ROUND_KING_STATE_DEAD)
		SetCurrentAnim(GetAnimSet()->GetAnimation(ROUND_KING_ANIM_DIE));

	if (resetFrameToBeginning)
		SetCurrentFrame(GetCurrentAnim()->GetFrame(0));
}
void RoundKing::UpdateAnimation() {
	if (GetCurrentFrame() == NULL || GetCurrentAnim() == NULL)
		return;

	SetFrameTimer(GetFrameTimer() + TimeController::timeController.deltaTime);
	// if frameTimer greater than frame duratio
	if (GetFrameTimer() >= GetCurrentFrame()->duration)
	{
		// if at the end of the animation
		if (GetCurrentFrame()->frameNumber == GetCurrentAnim()->GetEndFrameNumber()) {
			if (GetState() == ROUND_KING_STATE_CHARGE)
				Shoot();
			else if (GetState() == ROUND_KING_STATE_JUMP_TELEGRAPH)
				Jump();
			else if (GetState() == ROUND_KING_STATE_SLAM || GetState() == ROUND_KING_STATE_JUMP)
				ChangeAnimation(ROUND_KING_STATE_IDLE, true);
			else if (GetState() == ROUND_KING_STATE_DEAD) {
				SetFrameTimer(0);
				// if somehow alive again
				if (health > 0)
					ChangeAnimation(ROUND_KING_STATE_IDLE, true);
				else
					SetActive(false);  // get rid of him
			}
		}
		else // not at end of animation, so move to next frame as normal
		{
			SetCurrentFrame(GetCurrentAnim()->GetNextFrame(GetCurrentFrame()));

			// if the new frame is dealing damage, we might want to make sounds
			GroupNumber* damages = (GroupNumber*)GroupBuilder::findGroupByName("damage", GetCurrentFrame()->frameData);

			// if does damage
			if (damages != NULL && damages->numberOfDataInGroup() > 0)
			{
				// and if its slam state
				if (GetState() == ROUND_KING_STATE_SLAM) {
					SoundManager::soundManager.PlaySound("smash");
				}
			}
		}
		SetFrameTimer(0);
	}
}
void RoundKing::ProcessDamage() {
	// can i get hit?
	if (GetActive() && health > 0 && invincibleTimer <= 0) {
		for (auto entity = Entity::entities.begin(); entity != Entity::entities.end(); entity++) {
			if ((*entity)->RemoveInactiveEntitiesFromList && (*entity)->GetType() == "hero")
			{
				Character* enemy = (Character*)(*entity);

				// if enemy is hitting me
				if (enemy->damage > 0 && Entity::CheckCollision(*GetCollisionBox(), enemy->hitBox)) {
					enemy->HitLanded(this);
					health -= enemy->damage;

					if (health > 0) {
						SoundManager::soundManager.PlaySound("enemyHit");
						invincibleTimer = 0.1;
					}
				}
			}
		}
	}
}

int RoundKing::roundKingsKilled = 0;