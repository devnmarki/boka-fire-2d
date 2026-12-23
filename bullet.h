#pragma once

#include <iostream>

#include "entity.h"
#include "globals.h"

class Bullet : public Entity {
public:
	Bullet(Vector2 position, Game& game);

	void update() override;
	void render() override;

	void setDamage(int damage) { m_damage = damage; }

	int getDamage() const { return m_damage; }

private:
	int m_damage = 1;
};