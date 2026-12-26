#pragma once
#include "raylib.h"
#include "Platform.h"
#include "MovingPlatform.h"
#include "Spike.h"
#include "Player.h"
#include "Gun.h"
#include <vector>

class Game
{
public:
	Game();

	void run();

private:
	Player player;
	Camera2D camera{};

	static constexpr int InitWindowWidth = 1920;
	static constexpr int InitWindowHeight = 1080;
	static constexpr int InitFPS = 60;
	static constexpr float MaxFrameTime = 0.0333f;

	int windowWidth;
	int windowHeight;
	float titleHeightDivisionOffset;
	int titleSize;
	const char* titleText = "ShootJump";

	std::vector<Platform> platforms;
	std::vector<MovingPlatform> movingPlatforms;
	bool touchingGround = false;
	float CollisionOffset = 5.0f;

	std::vector<Spike> spikes;

	void processInput(float deltaTime);
	void update(float deltaTime);
	void draw();

	void createWalls();
	void createPlatforms();
	void createMovingPlatforms();
	void createSpikes();

	void checkPlayerSpikeCollision();
	void checkPlatformCollision(
		Rectangle playerCollision,
		Rectangle previousPlayerCollision,
		Rectangle platformCollision);
	void checkPlatformCollision(
		Rectangle playerCollision,
		Rectangle previousPlayerCollision,
		Rectangle platformCollision,
		Rectangle previousPlatformCollision);
};