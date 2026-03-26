#include "wall.h"

Wall::Wall(AnimationSet* animSet) {
	this->SetAnimSet(animSet);

	// setup
	SetActive(true);
	SetSolid(true);
	SetCollideWithOthers(true);

	SetCollisionBoxWidth(32); // same size as image used
	SetCollisionBoxHeight(32);
	SetCollisionBoxYOffset(-16);

	UpdateCollisionBox();
	ChangeAnimation(0, false);
}

void Wall::Update() {
	UpdateCollisionBox();

	if (GetCurrentFrame() == NULL || GetCurrentAnim() == NULL)
		return;

	SetFrameTimer(GetFrameTimer() + TimeController::timeController.deltaTime);

	if (GetFrameTimer() >= GetCurrentFrame()->duration)
	{
		SetCurrentFrame(GetCurrentAnim()->GetNextFrame(GetCurrentFrame()));
		
		SetFrameTimer(0);
	}
}

void Wall::ChangeAnimation(int newState, bool resetFrameToBeginning) {
	SetCurrentAnim(GetAnimSet()->GetAnimation("wall"));
	SetCurrentFrame(GetCurrentAnim()->GetFrame(0));
}