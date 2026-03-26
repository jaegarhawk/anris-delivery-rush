#include "hpbar.h"

void HPBar::Draw() {
	if (character != NULL) {
		SDL_SetRenderDrawColor(Globals::renderer, 240, 51, 159, SDL_ALPHA_OPAQUE);
		
		// Draw outside of HP Bar
		SDL_Rect barContainer = { x, y, barWidth, barHeight };
		SDL_RenderDrawRect(Globals::renderer, &barContainer); // could draw this as an image instead

		// percentage of character's health remaining
		float hpPercent = character->health / (character->healthMax*1.0f); // multiply by 1.0f to upgrade math into float division to preserve decimals. e.g. 50/100 = 0.5 but in integer division, removes decimal to return 0. we're avoiding that.

		SDL_Rect hpRect = { x + 2, y + 2, (barWidth - 4) * hpPercent, (barHeight - 4) };

		SDL_RenderFillRect(Globals::renderer, &hpRect);
	}
}