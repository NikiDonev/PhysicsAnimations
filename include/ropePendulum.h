#pragma once

#include "main.h"

class RopePendulum : public Animation {
public:
	sf::RectangleShape rod;
	sf::CircleShape ball;
	double theta{}, theta_d{}, theta_dd{}, r{ 1 }, r_d{}, r_dd{}, l{ 1 };
	float radius{}, width{}, k{}, mass{}, springDamping{}, rotationDamping{};
	bool playing = true, dragging = false;

	RopePendulum() : Animation("Rope Pendulum") {}

	void Init(Context& ctx) override;

	void Draw(Context& ctx) override;

	void Update(Context& ctx) override;

	void HandleEvents(Context& ctx, sf::Event& event) override;

	void VerifyEnergy();

	void Reset();
};
