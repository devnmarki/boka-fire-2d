#include "bullet.h"
#include "game.h"

Bullet::Bullet(Vector2 position, Game& game)
	: Entity(position, game)
{
	setRect({ m_position.x, m_position.y, 10, 10 });
}

void Bullet::update()
{
	Entity::update();

	m_position.y -= BULLET_SPEED;

	if (m_position.y <= 0)
		m_game.destroyEntity(this);

	const auto& enemyQuery = m_game.query<Enemy>();
	for (auto& enemy : enemyQuery) {
		if (!enemy) continue;

		if (CheckCollisionRecs(getRect(), enemy->getRect())) {
			enemy->takeDamage(m_damage);
			m_game.destroyEntity(this);
			break;
		}
	}
}

void Bullet::render()
{
	Entity::render();

	DrawRectangle(m_position.x, m_position.y, 10, 10, YELLOW);
}
