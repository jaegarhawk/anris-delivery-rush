#ifndef GAME
#define GAME

#include "globals.h"
#include "hero.h"
#include "wall.h"
#include "glob.h"
#include "roundking.h"
#include "envelope.h"
#include "keyboardInput.h"
#include "drawing_functions.h"
#include "soundManager.h"
#include "CameraController.h"
#include "hpbar.h"

class Game {
public:
	Mix_Music* song;

	AnimationSet* heroAnimSet;
	AnimationSet* globAnimSet;
	AnimationSet* wallAnimSet;
	AnimationSet* envAnimSet;
	AnimationSet* roundKingAnimSet;
	AnimationSet* bulletAnimSet;

	SDL_Texture* backgroundImage; // ground player runs on
	SDL_Texture* splashImage;
	SDL_Texture* overlayImage;

	SDL_Texture* scoreTexture = NULL; // for drawing strings to the screen
	SDL_Texture* messageTexture = NULL;
	SDL_Texture* timerTexture = NULL;

	HPBar hpBar;

	float gameTimer; // how much time left (in seconds)

	// story crawl
	bool showCrawl; // true at startup, scrolls text
	bool splashShowing; // true after crawl, until player presses space
	float crawlY;
	SDL_Texture* crawlTexture = NULL;

	Hero* hero;
	KeyboardInput heroInput;

	list<Entity*> walls;
	list<Entity*> enemies;
	list<Entity*> envelopes;

	float overlayTimer;

	CameraController camController;

	Game();
	~Game();

	void Update();
	void Draw();


	void ShowTextCrawl(string resourcePath);
	void ResetGameplayVariables();
	void SpawnEnemies();
	void SpawnEnvelopes();
private:
	const float maxTime = 60.0f; // optional cap

	// enemy related
	int enemiesToSpawn = 2;
	int enemiesSpawned = 0;
	float enemySpawnTimer = 3.0f;

	// envelopes related
	int envelopesToSpawn = 3;
	int envelopesSpawned = 0;
	float envelopeSpawnTimer = 5.0f;

	bool quit = false;

	int enemyWavesTillBoss = 3;
	bool buildBossNext = false;
	bool bossActive = false;
};
#endif
