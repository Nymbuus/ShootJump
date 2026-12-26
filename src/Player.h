#pragma once
#include "raylib.h"
#include "Gun.h"
#include "Platform.h"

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
	Rectangle getCollisionRec() const;
	Circle getCollsionCircle() const;
	Gun& getPlayerGun();

	void setPosition(Vector2 pos);

private:
	Vector2 initPos;
	Vector2 centerPosition;
	Vector2 velocity;
	float width;
	float height;
	Gun gun;
	bool touchingFloor;
	std::vector<Platform>& platforms;

	static constexpr Vector2 InitVel = { 0.0f, 0.0f };
	static constexpr float JumpStrength = -850.0f;
	static constexpr float RecoilStrength = -850.0f;

	static constexpr float GroundXAcceleration = 3300.0f;
	static constexpr float GroundXDeacceleration = 2000.0f;
	static constexpr float AirXAcceleration = 2000.0f;
	static constexpr float AirXDeacceleration = 500.0f;

	static constexpr float MaxVelocityX = 500.0f;
	static constexpr float MaxVelocityY = 1450.0f;
	static constexpr float Radius = 25.0f;
	static constexpr float Gravity = 3300.0f;
};