#include "bullet.h"


const string Bullet::BULLET_ANIM_BULLET = "bullet";

Bullet::Bullet(AnimationSet* animSet, int x, int y) {
	this->SetAnimSet(animSet);

	SetSolid(false);
	SetCollideWithOthers(true);
	SetDieOnCollide(true);
	SetMoving(true);
	SetType("enemy");

	this->SetX(x);
	this->SetY(y);
	SetMoveSpeed(40);
	SetMoveSpeedMax(40);
	health = healthMax = 1;
	damage = 5;
	SetCollisionBoxWidth(5);
	SetCollisionBoxHeight(5);
	SetColBoxW(GetCollisionBoxWidth());
	SetColBoxH(GetCollisionBoxHeight());
	SetCollisionBoxYOffset(0);

	SetDirection(DIR_DOWN);

	ChangeAnimation(0, true);

	UpdateCollisionBox();

	invincibleTimer = 0;
}
void Bullet::Update() {
	UpdateCollisionBox();

	Move(GetMoveAngle());
	UpdateMovement();

	UpdateCollisions();

	UpdateHitbox();
	ProcessDamage();

	UpdateAnimation();


}

void Bullet::ChangeAnimation(int newState, bool resetFrameToBeginning) {
	SetState(newState);
	SetCurrentAnim(GetAnimSet()->GetAnimation(BULLET_ANIM_BULLET));

	if (resetFrameToBeginning)
		SetCurrentFrame(GetCurrentAnim()->GetFrame(0));
	else
		SetCurrentFrame(GetCurrentAnim()->GetFrame(GetCurrentFrame()->frameNumber));
}
void Bullet::UpdateAnimation() {
	if (GetCurrentFrame() == NULL || GetCurrentAnim() == NULL)
		return;

	// if has frames, update frameTimer and animation
	SetFrameTimer(GetFrameTimer() + TimeController::timeController.deltaTime);

	if (GetFrameTimer() >= GetCurrentFrame()->duration) {
		// if at end of animation, restart it
		if (GetCurrentFrame()->frameNumber == GetCurrentAnim()->GetEndFrameNumber())
			SetCurrentFrame(GetCurrentAnim()->GetFrame(0));
		else
			SetCurrentFrame(GetCurrentAnim()->GetNextFrame(GetCurrentFrame()));

		SetFrameTimer(0);
	}
}

void Bullet::HitLanded(Character* character) {
	// we crashed into an entity and damaged them, time to destroy bullet
	SetActive(false);

	// TODO: create hit effect

}
void Bullet::CrashOntoSolid() {
	// for bullets, when they hit walls, destroy them
	SetActive(false);

	// TODO: create hit effect
}