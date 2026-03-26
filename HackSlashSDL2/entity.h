#ifndef ENTITY
#define ENTITY

#include <limits>
#include <algorithm>
#include "globals.h"
#include "timeController.h"
#include "animationSet.h"

// Abstract Class. cannot instantiate an object of type entity e.g. cannot do entity e;
class Entity {

public:
	// reference 
	static const int DIR_UP, DIR_DOWN, DIR_LEFT, DIR_RIGHT, DIR_NONE;

	// Helper Functions
	static float SweptAABB(SDL_Rect movingBox, float vx, float vy, SDL_Rect otherBox, float &normalX, float &normalY);
	static float DistanceBetweenTwoRects(SDL_Rect& r1, SDL_Rect& r2);
	static float DistanceBetweenTwoEntities(Entity* e1, Entity* e2);
	static float DistanceBetweenTwoPoints(float cx1, float cy1, float cx2, float cy2);
	static float AngleBetweenTwoEntities(Entity* e1, Entity* e2);
	static bool CheckCollision(SDL_Rect cbox1, SDL_Rect cbox2);
	static int AngleToDirection(float angle);
	static float AngleBetweenTwoPoints(float cx1, float cy1, float cx2, float cy2);
	static float AngleBetweenTwoRects(SDL_Rect &r1, SDL_Rect &r2);

	// Global entites list
	static list<Entity*> entities;
	static bool EntityCompare(const Entity* const &a, const Entity * const &b); // Compare two entities a list to help sorting (sorts based on y value (depth into the world from top down))
	static void RemoveInactiveEntitiesFromList(list<Entity*> *entityList, bool deleteEntities);
	static void RemoveAllFromList(list<Entity*>* entityList, bool deleteEntities);
 
	virtual void Update();
	virtual void Draw();
	virtual void Move(float angle);
	virtual void UpdateMovement();
	virtual void UpdateCollisionBox();
	virtual void UpdateCollisions();
	virtual void CrashOntoSolid() { ; } // if dieoncollide is true, then this function will deal with dying

	virtual void ChangeAnimation(int newState, bool resetFrameToBeginning) = 0; // abstract function

	float MultiSampleAABB();

private:
	

	// Current state of the entity, e.g. Idle, Walk, Run, Dead
	int state;

	float x, y;
	int direction; 
	bool bIsSolid = true; // is this solid, can entity pass through me
	bool collideWithOthers = true; // Disable to pass through other entities
	bool active = true; // Is the entity enabled or not?
	bool dieOnCollide = false; // useful if need entities to die on touching other entities (e.g. bullets hit walls)
	string type = "entity";
	bool moving; // is the entity moving 
	float angle; // angle to move in (360 degree angle)
	
	float moveSpeed; 
	float moveSpeedMax;
	float slideAngle; // direction pushed in
	float slideAmount; // amount of push in slideAngle TODO: maybe use for pushback???
	float moveLerp = 4;
	float totalXMove, totalYMove; // track total x/y-axis movement for possible reduction

	SDL_Rect collisionBox; // box describing the entity size; describes region of character used to bump into stuff
	SDL_Rect lastCollisionBox; // where collisionbox last was
	int collisionBoxW, collisionBoxH; // default collision box sizes
	float collisionBoxYOffset; // from my entities y value, where should i sit this collisionbox

	AnimationSet* animSet; // Set of all animations the entity can have
	Animation* currentAnim; // Current animation the entity is using
	Frame* currentFrame; // the current frame in used in the currentAnim the entity is using
	float frameTimer; // helps animate frame by frame

public:
	
	int GetState() { return state; }
	void SetState(int InState) { state = InState; }

	float GetX() { return x; }
	void SetX(float InX) { x = InX; }

	float GetY() { return y; }
	void SetY(float InY) { y = InY; }

	int GetDirection() { return direction; }
	void SetDirection(int InDirection) { direction = InDirection; }

	// is this entity solid?
	bool IsSolid() { return bIsSolid; } 
	void SetSolid(bool isSolid) { bIsSolid = isSolid; }

	bool GetCollideWithOthers() { return collideWithOthers; }
	void SetCollideWithOthers(bool CanCollideWithOthers) { collideWithOthers = CanCollideWithOthers; }

	bool GetDieOnCollide() { return dieOnCollide; }
	void SetDieOnCollide(bool bDieOnCollide) { dieOnCollide = bDieOnCollide; }

	bool GetActive() { return active; }
	void SetActive(bool IsActive) { active = IsActive; }

	string GetType() { return type; }
	void SetType(string InType) { type = InType; }

	bool GetMoving() { return moving; }
	void SetMoving(bool IsMoving) { moving = IsMoving; }

	float GetMoveAngle() { return angle; }
	void SetMoveAngle(float InAngle) { angle = InAngle; }

	float GetMoveSpeed() { return moveSpeed; }
	void SetMoveSpeed(float InMoveSpeed) { moveSpeed = InMoveSpeed; }

	float GetMoveSpeedMax() { return moveSpeedMax; }
	void SetMoveSpeedMax(float InMoveSpeedMax) { moveSpeedMax = InMoveSpeedMax; }

	float GetSlideAngle() { return slideAngle; }
	void SetSlideAngle(float InSlideAngle) { slideAngle = InSlideAngle; }
	
	float GetSlideAmount() { return slideAmount; }
	void SetSlideAmount(float InSlideAmount) { slideAmount = InSlideAmount; }

	float GetMoveLerp() { return moveLerp; }
	void SetMoveLerp(float InMoveLerp) { moveLerp = InMoveLerp;	}

	float GetTotalXMove() { return totalXMove; }
	void SetTotalXMove(float InTotalXMove) { totalXMove = InTotalXMove; }

	float GetTotalYMove() { return totalYMove; }
	void SetTotalYMove(float InTotalYMove) { totalYMove = InTotalYMove; }

	SDL_Rect* GetCollisionBox() { return &collisionBox; }
	void SetCollisionBox(SDL_Rect InCollisionBox) { collisionBox = InCollisionBox; }

	SDL_Rect* GetLastCollisionBox() { return &lastCollisionBox; }
	void SetLastCollisionBox(SDL_Rect InLastCollisionBox) { lastCollisionBox = InLastCollisionBox; }

	// Get default collision box width
	int GetCollisionBoxWidth() { return collisionBoxW; }
	// Set collision box width
	void SetCollisionBoxWidth(int InWidth) { collisionBoxW = InWidth; }

	int GetColBoxW() { return collisionBox.w; }
	void SetColBoxW(int InWidth) { collisionBox.w = InWidth; }

	// Get default collision box height
	int GetCollisionBoxHeight() { return collisionBoxH; }
	// Set collision box height
	void SetCollisionBoxHeight(int InHeight) { collisionBoxH = InHeight; }

	int GetColBoxH() { return collisionBox.h; }
	void SetColBoxH(int InHeight) { collisionBox.h = InHeight; }

	float GetCollisionBoxYOffset() { return collisionBoxYOffset; }
	void SetCollisionBoxYOffset(float InYOffset) { collisionBoxYOffset = InYOffset; }

	AnimationSet* GetAnimSet() {	return animSet; } // Set of all animations the entity can have
	void SetAnimSet(AnimationSet* InAnimSet) { animSet = InAnimSet; }
	
	Animation* GetCurrentAnim() { return currentAnim; } // Current animation the entity is using
	void SetCurrentAnim(Animation* InAnim) { currentAnim = InAnim; }
	
	Frame* GetCurrentFrame() { return currentFrame;	} // the current frame in used in the currentAnim the entity is using
	void SetCurrentFrame(Frame* InFrame) { currentFrame = InFrame; }
	
	float GetFrameTimer() { return frameTimer; }
	void SetFrameTimer(float InTimer) { frameTimer = InTimer; }
	
};

#endif