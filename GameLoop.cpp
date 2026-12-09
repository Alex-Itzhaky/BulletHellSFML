#include "GameLoop.h"
#include "TimeManager.h"
#include <iostream>

GameLoop::GameLoop()
{
	gameState = Start;
	waveCount = 0;

	if (!font.openFromFile("external/fonts/Pixelletters.ttf"))
	{
	std::cerr << "Wher font" << std::endl;
	}
}

void GameLoop::Intro(sf::RenderWindow& window)
{
	gameState = Ongoing;

	introText.setCharacterSize(50);
	introText.setPosition(window.getView().getCenter() - sf::Vector2f(200, 200));
	introText.setFillColor(sf::Color(200, 200, 200));

	waveCounter.setCharacterSize(200);
	waveCounter.setPosition(window.getView().getCenter());
	waveCounter.setFillColor(sf::Color(50, 50, 50));

	deathText.setCharacterSize(50);
	deathText.setPosition(window.getView().getCenter() - sf::Vector2f(200, 200));
	deathText.setFillColor(sf::Color(200, 200, 200));

	//call first wave from waveManager
}

void GameLoop::WaveTransition()
{
	waveCount += 1;
	waveCounter.setString(std::to_string(waveCount));
	//call next wave from waveManager
}

void GameLoop::GameOver()
{
	gameState = End;
	deathText.setString("Game Over, you reached wave" + std::to_string(waveCount));
	TimeManager::GetInstance().AdjustTimeScale(0.35);
}

void GameLoop::DrawText(sf::RenderWindow& window)
{
	switch (gameState)
	{
	case Start:
		window.draw(introText);
	break;
	case Ongoing:
		window.draw(waveCounter);
	break;
	case End:
		window.draw(deathText);
	break;

	}
}

GameLoop& GameLoop::GetInstance()
{
	static GameLoop instance;
	return instance;
}


