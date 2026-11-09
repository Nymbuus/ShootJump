#pragma once
#include "raylib.h"

class Platform
{
public:
	Platform(Vector2 position, float width, float height, Color color);

	void draw();
	
	Rectangle getCollisionRect() const;

private:

	float width;
	float height;
	Color color;

protected:
	Vector2 position;
};