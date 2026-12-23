#pragma once

#include "enemy.h"

class BokaEnemy : public Enemy {
public:
	BokaEnemy(const Vector2& position, Game& game);

	void update() override;
	void render() override;

	void die() override;
};