#pragma once
#include "main.h"

class Pendulum : public Animation {
public:
	sf::CircleShape weight;
	sf::RectangleShape rod;
	vec2f pos{};
	float angle{}, vel{}, acc{};
	float len{}, radius{}, width = 2 * cm, damping;
	bool playing = true;


	Pendulum();
	void Init(Context& ctx) override;

	void Update(Context& ctx) override;

	void Draw(Context& ctx) override;

	void HandleEvents(Context& ctx, sf::Event& event) override;

	void Reset();
};







class DoublePendulum : public Animation {
public:
	DoublePendulum() : Animation("Double Pendulum") {}
	void Init(Context& ctx) override;
};
class SpringMass : public Animation {
public:
	SpringMass() : Animation("Spring Mass") {}
	void Init(Context& ctx) override {

		std::cout << "This is a spring mass" << std::endl;
	}
};