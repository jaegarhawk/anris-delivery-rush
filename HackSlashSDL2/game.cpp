#include "game.h"

Game::Game() {
	string resPath = getResourcePath();
	backgroundImage = loadTexture(resPath + "map.png", Globals::renderer);
	splashImage = loadTexture(resPath + "anrititle.png", Globals::renderer);
	overlayImage = loadTexture(resPath + "overlay.png", Globals::renderer);

	ShowTextCrawl(resPath);

	splashShowing = false; // true
	overlayTimer = 2;

	//Setup camera
	Globals::camera.x = 0;
	Globals::camera.y = 0;
	Globals::camera.w = Globals::ScreenWidth;
	Globals::camera.h = Globals::ScreenHeight;
	
	// load up sounds
	SoundManager::soundManager.LoadSound("hit", resPath + "Randomize2.wav");
	SoundManager::soundManager.LoadSound("enemyHit", resPath + "Hit_Hurt9.wav");
	SoundManager::soundManager.LoadSound("swing", resPath + "Randomize21.wav");
	SoundManager::soundManager.LoadSound("dash", resPath + "dash.wav");
	SoundManager::soundManager.LoadSound("growl", resPath + "Randomize34.wav");
	SoundManager::soundManager.LoadSound("enemyDie", resPath + "Randomize41.wav");
	SoundManager::soundManager.LoadSound("pickup", resPath + "pickup.wav");
	//Boss sound
	SoundManager::soundManager.LoadSound("crash", resPath + "crash.wav");
	SoundManager::soundManager.LoadSound("smash", resPath + "smash.wav");
	SoundManager::soundManager.LoadSound("shoot", resPath + "shoot2.wav");
	SoundManager::soundManager.LoadSound("laugh", resPath + "laugh2.wav"); // replace with a roaring sound?

	song = Mix_LoadMUS(string(resPath + "i_never_felt_so_alive!!.wav").c_str()); // song by BONESAW

	// holds a list of group types. this list describes the types of groups of data our frames can have
	list<DataGroupType> dataGroupTypes;

	// need to include types of data a frame can store
	// collisionBoxes (although they're hardcoded to avoid changing frame by frame)
	DataGroupType colBoxType;
	colBoxType.groupName = "collisionBox";
	colBoxType.dataType = DataGroupType::DATATYPE_BOX;

	// hitboxes
	DataGroupType hitBoxType;
	hitBoxType.groupName = "hitBox";
	hitBoxType.dataType = DataGroupType::DATATYPE_BOX;

	// damage
	DataGroupType dmgType;
	dmgType.groupName = "damage";
	dmgType.dataType = DataGroupType::DATATYPE_NUMBER;

	// add all of these dataTypes to the list
	dataGroupTypes.push_back(colBoxType);
	dataGroupTypes.push_back(hitBoxType);
	dataGroupTypes.push_back(dmgType);

	heroAnimSet = new AnimationSet();
	heroAnimSet->LoadAnimationSet("anri.fdset", dataGroupTypes, true, 0, true);

	globAnimSet = new AnimationSet();
	globAnimSet->LoadAnimationSet("glob.fdset", dataGroupTypes, true, 0, true);

	wallAnimSet = new AnimationSet();
	wallAnimSet->LoadAnimationSet("wall.fdset", dataGroupTypes);

	envAnimSet = new AnimationSet();
	envAnimSet->LoadAnimationSet("envelope.fdset", dataGroupTypes, true, 0, true);
	
	roundKingAnimSet = new AnimationSet();
	roundKingAnimSet->LoadAnimationSet("roundKing.fdset", dataGroupTypes, true, 0, true);

	bulletAnimSet = new AnimationSet();
	bulletAnimSet->LoadAnimationSet("bullet.fdset", dataGroupTypes, true, 0, true);

	// build hero entity
	hero = new Hero(heroAnimSet);
	hero->invincibleTimer = 0;
	hero->SetX(Globals::ScreenWidth / 2);
	hero->SetY(Globals::ScreenHeight / 2);
	// tells keyboard input to manage hero
	heroInput.hero = hero;
	// add hero to the entity list
	Entity::entities.push_back(hero);

	// Set camera to follow hero
	camController.target = hero;

	int tileSize = 32; // same as image size

	// generate walls around the level
	// first build walls on top and bottom of screen
	for (int i = 0; i < Globals::ScreenWidth / tileSize; i++)
	{
		// fills in top row
		Wall* newWall = new Wall(wallAnimSet);
		newWall->SetX(i * tileSize + tileSize/2);
		newWall->SetY(tileSize / 2);
		walls.push_back(newWall);
		Entity::entities.push_back(newWall);
	
		// reusing pointer to create bottom row
		newWall = new Wall(wallAnimSet);
		newWall->SetX(i * tileSize + tileSize / 2);
		newWall->SetY(Globals::ScreenHeight - tileSize/2);
		walls.push_back(newWall);
		Entity::entities.push_back(newWall);
	}
	// now the sides
	for (int i = 1; i < Globals::ScreenHeight / tileSize - 1; i++)
	{
		// fill in left column
		Wall* newWall = new Wall(wallAnimSet);
		newWall->SetX(tileSize / 2);
		newWall->SetY(i * tileSize + tileSize / 2);
		walls.push_back(newWall);
		Entity::entities.push_back(newWall);

		// reusing pointer to create right column
		newWall = new Wall(wallAnimSet);
		newWall->SetX(Globals::ScreenWidth - tileSize / 2);
		newWall->SetY(i * tileSize + tileSize / 2);
		walls.push_back(newWall);
		Entity::entities.push_back(newWall);
	}

	buildBossNext = false;
	bossActive = false;

	// setup hpBar's x to be centered and y to be at the bottom
	hpBar.x = Globals::ScreenWidth / 2.0f - (hpBar.barWidth / 2.0f); // centered horizontally
	hpBar.y = Globals::ScreenHeight - hpBar.barHeight - 20; // 20 pixels off the bottom of the screen

	gameTimer = 30.0f; // time to start with
}

Game::~Game() {
	cleanup(backgroundImage);
	cleanup(splashImage);
	cleanup(overlayImage);

	Mix_PausedMusic();
	Mix_FreeMusic(song);

	if (scoreTexture != NULL) // if used then cleanup
		cleanup(scoreTexture);

	if (messageTexture != NULL)
		cleanup(messageTexture);

	if (timerTexture != NULL)
		cleanup(timerTexture);

	Entity::RemoveAllFromList(&Entity::entities, false);

	delete heroAnimSet;
	delete globAnimSet;
	delete wallAnimSet;
	delete envAnimSet;
	delete roundKingAnimSet;
	delete bulletAnimSet;
	
	delete hero;

	// delete all of the wall entities
	Entity::RemoveAllFromList(&walls, true);
	Entity::RemoveAllFromList(&enemies, true);
	Entity::RemoveAllFromList(&envelopes, true);
}

void Game::Update() {

	ResetGameplayVariables();

	SDL_Event e;
	// setup my time controller before the game starts
	TimeController::timeController.Reset();
	// game loop!
	while (!quit) {
		TimeController::timeController.UpdateTime();

		if (!splashShowing && hero->health > 0) {
			gameTimer -= TimeController::timeController.deltaTime;

			if (gameTimer <= 0) {
				// trigger game over
				gameTimer = 0;
				hero->health = 0; 
			}
		}

		Entity::RemoveInactiveEntitiesFromList(&Entity::entities, false);
		// remove/delete enemies in the enemy list who are dead/inactive
		Entity::RemoveInactiveEntitiesFromList(&enemies, true);
		Entity::RemoveInactiveEntitiesFromList(&envelopes, true);

		// check for any events that might have happened
		while (SDL_PollEvent(&e)) {
			// close the window
			if (e.type == SDL_QUIT)
				quit = true;
			// if keydown event
			if (e.type == SDL_KEYDOWN) {
				// switch case on which button was pressed
				switch (e.key.keysym.scancode)
				{
				case SDL_SCANCODE_ESCAPE: // esc key
					quit = true;
					break;
				case SDL_SCANCODE_SPACE:
					if (showCrawl) {
						showCrawl = false;
						splashShowing = true;
						if (song != NULL)
						{
							Mix_PlayMusic(song, -1);
						}
					}
					if (splashShowing)
						splashShowing = false;
					if (overlayTimer <= 0 && hero->health < 1) {
						// cleanup and restart the game
						ResetGameplayVariables();
						hero->Revive();
					}
					break;
				default:
					break;
				}
			}
			heroInput.Update(&e);
		}
		// tick down overlay timer
		if (hero->health < 1 && overlayTimer > 0) {
			overlayTimer -= TimeController::timeController.deltaTime;
		}

		if (showCrawl) {
			crawlY -= 40 * TimeController::timeController.deltaTime; // speed

			int texW, texH;
			SDL_QueryTexture(crawlTexture, NULL, NULL, &texW, &texH);

			if (crawlY + texH < 0) {
				// finished crawling, show splash
				showCrawl = false;
				splashShowing = true;
			}
		}

		// update all entities
		for (list<Entity*>::iterator entity = Entity::entities.begin(); entity != Entity::entities.end(); entity++) {
			// update all entities in game world at once
			(*entity)->Update();
		}

		// spawn envelopes
		SpawnEnvelopes();

		// spawn enemies
		SpawnEnemies();

		// update camera positions
		camController.Update();

		// draw all entities
		Draw();
	}
}

void Game::Draw() {
	// clear the screen
	SDL_SetRenderDrawColor(Globals::renderer, 145, 133, 129, SDL_ALPHA_OPAQUE);
	SDL_RenderClear(Globals::renderer);

	if (showCrawl) {
		int texW, texH;
		SDL_QueryTexture(crawlTexture, NULL, NULL, &texW, &texH);

		SDL_Rect destRect = {
			(Globals::ScreenWidth - texW) / 2, // center horizontally
			(int)crawlY,
			texW, texH
		};

		SDL_RenderCopy(Globals::renderer, crawlTexture, NULL, &destRect);
	}
	else if (!showCrawl && splashShowing) {
		renderTexture(splashImage, Globals::renderer, 0, 0);
	}
	else {
		// draw the background
		renderTexture(backgroundImage, Globals::renderer, 0 - Globals::camera.x, 0 - Globals::camera.y);

		// sort all entities based on y (depth)
		Entity::entities.sort(Entity::EntityCompare);

		// draw all of the entities
		for (list<Entity*>::iterator entity = Entity::entities.begin(); entity != Entity::entities.end(); entity++) {
			(*entity)->Draw();
		}

		// Draw UI stuff
		hpBar.Draw();

		// draw timer on screen
		stringstream timeText;
		timeText << "Time Left: " << (int)ceil(gameTimer);

		string resPath = getResourcePath();
		SDL_Color white = { 255, 255, 255, 255 };
		timerTexture = renderText(timeText.str(), resPath + "AmesRegular.otf", white, 30, Globals::renderer);

		renderTexture(timerTexture, Globals::renderer, 20, 20);
		//cleanup(timerTexture);

		if (overlayTimer <= 0 && hero->health < 1) {
			renderTexture(overlayImage, Globals::renderer, 0, 0);
			if (scoreTexture == NULL) {
				// generate score text
				stringstream ss;
				ss << "Enemies dispatched: " << Glob::globsKilled + RoundKing::roundKingsKilled;
				scoreTexture = renderText(ss.str(), resPath + "AmesRegular.otf", white, 15, Globals::renderer);

			}
			if (messageTexture == NULL) {
				// generate messages text
				stringstream msg;
				msg << "Messages recovered: " << Envelope::envelopesRecovered;
				messageTexture = renderText(msg.str(), resPath + "AmesRegular.otf", white, 15, Globals::renderer);
			}
			renderTexture(scoreTexture, Globals::renderer, 360, 50);
			renderTexture(messageTexture, Globals::renderer, 360, 85);
		}
	}

	SDL_RenderPresent(Globals::renderer);
}

void Game::ResetGameplayVariables() {
	quit = false;

	// cleanup and restart the game
	enemiesToSpawn = 2;
	enemiesSpawned = 0;
	enemySpawnTimer = 3.0;

	enemyWavesTillBoss = 3;
	bossActive = false;
	buildBossNext = false;

	envelopesToSpawn = 2;
	envelopesSpawned = 0;
	envelopeSpawnTimer = 5.0;

	overlayTimer = 2;
	gameTimer = 30;

	// make hpBar point to no characters health
	hpBar.character = NULL;

	Glob::globsKilled = 0;
	Envelope::envelopesRecovered = 0;
	RoundKing::roundKingsKilled = 0;

	if (scoreTexture != NULL) {
		cleanup(scoreTexture);
		scoreTexture = NULL;
	}

	if (messageTexture != NULL) {
		cleanup(messageTexture);
		messageTexture = NULL;
	}

	if (timerTexture != NULL) {
		cleanup(timerTexture);
		timerTexture = NULL;
	}

	// remove all existing enemies
	for (list<Entity*>::iterator enemy = enemies.begin(); enemy != enemies.end(); enemy++) {
		(*enemy)->SetActive(false);
	}

	// remove all existing envelopes
	for (list<Entity*>::iterator envelope = envelopes.begin(); envelope != envelopes.end(); envelope++) {
		(*envelope)->SetActive(false);
	}
}

void Game::SpawnEnemies()
{
	if (hero->health > 0 && !splashShowing) {
		if (enemiesToSpawn == enemiesSpawned && enemies.size() <= 0) {
			enemiesToSpawn = enemiesToSpawn + 2;
			enemiesSpawned = 0;
			enemySpawnTimer = 4;
			enemyWavesTillBoss--;

			if (enemyWavesTillBoss <= 0) {
				buildBossNext = true;
			}
		}
		enemySpawnTimer -= TimeController::timeController.deltaTime;
		
		// if no bosses on the prowl, check to see if we should build some mobs
		bool bDontSpawnBossYet = !buildBossNext && !bossActive;
		if (bDontSpawnBossYet && enemySpawnTimer <= 0 && enemiesSpawned < enemiesToSpawn && enemies.size() < 10) {
			Glob* enemy = new Glob(globAnimSet);
			// set enemy position to random location within the arena
			enemy->SetX(getRandomNumber(Globals::ScreenWidth - (2 * Globals::TileSize) - Globals::TileSize)
				+ Globals::TileSize + (Globals::TileSize / 2.0f));
			enemy->SetY(getRandomNumber(Globals::ScreenHeight - (2 * Globals::TileSize) - Globals::TileSize)
				+ Globals::TileSize + (Globals::TileSize / 2.0f));
			enemy->invincibleTimer = 0.1f;

			enemies.push_back(enemy);
			Entity::entities.push_back(enemy);

			enemiesSpawned++;
			enemySpawnTimer = 1;
		}

		// Spawn in the Boss
		if (buildBossNext && enemySpawnTimer <= 0 && enemies.size() == 0) {
			RoundKing* round = new RoundKing(roundKingAnimSet, bulletAnimSet);
			round->invincibleTimer = 0.1;
			enemies.push_back(round);
			Entity::entities.push_back(round);

			// make hpBar point to boss
			hpBar.character = round;

			bossActive = true;
			buildBossNext = false;
			enemyWavesTillBoss = 3;
		}

		// After defeating boss, go back to spawning normal enemies until the next boss
		if (bossActive && enemies.size() == 0) {
			bossActive = false;
			buildBossNext = false;
			enemiesSpawned = 0;
			enemiesToSpawn = 2;

			// on boss death, ensure hpBar doesnt reference him anymore
			hpBar.character = NULL;
		}
	}
	
	return;
}

void Game::SpawnEnvelopes() {
	if (hero->health > 0 && !splashShowing) {
		// countdown the spawn timer
		envelopeSpawnTimer -= TimeController::timeController.deltaTime;

		// when timer hits 0, spawn a new envelope (if under the limit)
		if (envelopeSpawnTimer <= 0.0f && envelopes.size() < 6) {
			Envelope* env = new Envelope(envAnimSet, this);

			// random position inside arena boundaries
			env->SetX(getRandomNumber(Globals::ScreenWidth - (2 * Globals::TileSize) - Globals::TileSize)
				+ Globals::TileSize + (Globals::TileSize / 2.0f));
			env->SetY(getRandomNumber(Globals::ScreenHeight - (2 * Globals::TileSize) - Globals::TileSize)
				+ Globals::TileSize + (Globals::TileSize / 2.0f));

			// add it to lists
			envelopes.push_back(env);
			Entity::entities.push_back(env);

			// reset timer for next spawn (e.g., 5 seconds later)
			envelopeSpawnTimer = 3.0f;
		}
	}
}

void Game::ShowTextCrawl(string resourcePath) {
	showCrawl = true;
	crawlY = Globals::ScreenHeight;

	string crawlText =
		"You're on your own.\n\n"
		"Your only crime: delivering the mail.\n\n"
		"They want your letters, your packages, your messages...\n\n"
		"But you know better. You won't give in...\n\n"
		"Protect the mail. Protect the truth.\n\n"
		"They're jumping you for your mail...\n\n"
		"Fight back!";

	SDL_Color white = { 255, 255, 255, 255 };
	TTF_Font* font = TTF_OpenFont((resourcePath + "AmesRegular.otf").c_str(), 28);
	crawlTexture = renderMultilineText(crawlText, font, white, Globals::renderer, Globals::ScreenWidth - 100);
}