#pragma once
#include <iostream>
#include <SFML/Graphics.hpp>
#include <ImGui-SFML.h>
#include <imgui.h>
#include <cmath>
#include <functional>
#include "vec.h"


extern const float view_height;
static constexpr float mm = 0.001f;
static constexpr float cm = 0.01f;
static constexpr float m = 1.f;
static constexpr float g = 9.8065f;



enum Animations {
	pendulum,
	doublePendulum,
	springPendulum,
	ropePendulum,
	springMass,
	menu,

};


struct Context {
	sf::RenderWindow& window;
	sf::View& view;
	const sf::View& defView;
	float deltaTime = 0.0f;


};

class Animation {
protected:
	std::string name;
public:
	Animation(std::string animName) : name(animName) {}
	virtual ~Animation() = default;
	std::string GetName() const { return name; }

	virtual void Init(Context& ctx) {}
	virtual void HandleEvents(Context& ctx, sf::Event& event) {}
	virtual void Update(Context& ctx) {}
	virtual void Draw(Context& ctx) {}

	void Zoom(Context& ctx,sf::Event& event,float factor = 1.2f, float minZ = 0.90f, float maxZ = 1.8f) {
		if (event.type == sf::Event::MouseWheelScrolled) {
			float delta = event.mouseWheelScroll.delta;
			if (delta > 0.f) {
				factor = 1.f / factor;
			}
			float currZ = ctx.view.getSize().x / ctx.defView.getSize().x;
			currZ *= factor;
			std::cout << currZ << std::endl;
			if(currZ > minZ && currZ < maxZ)
				ctx.view.zoom(factor);
			
			vec2f mousePos = ctx.window.mapPixelToCoords(sf::Mouse::getPosition());
			ctx.window.setView(ctx.view);
		}
	}
	template<typename T>
	rtl::vec<T, 2> toScreen(rtl::vec<T, 2> v) const {
		return { v.x, -v.y };
	}
	double toSFAngle(double angle) { return -angle * 180.0 / M_PI; };

	template <typename T, size_t N, typename F>
	rtl::vec<T, N> RK4(rtl::vec<T, N> y, double dt, F f) {
		using vector = rtl::vec<T, N>;
		vector k1 = f(y);
		vector k2 = f(y + dt / 2 * k1);
		vector k3 = f(y + dt / 2 * k2);
		vector k4 = f(y + dt * k3);
		y += dt / 6 * (k1 + 2 * k2 + 2 * k3 + k4);

		return y;
	}



};