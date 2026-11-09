#pragma once
#include "Platform.h"
#include "raylib.h"

class MovingPlatform: public Platform
{
public:
	MovingPlatform(float travelDistance);

	void update(float deltaTime);
	void reset();

private:
	static constexpr Vector2 InitPos = { 200.0f, 820.0f };
	float distance;
	float velocity;
};