# pragma once
#include <memory> // std::shared_ptr
#include <engine/game_object.h>
#include <engine/level.h>

namespace engine {
	typedef std::vector<std::shared_ptr<GameObject>> GameObjects;


	
	class Scene {
	public:
		Scene() = default;

		template<typename GameObjectType>
		std::shared_ptr<GameObjectType> spawnGameObject(const sf::Vector2f& position, float rotation, sf::Vector2f size, const sf::Texture& texture)
		{
			auto gameObject = std::make_shared<GameObjectType>(position, rotation, size, texture);
			_gameObjects.push_back(gameObject);
			return gameObject;
		}

		void destroy(const std::shared_ptr<GameObject>& gameObject)
		{
			std::erase(_gameObjects, gameObject);
		}

		Level& getLevel()
		{
			return _level;
		}

		GameObjects& getGameObjects()
		{
			return _gameObjects;
		}

	private:
		Level _level;
		GameObjects _gameObjects;
	};
}
