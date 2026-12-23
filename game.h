#pragma once

#include <memory>
#include <vector>
#include <typeindex>
#include <unordered_map>
#include <algorithm>

#include <raylib.h>

#include "globals.h"
#include "Player.h"
#include "boka_enemy.h"

class Game {
public:
	Game(int screenW, int screenH, const char* title);
	~Game();

	void run();

	void spawnEntity(std::shared_ptr<Entity> entity);
	void destroyEntity(Entity* entity);

	template<typename T>
	std::vector<std::shared_ptr<T>> query() const {
		std::vector<std::shared_ptr<T>> result;

		const std::type_index key(typeid(T));
		if (auto it = m_entities.find(key); it != m_entities.end()) {
			result.reserve(it->second.size());
			for (const auto& ptr : it->second) {
				if (ptr && ptr->isAlive()) {
					result.push_back(std::static_pointer_cast<T>(ptr));
				}
			}
			return result;
		}

		for (const auto& [etype, list] : m_entities) {
			for (const auto& ptr : list) {
				if (ptr && ptr->isAlive()) {
					if (auto casted = std::dynamic_pointer_cast<T>(ptr)) {
						result.push_back(std::move(casted));
					}
				}
			}
		}

		return result;
	}

	void setDebugMode(bool debugMode) { m_debugMode = debugMode; }

	bool isDebugMode() const { return m_debugMode; }

	using EntityMap = std::unordered_map<std::type_index, std::vector<std::shared_ptr<Entity>>>;
	EntityMap& getEntities() { return m_entities; }

private:
	void update();
	void render();

	void updateEntities();
	void spawnEnemies();

private:
	std::vector<std::shared_ptr<Entity>> m_pendingEntities;

	EntityMap m_entities;

	std::shared_ptr<Player> m_pPlayer;

	bool m_debugMode = false;

	float m_enemySpawnCooldown = 0.0f;
	float m_enemySpawnInterval = rng::rand(1.0f, 3.0f);
};