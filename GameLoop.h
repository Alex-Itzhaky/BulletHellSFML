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
	void Intro(sf::RenderWindow &window);
	void WaveTransition();
	void GameOver();
	void DrawText(sf::RenderWindow &window);
	void DrawIntroText(sf::RenderWindow& window);
	void DrawGameText(sf::RenderWindow& window);
	void DrawDeathText(sf::RenderWindow& window);

	sf::Font font;

	int waveCount;
	GameState gameState = Start;

	sf::Text introText{font, "Eliminate the enemy.", 24};
	sf::Text waveCounter{font, "0", 120};
	sf::Text deathText{font, "Game Over.", 48};
	sf::Text restartText{font, "Press R to restart.", 52};

	static GameLoop &GetInstance();
};
