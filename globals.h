#pragma once

#include <random>

const int TARGET_FPS = 60;
const int WINDOW_WIDTH = 800;
const int WINDOW_HEIGHT = 800;

const float BULLET_SPEED = 8.0f;

namespace rng {
	inline std::mt19937& rnd() {
		std::random_device rd;
		std::mt19937 gen(rd());
		return gen;
	}

	inline int randint(int min, int max) {
		std::uniform_int_distribution<> dist(min, max);
		return dist(rnd());
	}

	inline float rand(float min, float max) {
		std::uniform_real_distribution<float> dist(min, max);
		return dist(rnd());
	}

	inline double rand(double min, double max) {
		std::uniform_real_distribution<double> dist(min, max);
		return dist(rnd());
	}
}