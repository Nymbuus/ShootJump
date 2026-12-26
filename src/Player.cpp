#include "Player.h"

Player::Player(int windowWidth, int windowHeight)
	: initPos{ windowWidth / 19.2f, windowHeight / 1.08f },
	  velocity{InitVel},
	  width{Radius*2},
	  height{Radius*2},
	  gun{centerPosition, Radius},
	  touchingFloor{false}
{
}

void Player::init(std::vector<Platform>& platfromref)
{
	centerPosition = initPos;
}

void Player::update(float deltaTime, Vector2 mouseWorldPos) {
	velocity.y += Gravity * deltaTime;

	if (velocity.y > MaxVelocityY)
	{
		velocity.y = MaxVelocityY;
	}
	else if (velocity.y < -MaxVelocityY)
	{
		velocity.y = -MaxVelocityY;
	}

	centerPosition.y += velocity.y * deltaTime;

	if (velocity.x > MaxVelocityX)
	{
		velocity.x = MaxVelocityX;
	}
	else if (velocity.x < -MaxVelocityX)
	{
		velocity.x = -MaxVelocityX;
	}

	centerPosition.x += velocity.x * deltaTime;
	gun.update(centerPosition, Radius, deltaTime, mouseWorldPos);
}

void Player::draw() {
	DrawCircle(centerPosition.x, centerPosition.y, Radius, BLUE);
	gun.draw(centerPosition, Radius);
}

void Player::jump() {
	velocity.y = JumpStrength;
}

void Player::moveRight(float deltaTime, bool touchingGround) {
	if (touchingGround)
		velocity.x += GroundXAcceleration * deltaTime;
	else
		velocity.x += AirXAcceleration * deltaTime;
}

void Player::moveLeft(float deltaTime, bool touchingGround) {
	if (touchingGround)
		velocity.x -= GroundXAcceleration * deltaTime;
	else
		velocity.x -= AirXAcceleration * deltaTime;
}

void Player::deaccelerate(float deltaTime, bool touchingGround) {
	//Deaccelerates positive velocity.
	if (velocity.x > 0.0f)
	{
		if (touchingGround)
			velocity.x -= GroundXDeacceleration * deltaTime;
		else
			velocity.x -= AirXDeacceleration * deltaTime;

		if (velocity.x < 0.0f)
		{
			velocity.x = 0.0f;
		}
	}
	//Deaccelerates negative velocity.
	if (velocity.x < 0.0f)
	{
		if (touchingGround)
			velocity.x += GroundXDeacceleration * deltaTime;
		else
			velocity.x += AirXDeacceleration * deltaTime;

		if (velocity.x > 0.0f)
		{
			velocity.x = 0.0f;
		}
	}
}

void Player::hitVertical(float stayPosY) {
	centerPosition.y = stayPosY + Radius; 
	velocity.y = 0.0f;
}

void Player::hitWall(float stayPosX) {
	centerPosition.x = stayPosX + Radius;
	velocity.x = 0.0f;
}

Vector2 Player::getCenterPos() const {
	return centerPosition;
}

Rectangle Player::getCollisionRec() const{
	return Rectangle(
		centerPosition.x - Radius,
		centerPosition.y - Radius,
		width,
		height
	);
}

Circle Player::getCollsionCircle() const {
	// Multiplying Radius with 0.9f to have a more forgiving collision with spikes.
	return Circle(
		centerPosition,
		Radius * 0.85f
	);
}

void Player::fireGun()
{
	Vector2 gunRotationCoordinates = gun.fireBullet(centerPosition);

	velocity.x = gunRotationCoordinates.x * RecoilStrength;
	velocity.y = gunRotationCoordinates.y * RecoilStrength;
}

void Player::respawn()
{
	velocity = InitVel;
	centerPosition = initPos;
}

Gun& Player::getPlayerGun()
{
	return gun;
}

void Player::setPosition(Vector2 pos)
{
	centerPosition = pos;
}