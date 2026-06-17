#include "pendulum.h"


void Pendulum::Init (Context& ctx) {
	len = 0.8 * m;
	radius = 9 * cm;
	damping = 0.1f;
	weight.setRadius(radius);
	weight.setFillColor(sf::Color(0x219ebcFF));
	weight.setOrigin(radius, radius);
	rod.setPosition({ 0.f, 0.f });
	rod.setOrigin({ width / 2.f, 0.f });
	rod.setSize({ width, len });
	rod.setFillColor(sf::Color(0x023047FF));
	origin.setRadius(2 * cm);
	origin.setFillColor(sf::Color(0x023047FF));
	origin.setOrigin(2 * cm, 2 * cm);
	Reset();
}

void Pendulum::Update (Context& ctx) {
	if (!playing || dragging) return;

	float dt = ctx.deltaTime;

	vec2f y = { angle, vel };

	y = RK4(y, dt, [this](const vec2f& v) {
		return vec2f{ v.y,-damping * v.y - g / len * sin(v.x) };
		});

	angle = y.x;
	vel = y.y;

	acc =- damping * vel -g / len * sin(angle);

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
	if (ImGui::SliderFloat("Length", &len, 1 * cm, 2 * m, "%.2f m")) {
		rod.setSize({ width, len });
	}
	if (ImGui::SliderFloat("Radius", &radius, 1 * cm, 2 * m, "%.2f m")) {
		weight.setRadius(radius);
		weight.setOrigin(radius, radius);
	}
	ImGui::SliderFloat("Damping", &damping, 0.f, 2.f);
	


	pos = len * vec2f{ sin(angle), -cos(angle)};
	rod.setRotation(toSFAngle(angle));
	weight.setPosition(toScreen(pos));
	ctx.window.draw(rod);
	ctx.window.draw(weight);
	ctx.window.draw(origin);
}

void Pendulum::HandleEvents(Context& ctx, sf::Event& event) {
	Zoom(ctx, event, 1.1f);

	if (event.type == sf::Event::KeyReleased && event.key.code == sf::Keyboard::Space) {
		playing = !playing;
	}

	vec2f mousePos = ctx.window.mapPixelToCoords(sf::Mouse::getPosition(ctx.window));
	bool mousePressed = sf::Mouse::isButtonPressed(sf::Mouse::Button::Left);
	float distance = dist(mousePos, (vec2f)weight.getPosition());

	if (!mousePressed) dragging = false;
	else if (distance <= radius) dragging = true;
	if (dragging) {
		angle = atan2(mousePos.x, mousePos.y);
		vel = 0;
		acc = 0;
	}
		
	
}

void Pendulum::Reset() {
	angle = 0.f;
	vel = 0.f;
	acc = 0.f;
}