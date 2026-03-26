#include "character.h"

void Character::UpdateHitbox()
{
	// assuming damage is 0 for now
	damage = 0;
	
	GroupBox* hitBoxes = (GroupBox*)GroupBuilder::findGroupByName("hitBox", GetCurrentFrame()->frameData);
	if (hitBoxes != NULL && !hitBoxes->data.empty())
	{
		// update hitbox
		SDL_Rect hb = hitBoxes->data.front();
		hitBox.x = GetX() - GetCurrentFrame()->offset.x + hb.x;
		hitBox.y = GetY() - GetCurrentFrame()->offset.y + hb.y;
		hitBox.w = hb.w;
		hitBox.h = hb.h;

		// update damage
		GroupNumber* damages = (GroupNumber*)GroupBuilder::findGroupByName("damage", GetCurrentFrame()->frameData);
		if (damages != NULL && damages->numberOfDataInGroup() > 0)
		{
			damage = damages->data.front();
		}
	}
}

void Character::UpdateInvincibleTimer()
{
	if (invincibleTimer > 0)
	{
		invincibleTimer -= TimeController::timeController.deltaTime;
	}
}

void Character::Draw()
{
	// override if wanted
	if (GetCurrentFrame() != NULL && GetActive())
	{
		if (invincibleTimer > 0 && GetAnimSet()->whiteSpriteSheet != NULL)
			GetCurrentFrame()->Draw(GetAnimSet()->whiteSpriteSheet, GetX() - Globals::camera.x, GetY() - Globals::camera.y);
		else
			GetCurrentFrame()->Draw(GetAnimSet()->spriteSheet, GetX() - Globals::camera.x, GetY() - Globals::camera.y);
	}
	// Draw collision box
	if (IsSolid() && Globals::bDebugMode)
	{
		// sets the current drawing color (doesnt affect textures)
		SDL_SetRenderDrawColor(Globals::renderer, 0, 0, 255, SDL_ALPHA_OPAQUE);
		SDL_RenderDrawRect(Globals::renderer, GetLastCollisionBox());

		SDL_SetRenderDrawColor(Globals::renderer, 255, 0, 0, SDL_ALPHA_OPAQUE);
		SDL_RenderDrawRect(Globals::renderer, GetCollisionBox());

		SDL_SetRenderDrawColor(Globals::renderer, 255, 0, 255, SDL_ALPHA_OPAQUE);
		SDL_RenderDrawRect(Globals::renderer, &hitBox);
	}
}

