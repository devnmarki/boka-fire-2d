#include "game.h"

Game::Game(int screenW, int screenH, const char* title)
{
	InitWindow(screenW, screenH, title);
	SetTargetFPS(TARGET_FPS);

	m_pPlayer = std::make_shared<Player>(Vector2(WINDOW_WIDTH / 2 - 25, WINDOW_HEIGHT - 50), *this);
	spawnEntity(m_pPlayer);

	spawnEntity(std::make_shared<BokaEnemy>(Vector2(0, 0), *this));
}

Game::~Game()
{
	CloseWindow();
}

void Game::run()
{
	while (!WindowShouldClose()) {
		update();
		
		BeginDrawing();

		ClearBackground(BLUE);
		
		DrawFPS(5, 5);

		render();

		EndDrawing();
	}
}

void Game::spawnEntity(std::shared_ptr<Entity> entity)
{
	m_pendingEntities.push_back(entity);
}

void Game::destroyEntity(Entity* entity)
{
	if (entity)
		entity->setAlive(false);
}

void Game::update()
{
	updateEntities();
	spawnEnemies();
}

void Game::render()
{
	for (auto& [etype, entityList] : m_entities) {
		for (auto& entity : entityList) {
			if (!entity || !entity->isAlive())
				continue;

			entity->render();
		}
	}
}

void Game::updateEntities()
{
	if (IsKeyPressed(KEY_TAB))
		m_debugMode = !m_debugMode;

	for (auto& [etype, entities] : m_entities) {
		for (auto& entity : entities) {
			if (!entity || !entity->isAlive())
				continue;

			entity->update();
		}
	}

	if (!m_pendingEntities.empty()) {
		for (auto& entity : m_pendingEntities) {
			if (!entity)
				continue;

			const std::type_index key(typeid(*entity));
			m_entities[key].push_back(std::move(entity));
		}
		m_pendingEntities.clear();
	}

	for (auto& [etype, entities] : m_entities) {
		std::erase_if(entities, [](const std::shared_ptr<Entity>& entity) {
			return !entity || !entity->isAlive();
		});
	}

	std::erase_if(m_entities, [](const auto& kv) {
		return kv.second.empty();
	});
}

void Game::spawnEnemies()
{
	float dt = GetFrameTime();
	m_enemySpawnCooldown += dt;

	if (m_enemySpawnCooldown >= m_enemySpawnInterval) {
		float enemySpawnX = rng::rand(0.0f, static_cast<float>(WINDOW_WIDTH));
		spawnEntity(std::make_shared<BokaEnemy>(Vector2(enemySpawnX, 0), *this));
		m_enemySpawnInterval = rng::rand(1.5f, 3.0f);
		m_enemySpawnCooldown = 0.0f;
	}
}
