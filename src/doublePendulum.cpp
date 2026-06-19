#include "doublePendulum.h"

void DoublePendulum::Init(Context& ctx) {
	ctx.view.zoom(4.6);
	ctx.window.setView(ctx.view);

	len1 = 1.5 * m;
	len2 = 1.5 * m;
	m1 = 3;
	m2 = 4; 
	width = 6 * cm;
	r1 = std::pow(m1, 0.333f) / 6.f;
	r2 = std::pow(m2, 0.333f) / 6.f;
	damping = 0.1f;

	rod1.setFillColor(sf::Color(0x023047FF));
	rod1.setOrigin({ width / 2.f, 0.f });

	ball1.setFillColor(sf::Color(0xffb703FF));

	rod2.setFillColor(sf::Color::Black);
	rod2.setOrigin({ width / 2.f, 0.f });

	ball2.setFillColor(sf::Color(0x219ebcFF));

	origin.setPosition(0.f, 0.f);
	origin.setRadius(width );
	origin.setOrigin({ width , width });
	origin.setFillColor(sf::Color(0x023047FF));


	Reset();
}

void DoublePendulum::Update(Context& ctx) {
	if (!playing || dragging2) return;

	if (!dragging1) {
		rtl::vec<double, 4> y = { alpha, alpha_d, beta, beta_d };

		y = RK4(y, ctx.deltaTime, [this](const rtl::vec<double, 4>& v) {
			double a = v[0], b = v[2], a_d = v[1], b_d = v[3];
			double A1 = (m1 + m2) * len1 * len1, A2 = m2 * len1 * len2 * cos(a - b);
			double B1 = A2, B2 = m2 * len2 * len2;
			double C1 = -(m1 + m2) * g * len1 * sin(a) - m2 * len1 * len2 * sin(a - b) * b_d * b_d;
			double C2 = -m2 * g * len2 * sin(b) + m2 * len1 * len2 * sin(a - b) * a_d * a_d;
			alpha_dd = (C1 * B2 - C2 * B1) / (A1 * B2 - A2 * B1) - damping * alpha_d;
			beta_dd = (C2 * A1 - C1 * A2) / (A1 * B2 - A2 * B1) - damping * beta_d;
			return rtl::vec<double, 4>{ a_d, alpha_dd, b_d, beta_dd };
			});

		alpha = y[0];
		alpha_d = y[1];
		beta = y[2];
		beta_d = y[3];

	}
	else {
		vec2d y = {beta, beta_d };
		y = RK4(y, ctx.deltaTime, [this](const vec2d& v) {
			beta_dd = - damping * v.y - g / len2 * sin(v.x);
			return vec2d{ v.y,-damping * v.y - g / len2 * sin(v.x) };
			});

		beta = y.x;
		beta_d = y.y;
	}

}

void DoublePendulum::Draw(Context& ctx) {
	if (ImGui::Button(playing ? "Stop" : "Play")) {
		playing = !playing;
	}
	if (ImGui::Button("Reset")) Reset();

	float falpha = static_cast<float>(alpha), fbeta = static_cast<float>(beta);
	if (ImGui::SliderAngle("Angle 1", &falpha)) {
		alpha = static_cast<double>(falpha);
		alpha_d = 0;
		alpha_dd = 0;
		beta_d = 0;
		beta_dd = 0;
	}
	float f_alpha_d = static_cast<float>(alpha_d);
	if (ImGui::SliderFloat("Angular vel 1", &f_alpha_d, -20, 20)) {
		alpha_d = static_cast<double>(f_alpha_d);
	}
	float f_alpha_dd= static_cast<float>(alpha_dd);
	if (ImGui::SliderFloat("Angular accel 1", &f_alpha_dd, -20, 20)) {
		alpha_dd = static_cast<double>(f_alpha_dd);
	}

	if (ImGui::SliderAngle("Angle 2", &fbeta)) {
		beta = static_cast<double>(fbeta);
		alpha_d = 0;
		alpha_dd = 0;
		beta_d = 0;
		beta_dd = 0;
	}
	float f_beta_d = static_cast<float>(beta_d);
	if (ImGui::SliderFloat("Angular vel 2", &f_beta_d, -20, 20)) {
		beta_d = static_cast<double>(f_beta_d);
	}
	float f_beta_dd = static_cast<float>(beta_dd);
	if (ImGui::SliderFloat("Angular accel 2", &f_beta_dd, -20, 20)) {
		beta_dd = static_cast<double>(f_beta_dd);
	}
	ImGui::SliderFloat("Length 1", &len1, 0.1f, 5.f, "%.2f m");
	ImGui::SliderFloat("Length 2", &len2, 0.1f, 5.f, "%.2f m");
	if (ImGui::SliderFloat("Mass 1", &m1, 0.1f, 50.f, "%.1f kg")) r1 = std::pow(m1, 0.333f) / 6.f;
	if (ImGui::SliderFloat("Mass 2", &m2, 0.1f, 50.f, "%.1f kg")) r2 = std::pow(m2, 0.333f) / 6.f;
	ImGui::SliderFloat("Damping", &damping, 0.f, 2.f, "%.2f");

	VerifyEnergy();

	rod1.setPosition({ 0.f , 0.f });
	rod1.setSize({ width, len1 });
	rod1.setRotation(toSFAngle(alpha));
	ball1.setRadius(r1);
	ball1.setOrigin({ ball1.getRadius(), ball1.getRadius() });
	ball1.setPosition(toScreen(vec2f{ len1 * (float)sin(alpha), -len1 * (float)cos(alpha) }));

	rod2.setPosition(ball1.getPosition());
	rod2.setSize({ width, len2 });
	rod2.setRotation(toSFAngle(beta));
	ball2.setRadius(r2);
	ball2.setOrigin({ ball2.getRadius(), ball2.getRadius() });
	ball2.setPosition((vec2f)ball1.getPosition() + toScreen(vec2f{len2 * (float)sin(beta), -len2 * (float)cos(beta)}));

	ctx.window.draw(rod1);
	ctx.window.draw(rod2);
	ctx.window.draw(origin);
	ctx.window.draw(ball1);
	ctx.window.draw(ball2);
}
void DoublePendulum::HandleEvents(Context& ctx, sf::Event& event) {
	Zoom(ctx, event, 1.1f, 0.5f, 30.f);

	if (event.type == sf::Event::KeyReleased && event.key.code == sf::Keyboard::Space) {
		playing = !playing;
	}

	vec2f mousePos = ctx.window.mapPixelToCoords(sf::Mouse::getPosition(ctx.window));
	bool mousePressed = sf::Mouse::isButtonPressed(sf::Mouse::Button::Left);
	
	float distance1 = dist(mousePos, (vec2f)ball1.getPosition());
	if (!mousePressed) dragging1 = false;
	else if (distance1 <= r1 && !dragging2) dragging1 = true;
	if (dragging1) {
		alpha = (double)atan2(mousePos.x, mousePos.y);
		alpha_d = 0;
		alpha_dd = 0;
		//beta_d = 0;
		//beta_dd = 0;
	}

	float distance2 = dist(mousePos, (vec2f)ball2.getPosition());
	if (!mousePressed) dragging2 = false;
	else if (distance2 <= r2 && !dragging1) dragging2 = true;
	if (dragging2) {
		beta = (double)atan2(mousePos.x - ball1.getPosition().x, mousePos.y - ball1.getPosition().y);
		alpha_d = 0;
		alpha_dd = 0;
		beta_d = 0;
		beta_dd = 0;
	}
}

void DoublePendulum::Reset() {
	alpha = 0;
	alpha_d = 0;
	alpha_dd = 0;
	beta = 0;
	beta_d = 0;
	beta_dd = 0;
}
void DoublePendulum::VerifyEnergy() {
	double K1 = 0.5 * (m1 + m2) * len1 * len1 * alpha_d * alpha_d;
	double K2 = 0.5 * m2 * len2 * len2 * beta_d * beta_d;
	double K3 = m2 * len1 * len2 * alpha_d * beta_d * std::cos(alpha - beta);
	double kinetic_energy = K1 + K2 + K3;

	double P1 = -(m1 + m2) * g * len1 * std::cos(alpha);
	double P2 = -m2 * g * len2 * std::cos(beta);
	double potential_energy = P1 + P2;

	double total_energy = kinetic_energy + potential_energy;


	ImGui::Text("Kinetic Energy:   %.4f J", kinetic_energy);
	ImGui::Text("Potential Energy: %.4f J", potential_energy);
	ImGui::Text("Total Energy:     %.4f J", total_energy);
}