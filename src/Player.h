#pragma once
#include "raylib.h"
#include "Gun.h"

class Player
{
public:
	Player(int windowWidth, int windowHeight);

	void update(float deltaTime, Vector2 mouseWorldPos);
	void draw();
	void reset();

	void jump();
	void moveRight(float deltaTime, bool touchingGround);
	void moveLeft(float deltaTime, bool touchingGround);
	void deaccelerate(float deltaTime, bool touchingGround);
	void hitVertical(float stayPosY);
	void hitWall(float StayPosX);
	void fireGun();
	void respawn();

	Vector2 getCenterPos() const;
	Rectangle getCollisionRect() const;
	Gun& getPlayerGun();

	void setPosition(Vector2 pos);

private:
	Vector2 centerPosition;
	Vector2 velocity;
	float width;
	float height;
	Gun gun;

	static constexpr Vector2 InitVel = { 0.0f, 0.0f };
	static constexpr Vector2 InitPos = { 100.0f, 480.0f };
	static constexpr float JumpStrength = -1000.0f;
	static constexpr float RecoilStrength = -1000.0f;

	static constexpr float GroundXAcceleration = 3300.0f;
	static constexpr float GroundXDeacceleration = 2000.0f;
	static constexpr float AirXAcceleration = 1800.0f;
	static constexpr float AirXDeacceleration = 500.0f;

	static constexpr float MaxVelocityX = 500.0f;
	static constexpr float MaxVelocityY = 1450.0f;
	static constexpr float Radius = 25.0f;
	static constexpr float Gravity = 3300.0f;
};