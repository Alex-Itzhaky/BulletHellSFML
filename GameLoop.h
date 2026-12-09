#pragma once
#include <SFML/Graphics.hpp>

enum GameState
{
	Start,
	Ongoing,
	End
};

class GameLoop
{
	public:
		GameLoop();
		void Intro(sf::RenderWindow& window);
		void WaveTransition();
		void GameOver();
		void DrawText(sf::RenderWindow& window);

		sf::Font font; 
	
		float waveCount;
		GameState gameState = Start;

		sf::Text introText{font, "Eliminate the enemy.", 24 };
		sf::Text waveCounter{ font, "0", 120 };
		sf::Text deathText{ font, "Game Over.", 48 };

		static GameLoop& GetInstance();
};

