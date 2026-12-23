#include "entity.h"
#include "game.h"

void Entity::update()
{
	syncHitbox();
}

void Entity::render()
{
	if(m_game.isDebugMode())
		DrawRectangleLines(m_hitbox.x, m_hitbox.y, m_hitbox.width + 1, m_hitbox.height + 1, RED);
}

void Entity::syncHitbox()
{
	m_hitbox.x = m_position.x;
	m_hitbox.y = m_position.y;
}
