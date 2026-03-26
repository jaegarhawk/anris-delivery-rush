#ifndef HPBAR
#define HPBAR

#include "character.h"

class HPBar {
public:
	int x, y;
	int barWidth = 200, barHeight = 30;
	Character* character = NULL;

	void Draw();
};

#endif

