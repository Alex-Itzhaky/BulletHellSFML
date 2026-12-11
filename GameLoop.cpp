#include "GameLoop.h"
#include "TimeManager.h"
#include "WaveManager.h"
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

void GameLoop::Intro(sf::RenderWindow &window)
{
	waveCount = 0;
	gameState = GameState::Start;
	AudioManager::get().playMusic("Music/theme.ogg");

	introText.setCharacterSize(50);
	introText.setPosition(window.getView().getCenter() - sf::Vector2f(200, 100));
	introText.setFillColor(sf::Color(255, 255, 255));

	waveCounter.setCharacterSize(400);
	waveCounter.setPosition(window.getView().getCenter() - sf::Vector2f(100, 300));
	waveCounter.setFillColor(sf::Color(50, 50, 50));

	deathText.setCharacterSize(50);
	deathText.setPosition(window.getView().getCenter() - sf::Vector2f(200, 100));
	deathText.setFillColor(sf::Color(255, 255, 255));

	restartText.setCharacterSize(50);
	restartText.setPosition(window.getView().getCenter() - sf::Vector2f(120, 20));
	restartText.setFillColor(sf::Color(255, 255, 255));
	WaveManager::GetInstance().SpawnTutorialWave();
}

void GameLoop::WaveTransition()
{
	if (gameState == GameState::Start)
		gameState = GameState::Ongoing;

	waveCount += 1;
	waveCounter.setString(std::to_string(waveCount));
	WaveManager::GetInstance().CreateWave();
	WaveManager::GetInstance().SpawnWave();
}

void GameLoop::GameOver()
{
	gameState = End;
	deathText.setString("Game Over, you reached wave " + std::to_string(waveCount));
	restartText.setString("Press R to restart");
	TimeManager::GetInstance().AdjustTimeScale(0.35f);
	AudioManager::get().stopMusic();
}

void GameLoop::DrawText(sf::RenderWindow &window)
{
	switch (gameState)
	{
	case GameState::Start:
		window.draw(introText);
		break;
	case GameState::Ongoing:
		window.draw(waveCounter);
		break;
	case GameState::End:
		window.draw(deathText);
		window.draw(restartText);
		break;
	}
}

void GameLoop::DrawIntroText(sf::RenderWindow& window)
{
	if (gameState == GameState::Start)
		window.draw(introText);
}

void GameLoop::DrawGameText(sf::RenderWindow& window)
{
	if (gameState == GameState::Ongoing)
		window.draw(waveCounter);
}

void GameLoop::DrawDeathText(sf::RenderWindow& window)
{
	if (gameState == GameState::End)
	{
		window.draw(deathText);
		window.draw(restartText);
	}
}



GameLoop &GameLoop::GetInstance()
{
	static GameLoop instance;
	return instance;
}
