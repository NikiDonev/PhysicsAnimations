#include <memory>
#include <functional>
#include "main.h"
#include "pendulum.h"
#include "doublePendulum.h"
#include "springPendulum.h"
#include "ropePendulum.h"

const float view_height = 800.0f;
const float minH = 4.f;


int state = Animations::menu;

void ResizeView(sf::RenderWindow& window, sf::View& view)
{
	view.setSize({ minH, (float)window.getSize().y / (float)window.getSize().x * minH });
	window.setView(view);
}


int main() {

	sf::RenderWindow window(sf::VideoMode(view_height * 2, view_height), "Physics", sf::Style::Close | sf::Style::Titlebar
		| sf::Style::Resize);
	sf::View view(sf::Vector2f(view_height, view_height / 2), sf::Vector2f(2 * view_height, view_height));
	view.setCenter(0, 0);
	view.zoom(1 / 400.f);
	window.setView(view);
	if (!ImGui::SFML::Init(window)) return -1;
	sf::View defView(sf::Vector2f(view_height, view_height / 2), sf::Vector2f(2 * view_height, view_height));
	defView.setCenter(0, 0);
	defView.zoom(1 / 400.f);
	Context ctx{ window, view, defView};


	std::vector<std::unique_ptr<Animation>>animations;
	animations.push_back(std::make_unique<Pendulum>());
	animations.push_back(std::make_unique<DoublePendulum>());
	animations.push_back(std::make_unique<SpringPendulum>());
	animations.push_back(std::make_unique<RopePendulum>());
		

	sf::Clock clock;
	while (window.isOpen()){
		ctx.deltaTime = clock.restart().asSeconds();
		if (ctx.deltaTime > 1.0f / 20.0f)
			ctx.deltaTime = 1.0f / 20.0f;

		sf::Event event;
		while (window.pollEvent(event)) {
			ImGui::SFML::ProcessEvent(window, event);

			switch (event.type)
			{
			case event.Closed:
				window.close();
				break;
			case event.Resized:
				ResizeView(ctx.window, ctx.view);
				break;

			}
			if(state != menu) 
				animations[state]->HandleEvents(ctx, event);
		}
		ImGui::SFML::Update(ctx.window, sf::seconds(ctx.deltaTime));

		ImGui::Begin("Physics", nullptr, ImGuiWindowFlags_NoCollapse);

		if (state == menu) {
			for (int i = 0; i < animations.size(); ++i) {
				if (ImGui::Button(animations[i]->GetName().c_str())) {
					state = i;
					animations[i]->Init(ctx);
				}
			}

		}
		else {
			if (ImGui::Button("Back")) {
				state = menu;
				ctx.view = ctx.defView;
				ctx.window.setView(ctx.view);
			}
		}



		ctx.window.clear(sf::Color::White);
		if (state >= 0 && state < animations.size()) {
			animations[state]->Update(ctx);
			animations[state]->Draw(ctx);
		}

		ImGui::End();


		ImGui::SFML::Render(ctx.window);
		ctx.window.display();
	}
	ImGui::SFML::Shutdown();

	return 0;
}