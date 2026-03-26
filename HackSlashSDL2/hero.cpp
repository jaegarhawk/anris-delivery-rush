#include "hero.h"

const string Hero::HERO_ANIM_UP = "up";
const string Hero::HERO_ANIM_DOWN = "down";
const string Hero::HERO_ANIM_LEFT = "left";
const string Hero::HERO_ANIM_RIGHT = "right";

const string Hero::HERO_ANIM_IDLE_UP = "idleUp";
const string Hero::HERO_ANIM_IDLE_DOWN = "idleDown";
const string Hero::HERO_ANIM_IDLE_LEFT = "idleLeft";
const string Hero::HERO_ANIM_IDLE_RIGHT = "idleRight";

const string Hero::HERO_ANIM_PUNCH_UP = "punchUp";
const string Hero::HERO_ANIM_PUNCH_DOWN = "punchDown";
const string Hero::HERO_ANIM_PUNCH_LEFT = "punchLeft";
const string Hero::HERO_ANIM_PUNCH_RIGHT = "punchRight";

const string Hero::HERO_ANIM_SLASH_UP = "slashUp";
const string Hero::HERO_ANIM_SLASH_DOWN = "slashDown";
const string Hero::HERO_ANIM_SLASH_LEFT = "slashLeft";
const string Hero::HERO_ANIM_SLASH_RIGHT = "slashRight";


const string Hero::HERO_ANIM_DASH_UP = "dashUp";
const string Hero::HERO_ANIM_DASH_DOWN = "dashDown";
const string Hero::HERO_ANIM_DASH_LEFT = "dashLeft";
const string Hero::HERO_ANIM_DASH_RIGHT = "dashRight";

const string Hero::HERO_ANIM_DIE = "die";

const int Hero::HERO_STATE_IDLE = 0;
const int Hero::HERO_STATE_MOVE = 1;
const int Hero::HERO_STATE_PUNCH = 2;
const int Hero::HERO_STATE_SLASH = 3;
const int Hero::HERO_STATE_DASH = 4;
const int Hero::HERO_STATE_DEAD = 5;

Hero::Hero(AnimationSet* animSet)
{
	SetAnimSet(animSet);
	SetType("hero");

	// Setup default hero values
	SetX(Globals::ScreenWidth / 2);
	SetY(Globals::ScreenHeight / 2);
	SetMoveSpeed(0.0f);
	SetMoveSpeedMax(60.f);
	health = healthMax = 20;
	damage = 0;
	SetCollisionBoxWidth(20);
	SetCollisionBoxHeight(42);
	SetCollisionBoxYOffset(-46);

	SetDirection(DIR_DOWN);

	ChangeAnimation(HERO_STATE_IDLE, true);

	UpdateCollisionBox();
}
void Hero::Update() {
	// check if dead
	if (health < 1 && GetState() != HERO_STATE_DEAD)
	{
		ChangeAnimation(HERO_STATE_DEAD, true);
		SetMoving(false);
		Die();
	}

	UpdateCollisionBox();
	UpdateMovement();
	UpdateCollisions();


	UpdateHitbox();
	ProcessDamage();

	UpdateAnimation();
	UpdateInvincibleTimer();
}

void Hero::Slash()
{
	if (health > 0 && (GetState() == HERO_STATE_MOVE || GetState() == HERO_STATE_IDLE))
	{
		SetMoving(false);
		SetFrameTimer(0);
		ChangeAnimation(HERO_STATE_SLASH, true);
		SoundManager::soundManager.PlaySound("swing");
	}
}

void Hero::Punch()
{
	if (health > 0 && (GetState() == HERO_STATE_MOVE || GetState() == HERO_STATE_IDLE))
	{
		SetMoving(false);
		SetFrameTimer(0);
		ChangeAnimation(HERO_STATE_PUNCH, true);
		SoundManager::soundManager.PlaySound("swing");
	}
}

void Hero::Dash()
{
	if (health > 0 && (GetState() == HERO_STATE_MOVE || GetState() == HERO_STATE_IDLE))
	{
		SetMoving(false);
		SetFrameTimer(0);

		// push the hero in the desired direction 
		SetSlideAngle(GetMoveAngle());
		SetSlideAmount(300.0f);
		invincibleTimer = 0.1f;

		ChangeAnimation(HERO_STATE_DASH, true);
		SoundManager::soundManager.PlaySound("dash");
	}
}

void Hero::Die()
{
	SetMoving(false);
	ChangeAnimation(HERO_STATE_DEAD, true);
}

void Hero::Revive()
{
	health = healthMax;
	ChangeAnimation(HERO_STATE_IDLE, true);
	SetMoving(false);
	SetX(Globals::ScreenWidth / 2);
	SetY(Globals::ScreenHeight / 2);
	SetSlideAmount(0);
}

void Hero::ChangeAnimation(int newState, bool resetFrameToBeginning)
{
	SetState(newState);

	switch (GetState())
	{
	case HERO_STATE_IDLE:
		if (GetDirection() == DIR_DOWN)
			SetCurrentAnim(GetAnimSet()->GetAnimation(HERO_ANIM_IDLE_DOWN));
		else if (GetDirection() == DIR_UP)
			SetCurrentAnim(GetAnimSet()->GetAnimation(HERO_ANIM_IDLE_UP));
		else if (GetDirection() == DIR_LEFT)
			SetCurrentAnim(GetAnimSet()->GetAnimation(HERO_ANIM_IDLE_LEFT)); 
		else if (GetDirection() == DIR_RIGHT)
			SetCurrentAnim(GetAnimSet()->GetAnimation(HERO_ANIM_IDLE_RIGHT));
		break;
	case HERO_STATE_MOVE:
		if (GetDirection() == DIR_DOWN)
			SetCurrentAnim(GetAnimSet()->GetAnimation(HERO_ANIM_DOWN));
		else if (GetDirection() == DIR_UP)
			SetCurrentAnim(GetAnimSet()->GetAnimation(HERO_ANIM_UP));
		else if (GetDirection() == DIR_LEFT)
			SetCurrentAnim(GetAnimSet()->GetAnimation(HERO_ANIM_LEFT)); 
		else if (GetDirection() == DIR_RIGHT)
			SetCurrentAnim(GetAnimSet()->GetAnimation(HERO_ANIM_RIGHT));
		break;
	case HERO_STATE_PUNCH:
		if (GetDirection() == DIR_DOWN)
			SetCurrentAnim(GetAnimSet()->GetAnimation(HERO_ANIM_PUNCH_DOWN));
		else if (GetDirection() == DIR_UP)
			SetCurrentAnim(GetAnimSet()->GetAnimation(HERO_ANIM_PUNCH_UP));
		else if (GetDirection() == DIR_LEFT)
			SetCurrentAnim(GetAnimSet()->GetAnimation(HERO_ANIM_PUNCH_LEFT)); 
		else if (GetDirection() == DIR_RIGHT)
			SetCurrentAnim(GetAnimSet()->GetAnimation(HERO_ANIM_PUNCH_RIGHT));
		break;
	/*
	case HERO_STATE_SLASH:
		if (GetDirection() == DIR_DOWN)
			SetCurrentAnim(GetAnimSet()->GetAnimation(HERO_ANIM_SLASH_DOWN));
		else if (GetDirection() == DIR_UP)
			SetCurrentAnim(GetAnimSet()->GetAnimation(HERO_ANIM_SLASH_UP));
		else if (GetDirection() == DIR_LEFT)
			SetCurrentAnim(GetAnimSet()->GetAnimation(HERO_ANIM_SLASH_LEFT));
		else if (GetDirection() == DIR_RIGHT)
			SetCurrentAnim(GetAnimSet()->GetAnimation(HERO_ANIM_SLASH_RIGHT));
		break;
	case HERO_STATE_DASH:
		if (GetDirection() == DIR_DOWN)
			SetCurrentAnim(GetAnimSet()->GetAnimation(HERO_ANIM_DASH_DOWN));
		else if (GetDirection() == DIR_UP)
			SetCurrentAnim(GetAnimSet()->GetAnimation(HERO_ANIM_DASH_UP));
		else if (GetDirection() == DIR_LEFT)
			SetCurrentAnim(GetAnimSet()->GetAnimation(HERO_ANIM_DASH_LEFT));
		else if (GetDirection() == DIR_RIGHT)
			SetCurrentAnim(GetAnimSet()->GetAnimation(HERO_ANIM_DASH_RIGHT));
		break;
	*/
	case HERO_STATE_DEAD:
		SetCurrentAnim(GetAnimSet()->GetAnimation(HERO_ANIM_DIE));
		break;
	default: // idle as default
		if (GetDirection() == DIR_DOWN)
			SetCurrentAnim(GetAnimSet()->GetAnimation(HERO_ANIM_IDLE_DOWN));
		else if (GetDirection() == DIR_UP)
			SetCurrentAnim(GetAnimSet()->GetAnimation(HERO_ANIM_IDLE_UP));
		else if (GetDirection() == DIR_LEFT)
			SetCurrentAnim(GetAnimSet()->GetAnimation(HERO_ANIM_IDLE_LEFT)); 
		else if (GetDirection() == DIR_RIGHT)
			SetCurrentAnim(GetAnimSet()->GetAnimation(HERO_ANIM_IDLE_RIGHT));
		break;
	}

	if (resetFrameToBeginning)
		SetCurrentFrame(GetCurrentAnim()->GetFrame(0));
	else
		SetCurrentFrame(GetCurrentAnim()->GetFrame(GetCurrentFrame()->frameNumber));


}

void Hero::UpdateAnimation()
{
	if (GetCurrentFrame() == NULL || GetCurrentAnim() == NULL)
		return; // exit early, no need to update animation

	// if state says moving, but we're not, then change state/anim to idle
	if (GetState() == HERO_STATE_MOVE && !GetMoving())
	{
		ChangeAnimation(HERO_STATE_IDLE, true);
	}
	// if should be showing running animation, lets change state properly
	if (GetState() != HERO_STATE_MOVE && GetMoving()) {
		ChangeAnimation(HERO_STATE_MOVE, true);
	}

	SetFrameTimer(GetFrameTimer() + TimeController::timeController.deltaTime);
	// Now to change frames
	if (GetFrameTimer() >= GetCurrentFrame()->duration)
	{
		// if we're at the end of an animation?
		if (GetCurrentFrame()->frameNumber == GetCurrentAnim()->GetEndFrameNumber())
		{
			if (GetState() == HERO_STATE_PUNCH || GetState() == HERO_STATE_SLASH || GetState() == HERO_STATE_DASH)
			{
				// Change back to moving state/anim
				ChangeAnimation(HERO_STATE_MOVE, true);
			}
			else if (GetState() == HERO_STATE_DEAD && health > 0)
			{
				// if dead, but now has more hp, get back up (move state)
				ChangeAnimation(HERO_STATE_MOVE, true);
			}
			else {
				// just reset animation (loops it back around)
				SetCurrentFrame(GetCurrentAnim()->GetNextFrame(GetCurrentFrame()));
			}
		}
		else
		{
			// move onto the next frame in this animation
			SetCurrentFrame(GetCurrentAnim()->GetNextFrame(GetCurrentFrame()));
		}
		SetFrameTimer(0.0f);
	}
}

void Hero::ProcessDamage()
{
	if (GetActive() && health > 0 && invincibleTimer <= 0)
	{
		for (auto entity = Entity::entities.begin(); entity != Entity::entities.end(); entity++)
		{
			if ((*entity)->GetActive() && (*entity)->GetType() == "enemy")
			{
				// we know enemies are characters/living entities, so cast to that
				Character* enemy = (Character*)(*entity);

				if (enemy->damage > 0 && Entity::CheckCollision(*GetCollisionBox(), enemy->hitBox))
				{
					enemy->HitLanded(this); // let attacker know they hit
					health -= enemy->damage;

					// still alive, i guess
					if (health > 0)
					{
						invincibleTimer = 0.3f;
						SoundManager::soundManager.PlaySound("hit");
					}

					SetSlideAngle(Entity::AngleBetweenTwoEntities((*entity), this));
					SetSlideAmount(200); // pushback amount
				}
			}
		}
	}
}