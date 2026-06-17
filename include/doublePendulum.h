#pragma once
#include "main.h"


class DoublePendulum : public Animation {
public:
	double alpha{}, alpha_d{}, alpha_dd{};
	double beta{}, beta_d{}, beta_dd{};
	float len1{}, len2{}, m1{}, m2{}, width{}, r1{}, r2{}, damping{};
	bool playing = true, dragging1 = false, dragging2 = false;

	sf::CircleShape ball1, ball2, origin;
	sf::RectangleShape rod1, rod2;

	DoublePendulum() : Animation("Double Pendulum") {}

	void Init(Context& ctx) override;

	void Update(Context& ctx) override;

	void Draw(Context& ctx) override;

	void HandleEvents(Context& ctx, sf::Event& event) override;

	void VerifyEnergy();

	void Reset();
};