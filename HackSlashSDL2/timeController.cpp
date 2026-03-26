#include "timeController.h"

const int TimeController::PLAY_STATE = 0, TimeController::PAUSE_STATE = 1;

TimeController::TimeController() {
	deltaTime = 0;
	lastUpdate = 0;
	timeState = PLAY_STATE;
}
void TimeController::UpdateTime() { 
	if (timeState == PAUSE_STATE)
	{
		deltaTime = 0;
	}
	else {
		Uint32 timeDiff = SDL_GetTicks() - lastUpdate;
		deltaTime = timeDiff / 1000.0; // move these milliseconds into the decimal place e.g. 104 = 0.104 seconds
	}
	lastUpdate = SDL_GetTicks();
}
void TimeController::Pause() {
	timeState = PAUSE_STATE;
}
void TimeController::Resume() {
	timeState = PLAY_STATE;
}
void TimeController::Reset() {
	deltaTime = 0;
	lastUpdate = SDL_GetTicks();
}
// builds a global TimeController for use anywhere in the project
TimeController TimeController::timeController;