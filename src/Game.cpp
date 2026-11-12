#include "Game.h"
#include <algorithm>
#include <iostream>

Game::Game()
	: player(InitWindowWidth, InitWindowHeight),
	  windowWidth{InitWindowWidth},
	  windowHeight{InitWindowHeight},
	  titleHeightDivisionOffset{100.0f}
{
	InitWindow(InitWindowWidth, InitWindowHeight, "Platformer");

	camera.target = player.getCenterPos();
	camera.offset = { GetScreenWidth() / 2.0f, GetScreenHeight() / 2.0f };
	camera.rotation = 0.0f;
	camera.zoom = 1.5f;

	SetTargetFPS(InitFPS);
	ToggleFullscreen();
	ToggleFullscreen();
	createWalls();
	createPlatforms();
	createMovingPlatforms();
	createSpikes();
}

// Runs the whole gameloop.
void Game::run() {
	while (!WindowShouldClose())
	{
		float deltaTime = GetFrameTime();
		deltaTime = std::min(deltaTime, MaxFrameTime);
		processInput(deltaTime);
		update(deltaTime);
		draw();
	}

	CloseWindow();
}

// Process all inputs and acts accordingly.
void Game::processInput(float deltaTime) {
	if (IsKeyPressed(KEY_SPACE) && touchingGround)
	{
		player.jump();
	}

	if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && player.getPlayerGun().getAmmo() > 0)
	{
		player.fireGun();
	}

	if (IsKeyPressed(KEY_R))
	{
		player.respawn();
	}

	if (IsKeyPressed(KEY_T))
	{
		ToggleFullscreen();
	}

	if (IsKeyDown(KEY_D))
	{
		player.moveRight(deltaTime, touchingGround);
	}
	else if (IsKeyDown(KEY_A))
	{
		player.moveLeft(deltaTime, touchingGround);
	}
	else
	{
		player.deaccelerate(deltaTime, touchingGround);
	}
}

// Updates everything that needs to be checked every frame.
void Game::update(float deltaTime) {
	touchingGround = false;

	Rectangle previousPlayerCollisionRec = player.getCollisionRec();

	Vector2 mouseWorldPos = GetScreenToWorld2D(GetMousePosition(), camera);
	player.update(deltaTime, mouseWorldPos);

	camera.target = player.getCenterPos();
	camera.offset = { GetScreenWidth() / 2.0f, GetScreenHeight() / 2.0f };

	Rectangle playerCollisionRec = player.getCollisionRec();

	// Checks collision between player and bullets towards all platforms.
	if (!platforms.empty())
	{
		for (int i = 0; i < platforms.size(); i++)
		{
			// Checks player and platforms
			Rectangle platformCollision = platforms.at(i).getCollisionRect();
			checkPlatformCollision(playerCollisionRec, previousPlayerCollisionRec, platformCollision);

			// Checks bullets and platforms
			std::vector<Bullet>& bullets = player.getPlayerGun().getBullets();
			if (!bullets.empty())
			{
				for (int j = static_cast<int>(bullets.size()) - 1; j >= 0; j--)
				{
					Circle bulletColl = player.getPlayerGun().getBullets().at(j).getCollisionCircle();
					if (CheckCollisionCircleRec(bulletColl.center, bulletColl.radius, platformCollision))
					{
						bullets.erase(bullets.begin() + j);
					}
				}
			}
		}
	}

	if (!movingPlatforms.empty())
	{
		for (int i = 0; i < movingPlatforms.size(); i++)
		{
			Rectangle previousMovingPlatform = movingPlatforms[i].getCollisionRect();
			movingPlatforms[i].update(deltaTime);
			Rectangle movingPlatform = movingPlatforms[i].getCollisionRect();
			checkPlatformCollision(playerCollisionRec, previousPlayerCollisionRec, movingPlatform, previousMovingPlatform);
		}
	}

	checkPlayerSpikeCollision();
}

void Game::checkPlayerSpikeCollision()
{
	Circle playerCollisionCircle = player.getCollsionCircle();

	if (!spikes.empty())
	{
		for (int i = 0; i < spikes.size(); i++)
		{
			for (int j = 1; j <= 3; j++)
			{
				if (CheckCollisionCircleLine(
					playerCollisionCircle.center,
					playerCollisionCircle.radius,
					spikes[i].getPosition(j), spikes[i].getPosition((j % 3) + 1)))
				{
					player.respawn();
				}
			}
		}
	}
}

void Game::draw() {
	BeginDrawing();
	ClearBackground(RAYWHITE);
	int textCenter = MeasureText(titleText, titleSize)/2.0f;
	DrawText(titleText, (GetScreenWidth()/2.0f)-textCenter, GetScreenHeight()/titleHeightDivisionOffset, 30, BLACK);

	BeginMode2D(camera);

	player.draw();
	if(!platforms.empty())
	{
		for (int i = 0; i < platforms.size(); i++)
			platforms[i].draw();
	}

	if (!movingPlatforms.empty())
	{
		for (int i = 0; i < movingPlatforms.size(); i++)
			movingPlatforms[i].draw();
	}

	if (!spikes.empty())
	{
		for (int i = 0; i < spikes.size(); i++)
			spikes[i].draw();
	}

	EndMode2D();
	EndDrawing();
}

void Game::createWalls() {
	Platform platformLeftWall({ 0.0f, 0.0f }, 30.0f, windowHeight, ORANGE);
	platforms.emplace_back(platformLeftWall);
	Platform platformRightWall({ windowWidth - 30.0f, 0.0f }, 30.0f, windowHeight, ORANGE);
	platforms.emplace_back(platformRightWall);
}

void Game::createPlatforms() {
	Platform floor({ 0.0f, windowHeight - 50.0f }, windowWidth, 50.0f, GREEN);
	platforms.emplace_back(floor);

	Platform p({ 30.0f, 800.0f }, 350.0f, 30.0f, RED);
	platforms.emplace_back(p);
	Platform p1({ 501.0f, 590.0f }, 148.0f, 30.0f, RED);
	platforms.emplace_back(p1);
	Platform p2({ 1130.0f, 250.0f }, windowWidth-1130.0f-30.0f, 30.0f, RED);
	platforms.emplace_back(p2);
	Platform p3({ 351.0f, 800.0f }, 30.0f, 160.0f, PURPLE);
	platforms.emplace_back(p3);
	Platform p4({ 289.0f, 700.0f }, 30.0f, 100.0f, PURPLE);
	platforms.emplace_back(p4);
	Platform p5({ 290.f, 700.0f }, 90.0f, 30.0f, RED);
	platforms.emplace_back(p5);
	Platform p6({ 500.0f, 590.0f }, 30.0f, 440.0f, PURPLE);
	platforms.emplace_back(p6);
	Platform p7({ 351.0f, 270.0f }, 30.0f, 460.0f, PURPLE);
	platforms.emplace_back(p7);
	Platform p8({ 730.0f, 270.0f }, 30.0f, 310.0f, PURPLE);
	platforms.emplace_back(p8);
	Platform p9({ 920.0f, 560.0f }, 150.0f, 30.0f, RED);
	platforms.emplace_back(p9);
	Platform p10({ 650.0f, 880.0f }, 270.0f, 30.0f, RED);
	platforms.emplace_back(p10);
	Platform p11({ 620.0f, 590.0f }, 30.0f, 320.0f, PURPLE);
	platforms.emplace_back(p11);
}

void Game::createMovingPlatforms()
{
	MovingPlatform m(400.0f);
	movingPlatforms.emplace_back(m);
}

void Game::createSpikes() {
	Spike s({ 200.0f, windowHeight - 50.0f }, Direction::North);
	spikes.emplace_back(s);
	Spike s1({ 260.0f, windowHeight - 80.0f }, Direction::North);
	spikes.emplace_back(s1);
	Spike s2({ 1155.0f, 280.0f }, Direction::South);
	spikes.emplace_back(s2);
}

void Game::checkPlatformCollision(
	Rectangle playerCollision,
	Rectangle previousPlayerCollision,
	Rectangle platformCollision) {
	if (CheckCollisionRecs(playerCollision, platformCollision))
	{
		float previousLeft = previousPlayerCollision.x;
		float previousRight = previousLeft + previousPlayerCollision.width;
		float previousTop = previousPlayerCollision.y;
		float previousBottom = previousTop + previousPlayerCollision.height;

		float playerLeft = playerCollision.x;
		float playerRight = playerLeft + playerCollision.width;
		float playerTop = playerCollision.y;
		float playerBottom = playerTop + playerCollision.height;

		float platformLeft = platformCollision.x;
		float platformRight = platformLeft + platformCollision.width;
		float platformTop = platformCollision.y;
		float platformBottom = platformTop + platformCollision.height;

		// Land on top of the platform
		if (previousBottom <= platformTop && playerBottom >= platformTop)
		{
			player.hitVertical(platformTop - playerCollision.height);
			touchingGround = true;
			player.getPlayerGun().reload();
		}
		// Hit the underside of the platform
		else if (previousTop >= platformBottom && playerTop <= platformBottom)
		{
			player.hitVertical(platformBottom);
		}
		// Hit the left side of the platform
		else if (previousRight <= platformLeft && playerRight >= platformLeft)
		{
			player.hitWall(platformLeft - playerCollision.width);
		}
		// Hit the right side of the platform
		else if (previousLeft >= platformRight && playerLeft <= platformRight)
		{
			player.hitWall(platformRight);
		}
	}
}

void Game::checkPlatformCollision(
	Rectangle playerCollision,
	Rectangle previousPlayerCollision,
	Rectangle platformCollision,
	Rectangle previousPlatformCollision)
{
	float playerPreviousLeft = previousPlayerCollision.x;
	float playerPreviousRight = playerPreviousLeft + previousPlayerCollision.width;
	float playerPreviousTop = previousPlayerCollision.y;
	float playerPreviousBottom = playerPreviousTop + previousPlayerCollision.height;

	float playerLeft = playerCollision.x;
	float playerRight = playerLeft + playerCollision.width;
	float playerTop = playerCollision.y;
	float playerBottom = playerTop + playerCollision.height;

	float platformPreviousLeft = previousPlatformCollision.x;
	float platformPreviousRight = platformPreviousLeft + previousPlatformCollision.width;
	float platformPreviousTop = previousPlatformCollision.y;
	float platformPreviousBottom = playerPreviousTop + previousPlatformCollision.height;

	float platformLeft = platformCollision.x;
	float platformRight = platformLeft + platformCollision.width;
	float platformTop = platformCollision.y;
	float platformBottom = platformTop + platformCollision.height;

	bool verticalOverlap = playerLeft <= platformRight && playerRight >= platformLeft;
	bool horizontalOverlap = playerTop <= platformBottom && playerBottom >= platformTop;

	// player's top side collides with platform bottom side.
	if (playerPreviousBottom <= platformTop &&
		playerBottom >= platformTop &&
		verticalOverlap)
	{
		player.hitVertical(playerPreviousTop);
		touchingGround = true;
		player.getPlayerGun().reload();
	}
	// Player's bottom side collides with platform top side.
	else if (playerPreviousTop >= platformBottom &&
		playerTop <= platformBottom &&
		verticalOverlap)
	{
		player.hitVertical(playerPreviousTop);
	}
	// Player's right side collides with platform left side.
	else if (playerPreviousRight <= platformLeft &&
		playerRight >= platformLeft &&
		horizontalOverlap)
	{
		player.hitWall(playerPreviousLeft);
	}
	// Player's left side collides with platform right side.
	else if (playerPreviousLeft >= platformRight &&
		playerLeft <= platformRight &&
		horizontalOverlap)
	{
		player.hitWall(playerPreviousLeft);
	}






	/*// Land on top of the platform
	if (playerPreviousBottom <= platformTop && playerBottom >= platformTop)
	{
		player.hitVertical(platformTop - playerCollision.height);
		touchingGround = true;
		player.getPlayerGun().reload();
	}
	// Hit the underside of the platform
	else if (playerPreviousTop >= platformBottom && playerTop <= platformBottom)
	{
		player.hitVertical(platformBottom);
	}
	// Hit the left side of the platform
	else if (playerPreviousRight <= platformLeft && playerRight >= platformLeft)
	{
		player.hitWall(platformLeft - playerCollision.width);
	}*/
}