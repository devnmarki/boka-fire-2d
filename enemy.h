#pragma once

#include "entity.h"
#include "globals.h"

class Enemy : public Entity {
public:
	Enemy(Vector2 position, Game& game);
	virtual ~Enemy() = default;

	void update() override;
	void render() override;

	virtual void takeDamage(int amount);
	virtual void die() { }

	void setHp(int hp) { m_hp = hp; }
	void setMoveSpeed(float speed) { m_moveSpeed = speed; }

	int getHp() const { return m_hp; }
	float getMoveSpeed() const { return m_moveSpeed; }

protected:
	Vector2 m_velocity = Vector2(0, 0);

	int m_hp = 1;
	float m_moveSpeed = 0.0f;
};