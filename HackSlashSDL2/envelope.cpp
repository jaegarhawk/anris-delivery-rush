#include "envelope.h"
#include "soundManager.h"
#include "game.h"


int Envelope::envelopesRecovered = 0;

Envelope::Envelope(AnimationSet* animSet, Game* game)
{
	this->SetAnimSet(animSet);
	SetType("loot");

	SetSolid(false);
	SetCollideWithOthers(true);

	SetCollisionBoxWidth(16);
	SetCollisionBoxHeight(16);
	SetCollisionBoxYOffset(0);

	ChangeAnimation(0, true);

	UpdateCollisionBox();
	

	if (game != nullptr)
	{
		gameRef = game;
	}
}

void Envelope::Update() {
	if (!GetActive()) return;

	UpdateCollisionBox();
	UpdateCollisions();
}

void Envelope::UpdateCollisions()
{
	for (Entity* e : Entity::entities) {
		if (e->GetType() == "hero" && e->GetActive()) {
			if (Entity::CheckCollision(*(this->GetCollisionBox()), *(e->GetCollisionBox()))) {
				// hero collects envelope
				SetActive(false);
				envelopesRecovered++;
				SoundManager::soundManager.PlaySound("pickup");

				if (gameRef) {
					gameRef->gameTimer += 3.0f;
				}

				return;
			}
		}
	}
}

void Envelope::ChangeAnimation(int newState, bool resetFrameToBeginning) {
	SetCurrentAnim(GetAnimSet()->GetAnimation("envelope"));
	SetCurrentFrame(GetCurrentAnim()->GetFrame(0));
}
