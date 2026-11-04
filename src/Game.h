#pragma once
#include "raylib.h"
#include "Platform.h"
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
	float titleWidthOffset;
	float titleHeightDivisionOffset;
	int titleSize;
	const char* titleText = "ShootJump";

	std::vector<Platform> platforms;
	bool touchingGround = false;
	float CollisionOffset = 5.0f;

	std::vector<Spike> spikes;

	void processInput(float deltaTime);
	void update(float deltaTime);
	void draw();

	void createWalls();
	void createPlatforms();
	void createSpikes();

	void CheckPlayerSpikeCollsion(
		Rectangle previousPlayerCollsion,
		Rectangle playerCollision
	);
	void checkPlatformCollision(
		Rectangle playerCollision,
		Rectangle previousPlayerCollision,
		Rectangle platformCollision);
};