#pragma once

#include <raylib.h>

class Game;

class Entity {
public:
	Entity(Vector2 position, Game& game) : m_position(position), m_game(game) { }
	virtual ~Entity() = default;

	virtual void update();
	virtual void render();

	void setAlive(bool alive) { m_alive = alive; }
	void setRect(Rectangle rect) { m_hitbox = rect; }

	Vector2& getPosition() { return m_position; }
	bool isAlive() const { return m_alive; }
	Rectangle& getRect() { return m_hitbox; }

private:
	void syncHitbox();

protected:
	Vector2 m_position;
	Rectangle m_hitbox = {};
	Game& m_game;

private:
	bool m_alive = true;
};