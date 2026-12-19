#include <engine/application.h>

namespace engine {
	void Application::run()
	{
		_isRunning = true;
		
		sf::Clock clock;

		while (_isRunning && _renderer.beginFrame()) {
			// Lasketaan delta time
			float deltaTime = clock.restart().asSeconds();

			// Tapahtumien käsittely (ikkunan sulkeminen)
			sf::Event event;
			while (_renderer.getWindow().pollEvent(event)) {
				if (event.type == sf::Event::Closed) {
					_renderer.getWindow().close();
				}
			}

			// Päivitetään peli
			update(_scene, deltaTime);

			// Renderöidään ikkuna
			render(_scene, _renderer);	
			
			_renderer.endFrame();
		}
	}
}
