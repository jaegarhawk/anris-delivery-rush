#ifndef ANIMATION
#define ANIMATION

#include "frame.h"

using namespace std;

class Animation {

public:
	string name; 
	list<Frame> frames;

	Animation(string name = "");

	int GetNextFrameNumber(int frameNumber); // returns the next frame number in the list
	Frame *GetNextFrame(Frame* frame);
	int GetEndFrameNumber(); // returns the last frame's number
	Frame* GetFrame(int frameNumber); // Retrieve frame at specified frameNumber

	void LoadAnimation(ifstream& file, list<DataGroupType>& groupTypes);
};

#endif
