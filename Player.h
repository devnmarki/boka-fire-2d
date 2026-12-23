#pragma once

#include <raylib.h>

#include "globals.h"
#include "bullet.h"

class Game;

class Player : public Entity {
public:
	Player(Vector2 position, Game& game);

	void update() override;
	void render() override;
	
	void takeDamage(int amount);

private:
	void input();
	void move();
	void borderCollision();
	void shoot();

private:
	float m_velocity = 0.0f;
	bool m_shoot = false;

	float m_shootCooldown = 0.0f;
	
	int m_currentHp = MAX_HP;

	const float SPEED = 5.0f;
	const float FIRE_INTERVAL = 0.08f;
	const int MAX_HP = 5;
};