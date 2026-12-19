#pragma once
#include <engine/sfml_renderer.h>
#include <engine/scene.h>
#include <string>

namespace engine
{
	class Application {
	public:
		Application(const std::string& windowTitle, int screenSizeX, int screenSizeY)
		: _renderer(windowTitle, screenSizeX, screenSizeY), _scene()
		{
		}

		void run();

		void quit()
		{
			_isRunning = false;
		}

	protected:
		virtual void update(Scene& scene, float deltaTime) = 0;
		virtual void render(Scene& scene, SFMLRenderer& renderer) = 0;
		
		SFMLRenderer& getRenderer()
		{
			return _renderer;
		}

		void clearScreen(const sf::Color& color)
		{
			_renderer.clearScreen(color);
		}
		
		SFMLRenderer _renderer = SFMLRenderer("Default", 800, 600);
		Scene _scene;

	private:
		bool _isRunning;
	};
}
