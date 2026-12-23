#include "enemy.h"
#include "game.h"

Enemy::Enemy(Vector2 position, Game& game)
	: Entity(position, game)
{

}

void Enemy::update()
{
	Entity::update();

	m_position.x += m_velocity.x * m_moveSpeed;
	m_position.y += m_velocity.y * m_moveSpeed;

	if (m_position.y >= WINDOW_HEIGHT - getRect().height)
		m_game.destroyEntity(this);
}

void Enemy::render()
{
	Entity::render();
}

void Enemy::takeDamage(int amount)
{
	if (m_hp <= 0) {
		m_hp = 0;
		die();
		return;
	}

	m_hp -= amount;
}
