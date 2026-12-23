#include "boka_enemy.h"
#include "game.h"

BokaEnemy::BokaEnemy(const Vector2& position, Game& game)
	: Enemy(position, game)
{
	setRect({ m_position.x, m_position.y, 40, 40 });
	setMoveSpeed(3.5f);
	setHp(6);

	m_velocity = Vector2(0.7f,0.3f);
}

void BokaEnemy::update()
{
	Enemy::update();

	if (m_position.x >= WINDOW_WIDTH - 40 || m_position.x <= 0)
		m_velocity.x *= -1.0f;
}

void BokaEnemy::render()
{
	Enemy::render();

	DrawRectangle(m_position.x, m_position.y, 40, 40, GREEN);
}

void BokaEnemy::die()
{
	m_game.destroyEntity(this);
}
