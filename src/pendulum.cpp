#include "pendulum.h"

Pendulum::Pendulum() : Animation("Pendulum") {}

void Pendulum::Init (Context& ctx) {
	len = 0.9 * m;
	radius = 9 * cm;
	damping = 0.f;
	weight.setRadius(radius);
	weight.setFillColor(sf::Color::Blue);
	weight.setOrigin(radius, radius);
	rod.setPosition({ 0.f, 0.f });
	rod.setOrigin({ width / 2.f, 0.f });
	rod.setSize({ width, len });
	rod.setFillColor(sf::Color::Black);
	Reset();
}

void Pendulum::Update (Context& ctx) {
	if (!playing) return;

	float dt = ctx.deltaTime;

	vec2f y = { angle, vel };

	y = RK4(y, dt, [this](const vec2f& v) {
		return vec2f{ v.y,-damping * v.y - g / len * sin(v.x) };
		});

	angle = y.x;
	vel = y.y;

	acc = -g / len * sin(angle);

}


void Pendulum::Draw(Context& ctx) {

	if (ImGui::Button(playing ? "Stop" : "Play")) {
		playing = !playing;
	}
	if (ImGui::Button("Reset")) Reset();
	if (ImGui::SliderAngle("Angle", &angle)) {
		vel = 0.f;
		acc = 0.f;
	}
	ImGui::SliderFloat("Velocity", &vel, -20, 20);
	ImGui::SliderFloat("Acceleration", &acc, -20, 20);
	if (ImGui::SliderFloat("Length", &len, 1 * cm, 2 * m)) {
		rod.setSize({ width, len });
	}
	if (ImGui::SliderFloat("Radius", &radius, 1 * cm, 2 * m)) {
		weight.setRadius(radius);
		weight.setOrigin(radius, radius);
	}
	ImGui::SliderFloat("Damping", &damping, 0.f, 2.f);
	


	pos = len * vec2f{ sin(angle), -cos(angle)};
	rod.setRotation(-angle * 180 / M_PI);
	weight.setPosition(ctx.toScreen(pos));
	ctx.window.draw(rod);
	ctx.window.draw(weight);
}

void Pendulum::HandleEvents(Context& ctx, sf::Event& event) {
	Zoom(ctx, event, 1.1f);
}

void Pendulum::Reset() {
	angle = 0.f;
	vel = 0.f;
	acc = 0.f;
}