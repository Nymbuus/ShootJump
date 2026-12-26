#include "MovingPlatform.h"
#include <cmath>

MovingPlatform::MovingPlatform(float travelDistance)
	: Platform{InitPos, 150.0f, 30.0f, BROWN},
	  distance{travelDistance},
	  velocity{100.0f}
{
}

void MovingPlatform::update(float deltaTime)
{
	position.x += velocity * deltaTime;

	if (position.x > InitPos.x + distance)
		velocity = -velocity;
	else if (position.x < InitPos.x)
		velocity = abs(velocity);
}

void MovingPlatform::reset()
{
	position = InitPos;
}