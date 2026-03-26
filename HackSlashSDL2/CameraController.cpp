#include "CameraController.h"

void CameraController::Update() {
	if (target != NULL) {
		// following target
		float targetX = target->GetX() - Globals::camera.w / 2;
		float targetY = target->GetY() - Globals::camera.h / 2;

		// move to target position
		Globals::camera.x += ((targetX)-Globals::camera.x) * lerp * TimeController::timeController.deltaTime;
		Globals::camera.y += ((targetY)-Globals::camera.y) * lerp * TimeController::timeController.deltaTime;
	
		// if just lock on hero, no movement
		Globals::camera.x = targetX;
		Globals::camera.y = targetY;
	}
}