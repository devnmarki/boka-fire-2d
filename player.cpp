#include "Player.h"
#include "game.h"

Player::Player(Vector2 position, Game& game)
	: Entity(position, game)
{

}

void Player::update()
{
	input();
	move();
	borderCollision();
}

void Player::render()
{
	DrawRectangle(m_position.x, m_position.y, 50, 50, RED);
}

void Player::takeDamage(int amount)
{
	if (m_currentHp <= 0)
		m_game.destroyEntity(this);

	m_currentHp -= amount;
}

void Player::input()
{
	m_velocity = 0.0f;
	if (IsKeyDown(KEY_A))
		m_velocity = -1.0f;
	else if (IsKeyDown(KEY_D))
		m_velocity = 1.0f;

	float dt = GetFrameTime();

	m_shootCooldown += dt;

	if (IsKeyDown(KEY_LEFT_SHIFT) && m_shootCooldown >= FIRE_INTERVAL) {
		shoot();
		m_shootCooldown = 0.0f;
	}
}

void Player::move()
{
	m_position.x += m_velocity * SPEED;
}

void Player::borderCollision()
{
	if (m_position.x <= 0.0f)
		m_position.x = 0.0f;
	else if (m_position.x >= WINDOW_WIDTH - 50.0f)
		m_position.x = WINDOW_WIDTH - 50.0f;
}

void Player::shoot()
{
	Vector2 shootPoint = Vector2(m_position.x + 25, m_position.y - 15);

	auto bullet = std::make_shared<Bullet>(shootPoint, m_game);
	m_game.spawnEntity(bullet);
}
