#pragma once

#include "main.h"

class SpringPendulum : public Animation {
public:

	sf::RectangleShape rod;
	sf::CircleShape ball;
	double theta{}, theta_d{}, theta_dd{}, r{ 1 }, r_d{}, r_dd{}, l{ 1 }, minL{};
	float radius{}, width{}, k{}, mass{}, springDamping{}, rotationDamping{};
	bool playing = true, dragging = false;

	SpringPendulum() : Animation("Spring Pendulum") {}

	void Init(Context& ctx) override;

	void Draw(Context& ctx) override;

	void Update(Context& ctx) override;

	void HandleEvents(Context& ctx, sf::Event& event) override;

	void VerifyEnergy();

	void Reset();
};


struct Spring {
public:
	sf::VertexArray points;
	float w;
	float maxWidth;
	int n;
	sf::Color color = sf::Color::Black;
	sf::Vector2f pos;
	Spring() {
	}
	void init(int count, float width) {
		n = count;
		w = width;
		maxWidth = w;
		points.resize(2 * n + 10);
		points.setPrimitiveType(sf::PrimitiveType::TriangleStrip);

	}
	void setColor(sf::Color col) {
		color = col;
	}
	void setPosition(float x, float y, double angle) {
		w = std::min(maxWidth, y / (x ));
		//w = maxWidth;
		float dx = x / (n + 2);
		float endW = dx / 2.f, centerY = y / 2.f - maxWidth / 2.f, endY = y - maxWidth;
		points[0].position = { 0,  centerY };
		points[1].position = { 0 , centerY + maxWidth };
		points[2].position = { endW, centerY };
		points[3].position = { endW, centerY + maxWidth };


		for (int i = 1; i <= n + 1; ++i) {
			if (i % 2 == 1) {
				points[2 * i + 2].position = { i * dx, endY };
				points[2 * i + 3].position = { i * dx, endY + w };
			}
			else {
				points[2 * i + 2].position = { i * dx, 0 };
				points[2 * i + 3].position = { i * dx, w };
			}
		}

		points[2 * n + 6].position = { x - endW, centerY };
		points[2 * n + 7].position = { x - endW, centerY + w };
		points[2 * n + 8].position = { x , centerY };
		points[2 * n + 9].position = { x , centerY + w };
		for (int i = 0; i < 2 * n + 10; ++i) {
			points[i].color = color;
			points[i].position = pos + (sf::Vector2f)rtl::rotateRad((vec2f)points[i].position, -angle);
		}

	}
	void Draw(sf::RenderWindow& window) {
		window.draw(points);
	}

};