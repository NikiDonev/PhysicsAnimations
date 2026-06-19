#include "springPendulum.h"

void SpringPendulum::Init(Context& ctx)
{

	ctx.view.zoom(4.2);
	ctx.window.setView(ctx.view);
	width = 5 * cm;
	radius = 20 * cm;
	l = 1 * m;
	minL = l / 4;
	k = 40;
	mass = 5;
	rotationDamping = 0.1;
	springDamping = 0.1;
	Reset();

	rod.setPosition({ 0, 0 });
	rod.setFillColor(sf::Color(0xff7aa2FF));
	rod.setOrigin(width / 2, 0);

	ball.setRadius(radius);
	ball.setFillColor(sf::Color(0xe05780FF));
	ball.setOrigin(radius, radius);

}

void SpringPendulum::Update(Context& ctx) {
	if (!playing || dragging) return;

	rtl::vec<double, 4>y = { theta, theta_d, r, r_d };
	y = RK4(y, ctx.deltaTime, [this](const rtl::vec<double, 4>& v) {
		double T = v[0], Td = v[1], R = v[2], Rd = v[3];
		bool u = (r - l > 0);
		double sD = springDamping;
		double K = k;
		if (R < minL) {
			K = 8000;
			sD = 250;
		}
		theta_dd = -(g * sin(T) + 2 * Rd * Td) / R - rotationDamping * Td;
		r_dd = g * cos(T) + R * Td * Td - K * (R - l) / mass - sD * Rd;
		return rtl::vec<double, 4>{Td, theta_dd, Rd, r_dd };
		});

	theta = y[0];
	theta_d = y[1];
	r = y[2];
	r_d = y[3];

}

void SpringPendulum::Draw(Context& ctx) {
	rod.setSize({ width, (float)r });
	rod.setRotation(toSFAngle(theta));
	ball.setPosition(toScreen(vec2f{ (float)r * (float)sin(theta),  -(float)r * (float)cos(theta) }));

	if (ImGui::Button(playing ? "Stop" : "Play")) {
		playing = !playing;
	}
	if (ImGui::Button("Reset")) Reset();

	float f_theta = static_cast<float>(theta);
	if (ImGui::SliderAngle("Angle", &f_theta)) {
		theta = static_cast<double>(f_theta);
	}
	float f_theta_d = static_cast<float>(theta_d);
	if (ImGui::SliderFloat("Angular vel", &f_theta_d, 0.f, 30.f)) {
		theta_d = static_cast<double>(f_theta_d);
	}
	float f_theta_dd = static_cast<float>(theta_dd);
	if (ImGui::SliderFloat("Angular accel", &f_theta_dd, 0.f, 30.f)) {
		theta_dd = static_cast<double>(f_theta_dd);
	}
	float f_r = static_cast<float>(r);
	if (ImGui::SliderFloat("Spring length", &f_r, minL, 30.f)) {
		r = static_cast<double>(f_r);
	}
	float f_r_d = static_cast<float>(r_d);
	if (ImGui::SliderFloat("Spring vel", &f_r_d, 0.f, 30.f)) {
		r_d = static_cast<double>(f_r_d);
	}
	float f_r_dd = static_cast<float>(r_dd);
	if (ImGui::SliderFloat("Spring accel", &f_r_dd, 0.f, 30.f)) {
		r_dd = static_cast<double>(f_r_dd);
	}
	ImGui::SliderFloat("Mass", &mass, 0.1f, 30.f, "%.1f kg");
	ImGui::SliderFloat("Spring coefficient", &k, 0.f, 60.f, "%.3f");
	float f_l = static_cast<float>(l);
	if (ImGui::SliderFloat("Natural length", &f_l, 0.f, 30.f, "%.2f m")) {
		l = static_cast<double>(f_l);
		r = mass * g / k + l;
		minL = l / 4;
	}

	ImGui::SliderFloat("Spring damping", &springDamping, 0.f, 2.f);
	ImGui::SliderFloat("Rotation damping", &rotationDamping, 0.f, 2.f);

	VerifyEnergy();

	//ctx.window.draw(rod);

	Spring spring;
	spring.init(9, 15 * cm);
	vec2f norm = normalized((vec2f)ball.getPosition());
	norm = -0.25 * perp(norm);
	spring.pos = norm;
	spring.setColor(sf::Color(0xff7aa2FF));
	spring.setPosition(r, 0.5, -M_PI_2 + theta);
	spring.Draw(ctx.window);

	ctx.window.draw(ball);
}
void SpringPendulum::HandleEvents(Context& ctx, sf::Event& event) {
	Zoom(ctx, event, 1.2f, 0.5f, 30.f);

	if (event.type == sf::Event::KeyReleased && event.key.code == sf::Keyboard::Space) {
		playing = !playing;
	}


	vec2f mousePos = ctx.window.mapPixelToCoords(sf::Mouse::getPosition(ctx.window));
	bool mousePressed = sf::Mouse::isButtonPressed(sf::Mouse::Button::Left);
	float distance = dist(mousePos, (vec2f)ball.getPosition());

	if (!mousePressed) dragging = false;
	else if (distance <= radius) dragging = true;
	if (dragging) {
		theta = atan2(mousePos.x, mousePos.y);
		r = std::max(minL, length(mousePos));
		theta_d = 0;
		theta_dd = 0;
		r_d = 0;
		r_dd = 0;
	}
}
void SpringPendulum::VerifyEnergy() {
	double K = mass / 2 * (r_d * r_d + r * r * theta_d * theta_d);
	double U = -mass * g * r * cos(theta) + k * (r - l) * (r - l) / 2;
	ImGui::Text("Kinetic Energy:   %.4f J", K);
	ImGui::Text("Potential Energy: %.4f J", U);
	ImGui::Text("Total Energy:     %.4f J", K + U);
}

void SpringPendulum::Reset() {
	theta = 0;
	theta_d = 0;
	theta_dd = 0;
	r = mass * g / k + l;
	r_d = 0;
	r_dd = 0;
}