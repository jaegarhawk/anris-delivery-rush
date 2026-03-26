#include "entity.h"
#include "character.h"

const int Entity::DIR_UP = 0, Entity::DIR_DOWN = 1, Entity::DIR_LEFT = 2, Entity::DIR_RIGHT = 3, Entity::DIR_NONE = -1;

void Entity::Update() { ; } // override me to do whatever

void Entity::Draw() {
	// override if wanted
	if (currentFrame != NULL && active)
	{
		currentFrame->Draw(animSet->spriteSheet, x - Globals::camera.x, y - Globals::camera.y);
	}
	// Draw collision box
	if (bIsSolid && Globals::bDebugMode)
	{
		// sets the current drawing color (doesnt affect textures)
		SDL_SetRenderDrawColor(Globals::renderer, 255, 0, 0, SDL_ALPHA_OPAQUE);
		SDL_RenderDrawRect(Globals::renderer, &collisionBox);
	}
}

void Entity::Move(float angle)
{
	moving = true;
	moveSpeed = moveSpeedMax;
	this->angle = angle;

	int newDirection = AngleToDirection(angle);
	// if direction changed, update current animation
	if (direction != newDirection)
	{
		direction = newDirection;
		ChangeAnimation(state, false);
	}
}

void Entity::UpdateMovement() {
	UpdateCollisionBox();
	//store collisiobox before we move
	lastCollisionBox = collisionBox;

	//reset total moves
	totalXMove = 0;
	totalYMove = 0;

	if (moveSpeed > 0) {
		//works out move distance using speed, dt(time since last loop) and multiplies by lerp
		float moveDist = moveSpeed * (TimeController::timeController.deltaTime) * moveLerp;
		if (moveDist > 0)
		{
			//xmove = distance * cos(angle in radians)
			float xMove = moveDist * (cos(angle * Globals::PI / 180));
			//ymove = distance * sin(angle in radians)
			float yMove = moveDist * (sin(angle * Globals::PI / 180));

			x += xMove;
			y += yMove;

			totalXMove = xMove;
			totalYMove = yMove;

			if (!moving)
				moveSpeed -= moveDist;
		}
	}
	//sliding around!
	if (slideAmount > 0) {
		float slideDist = slideAmount * TimeController::timeController.deltaTime * moveLerp;
		if (slideDist > 0) {
			float xMove = slideDist * (cos(slideAngle * Globals::PI / 180));
			float yMove = slideDist * (sin(slideAngle * Globals::PI / 180));

			x += xMove;
			y += yMove;

			totalXMove += xMove;
			totalYMove += yMove;
			slideAmount -= slideDist;
		}
		else
		{
			slideAmount = 0;
		}
	}
	//now that we've moved, move the collisionBox up to where we are now
	UpdateCollisionBox();
	//to help with collision checking, union collisionBox with lastCollisionBox
	SDL_UnionRect(&collisionBox, &lastCollisionBox, &collisionBox);
}

void Entity::UpdateCollisionBox() 
{
	collisionBox.x = x - collisionBox.w / 2;
	collisionBox.y = y + collisionBoxYOffset;
	collisionBox.w = collisionBoxW;
	collisionBox.h = collisionBoxH;
}

void Entity::UpdateCollisions() {
	if (active && collideWithOthers && (moveSpeed > 0 || slideAmount > 0)) {
		//list of potential collisions
		list<Entity*> collisions;

		//BROAD PHASE
		//list<Entity*>::iterator entity = ...
		for (auto entity = Entity::entities.begin(); entity != Entity::entities.end(); entity++) {
			//if we collide with this entity with our currently unioned collisionbox, add to the list
			if ((*entity)->active
				//&& (*entity)->type != this->type //add this line back in if things of same type can walk through each other
				&& (*entity)->bIsSolid
				&& Entity::CheckCollision(collisionBox, (*entity)->collisionBox)) {

				//add it to the list
				collisions.push_back(*entity);

			}
		}
		//if we have a list of potential entities we may hit, then lets check them properly to do collision resolution
		if (collisions.size() > 0) {
			UpdateCollisionBox();

			float collisionTime = 1; //1 means no collisions, anything less, e.g 0.234, means we collided part of the way of our movement
			float normalX, normalY; //to help work out which side we crash into stuff

			//our collisionBox before we tried to move
			SDL_Rect startingCollisionBox = lastCollisionBox;

			//loop through the entities that are in our short list from broadphase
			for (auto entity = collisions.begin(); entity != collisions.end(); entity++) {
				//temporary variables for normal x and y and also temp collisionTime
				float tmpNormalX, tmpNormalY;
				float tmpCollisionTime = SweptAABB(startingCollisionBox, totalXMove, totalYMove, (*entity)->collisionBox, tmpNormalX, tmpNormalY);

				//if this tmpCollisionTime is less then last collisionTime, use it instead
				if (tmpCollisionTime < collisionTime) {
					collisionTime = tmpCollisionTime;
					normalX = tmpNormalX;
					normalY = tmpNormalY;
				}
			}
			//if there was a collision, lets slide off of it
			if (collisionTime < 1.0f) {
				//if we die on solids, run the crash function
				if (dieOnCollide)
				{
					CrashOntoSolid();
				}

				//Move our collisionBox position up to where we collided
				startingCollisionBox.x += totalXMove * collisionTime;
				startingCollisionBox.y += totalYMove * collisionTime;

				//how much move time was remaining
				float remainingTime = 1.0f - collisionTime;
				//update entities x and y to where we bumped into other entity
				x = startingCollisionBox.x + startingCollisionBox.w / 2;
				y = startingCollisionBox.y - collisionBoxYOffset;
				//COLLISION RESPONSE: SLIDE
				//work out dotProduct using remainingTime
				float dotProd = (totalXMove * normalY + totalYMove * normalX) * remainingTime;
				totalXMove = dotProd * normalY;
				totalYMove = dotProd * normalX;
				x += totalXMove;
				y += totalYMove;
				//store collisionBox at this point
				lastCollisionBox = startingCollisionBox;
				//update our entities main collisionBox
				UpdateCollisionBox();

				//BECAUSE OUR SLIDING MAY HAVE BUMPED INTO OTHER OBJECTS, BETTER RUN THE FUNCTION AGAIN
				UpdateCollisions();

			}
		}
	}
}

#pragma region Helper Functions

// Helper Functions

// No longer using
float Entity::MultiSampleAABB()
{
	/*
			// AABB multisample check for collision from where we started, to where we're planning to go

			// first find the sample distance we should travel between checks
			float boxTravelSize = 0;
			if (collisionBox.w < collisionBox.h)
				boxTravelSize = collisionBox.w / 4;
			else
				boxTravelSize = collisionBox.h / 4;

			// use sample box to check for collisions from start to end points, moving at boxTravelSize each sample
			SDL_Rect sampleBox = lastCollisionBox;
			float collisionMoveX = sampleBox.x, collisionMoveY = sampleBox.y;

			float movementAngle = Entity::AngleBetweenTwoRects(lastCollisionBox, collisionBox);

			bool foundCollision = false;
			while (!foundCollision) {
				// check samplebox for collisions at its current location
				SDL_Rect intersection;
				for (auto entity = collisions.begin(); entity != collisions.end(); entity++)
				{
					if (SDL_IntersectRect(&sampleBox, &(*entity)->collisionBox, &intersection))
					{
						foundCollision = true;
						moveSpeed = 0;
						moving = false;
						slideAngle = AngleBetweenTwoEntities((*entity), this);

						// currently intersecting an entity, do another collision resolution
						if (intersection.w < intersection.h)
						{
							if ((lastCollisionBox.x + (lastCollisionBox.w / 2)) < ((*entity)->collisionBox.x + (*entity)->collisionBox.w / 2))
							{
								sampleBox.x -= intersection.w; // started on left, move left out of collision
							}
							else
							{
								sampleBox.x += intersection.w; // otherwise, start on right
							}
						}
						else {
							if ((lastCollisionBox.y + (lastCollisionBox.h / 2)) < ((*entity)->collisionBox.y + (*entity)->collisionBox.h / 2))
							{
								sampleBox.y -= intersection.h; // started above, move up out of collision
							}
							else
							{
								sampleBox.y += intersection.h; // otherwise, started below
							}
						}
					}
				}
				// if collisions found or samplebox is at same location as collisionBox, exit loop
				if (foundCollision || (sampleBox.x == collisionBox.x && sampleBox.y == collisionBox.y))
				{
					break;
				}
				// move samplebox up to check the next spot

				if (DistanceBetweenTwoRects(sampleBox, collisionBox) > boxTravelSize)
				{
					SetMoveAngle(Entity::AngleBetweenTwoRects(sampleBox, collisionBox));
					float xMove = boxTravelSize * (cos(movementAngle * Globals::PI / 180));
					float yMove = boxTravelSize * (sin(movementAngle * Globals::PI / 180));

					// Fix for float values below 1 e.g. 0.71 being truncated to sampleBox.x as thats an int
					collisionMoveX += xMove;
					collisionMoveY += yMove;
					sampleBox.x = collisionMoveX;
					sampleBox.y = collisionMoveY;
				}
				else
				{
					sampleBox = collisionBox;
				}
			}

			if (foundCollision)
			{
				// move our entity to where the sampleBox ended up
				slideAmount = slideAmount / 2;
				x = sampleBox.x + (sampleBox.w / 2);
				y = sampleBox.y - collisionBoxYOffset;
			}

			UpdateCollisionBox(); */

	return 1.0f;
}


// return type: gives 0-1 depending on where collision is. 1 means, no collisions, 0 means collide immediately and 0.5 is half way etc
// params: movingBox is entity being checked
//		   xv and xy are the velocities our moving box is moving at
//		   otherbox is some other entities collision box we may collide with
//         normalX and normalY let us know which side of otherBox we collided with. These are pass by reference
float Entity::SweptAABB(SDL_Rect movingBox, float vx, float vy, SDL_Rect otherBox, float& normalX, float& normalY)
{
	float xInvEntry, yInvEntry;
	float xInvExit, yInvExit;

	// find the distance between the objects on the near and far sides or both x and y
	if (vx > 0.0f) {
		xInvEntry = otherBox.x - (movingBox.x + movingBox.w);
		xInvExit = (otherBox.x + otherBox.w) - movingBox.x;
	}
	else 
	{
		xInvEntry = (otherBox.x + otherBox.w) - movingBox.x;
		xInvExit = otherBox.x - (movingBox.x + movingBox.w);
	}

	if (vy > 0.0f) {
		yInvEntry = otherBox.y - (movingBox.y + movingBox.h);
		yInvExit = (otherBox.y + otherBox.h) - movingBox.y;
	}
	else 
	{
		yInvEntry = (otherBox.y + otherBox.h) - movingBox.y;
		yInvExit = otherBox.y - (movingBox.y + movingBox.h);
	}

	// find time of collision and time of leaving for each axis (if statement is to prevent dividing by zero)
	float xEntry, yEntry;
	float xExit, yExit;

	if (vx == 0.0f) {
		xEntry = -std::numeric_limits<float>::infinity();
		xExit = std::numeric_limits<float>::infinity();
	}
	else
	{
		xEntry = xInvEntry / vx;
		xExit = xInvExit / vx;
	}

	if (vy == 0.0f) {
		yEntry = -std::numeric_limits<float>::infinity();
		yExit = std::numeric_limits<float>::infinity();
	}
	else
	{
		yEntry = yInvEntry / vy;
		yExit = yInvExit / vy;
	}

	// find the earliest/latest times of collision
	float entryTime = std::max(xEntry, yEntry);
	float exitTime = std::min(xExit, yExit);

	// if there was NO collision
	if (entryTime > exitTime || xEntry < 0.0f && yEntry < 0.0f || xEntry > 1.0f || yEntry > 1.0f) {
		normalX = 0.0f; // no x normal
		normalY = 0.0f; // no y normal
		return 1.0f; // 1 means moved full distance, no collisions
	}
	else // there was a collision
	{
		// figure out which sides/normals of the otherBox we collided with
		if (xEntry > yEntry) {
			// assume we hit otherbox on the x axis
			if (xInvEntry < 0.0f) {
				normalX = 1; // hit right hand side
				normalY = 0; // didnt hit top or bottom of otherBox
			}
			else
			{
				normalX = -1; // hit left hand side
				normalY = 0; // didnt hit top or bottom of otherBox
			}
		}
		else {
			// assume we hit otherbox on y axis
			if (yInvEntry < 0.0f) {
				normalX = 0;
				normalY = 1;
			}
			else {
				normalX = 0;
				normalY = -1;
			}
		}

		// return the time of collision (0-1 e.g 0.234234)
		return entryTime;
	}
}

float Entity::DistanceBetweenTwoRects(SDL_Rect& r1, SDL_Rect& r2)
{
	SDL_Point e1, e2;
	e1.x = r1.x + r1.w / 2;
	e1.y = r1.y + r1.h / 2;

	e2.x = r2.x + r2.w / 2;
	e2.y = r2.y + r2.h / 2;

	float d = abs(sqrt((e2.x - e1.x, 2) + pow(e2.y - e1.y, 2)));
	return d;
}

float Entity::DistanceBetweenTwoEntities(Entity* e1, Entity* e2) 
{
	float d = abs(sqrt((e2->x - e1->x, 2) + pow(e2->y - e1->y, 2)));
	return d;
}

float Entity::DistanceBetweenTwoPoints(float cx1, float cy1, float cx2, float cy2)
{
	float d = abs(sqrt(pow(cx2 - cx1, 2) + pow(cy2 - cy1, 2) ) );
	return d;
}

float Entity::AngleBetweenTwoEntities(Entity* e1, Entity* e2)
{
	float dx, dy;
	float x1 = e1->x, y1 = e1->y, x2 = e2->x, y2 = e2->y;

	dx = x2 - x1;
	dy = y2 - y1;

	return atan2(dy, dx) * 180 / Globals::PI;
}

bool Entity::CheckCollision(SDL_Rect cbox1, SDL_Rect cbox2)
{
	SDL_Rect intersection;
	if (SDL_IntersectRect(&cbox1, &cbox2, &intersection))
	{
		return true;
	}

	// if a rectangle is in a another rectangle or other situations
	// do it here

	return false;
}

int Entity::AngleToDirection(float angle)
{
	if ((angle >= 0 && angle <= 45) || (angle >= 315 && angle <= 360))
	{
		return DIR_RIGHT;
	}
	else if (angle >= 45 && angle <= 135)
		return DIR_DOWN;
	else if (angle >= 135 && angle <= 225)
		return DIR_LEFT;
	else
		return DIR_UP;
}

float Entity::AngleBetweenTwoPoints(float cx1, float cy1, float cx2, float cy2)
{
	float dx = cx2 - cx1;
	float dy = cy2 - cy1;

	return atan2(dy, dx) * 180 / Globals::PI;
}

float Entity::AngleBetweenTwoRects(SDL_Rect& r1, SDL_Rect& r2)
{
	float cx1 = r1.x + (r1.w / 2);
	float cy1 = r1.y + (r1.h / 2);

	float cx2 = r2.x + (r2.w / 2);
	float cy2 = r2.y + (r2.h / 2);

	return AngleBetweenTwoPoints(cx1, cy1, cx2, cy2);
}

#pragma endregion

#pragma region Global Entities List
// Global entites list
list<Entity*> Entity::entities;
bool Entity::EntityCompare(const Entity* const& a, const Entity* const& b) // Compare two entities a list to help sorting (sorts based on y value (depth into the world from top down))
{
	if (a != 0 && b != 0)
	{
		return (a->y < b->y);
	}
	else
	{
		return false;
	}
}

void Entity::RemoveInactiveEntitiesFromList(list<Entity*>* entityList, bool deleteEntities)
{
	for (auto entity = entityList->begin(); entity != entityList->end();)
	{
		// if entity is not active
		if (!(*entity)->active)
		{
			if (deleteEntities)
			{
				delete (*entity);
			}
			entity = entityList->erase(entity);
		}
		else
		{
			entity++;
		}
	}
}

void Entity::RemoveAllFromList(list<Entity*>* entityList, bool deleteEntities)
{
	for (auto entity = entityList->begin(); entity != entityList->end();)
	{
		if (deleteEntities)
		{
			delete (*entity);
		}
		entity = entityList->erase(entity);
	}
}
#pragma endregion

