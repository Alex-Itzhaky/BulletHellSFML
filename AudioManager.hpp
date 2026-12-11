#pragma once
#include <SFML/Audio.hpp>
#include <array>
#include <filesystem>
#include <iostream>
#include <list>
#include <random>
#include <string>
#include <unordered_map>

class AudioManager
{
public:
    static AudioManager &get()
    {
        static AudioManager instance;
        return instance;
    }

    AudioManager(const AudioManager &) = delete;
    AudioManager &operator=(const AudioManager &) = delete;

    // loader
    bool load(const std::string &name, const std::string &path)
    {
        if (!m_buffers[name].loadFromFile(path))
        {
            m_buffers.erase(name);
            std::cerr << "AudioManager: impossible to load file '" << path << "'\n";
            return false;
        }
        return true;
    }

    // play the sound
    void play(const std::string &name)
    {
        auto it = m_buffers.find(name);
        if (it == m_buffers.end())
        {
            std::cerr << "AudioManager: file not found '" << name << "'\n";
            return;
        }
        static constexpr std::array<float, 4> pitches = {0.9f, 0.95f, 1.05f, 1.1f};
        static std::mt19937 rng{std::random_device{}()};
        std::uniform_int_distribution<std::size_t> dist(0, pitches.size() - 1);

        m_activeSounds.remove_if([](const sf::Sound &s)
                                 { return s.getStatus() == sf::Sound::Status::Stopped; });

        constexpr std::size_t maxConcurrentSounds = 64;
        if (m_activeSounds.size() >= maxConcurrentSounds)
            m_activeSounds.pop_front();

        sf::Sound &sound = m_activeSounds.emplace_back(it->second);
        sound.setPitch(pitches[dist(rng)]);
        sound.play();
    }

    void playMusic(const std::string &path)
    {
        if (!m_music.openFromFile(path))
        {
            std::cout << "Pas de musiques" << '\n';
            return;
        }
        m_music.setLooping(true);
        m_music.setVolume(40.f);
        m_music.play();
    }

    void loadAllFromFolder(const std::string &folderPath)
    {
        for (const auto &entry : std::filesystem::directory_iterator(folderPath))
        {
            if (entry.is_regular_file())
            {
                std::string name = entry.path().stem().string();
                load(name, entry.path().string());
            }
        }
    }

    void stopMusic()
    {
        m_music.stop();
    }

private:
    AudioManager() = default;
    sf::Music m_music;

    std::unordered_map<std::string, sf::SoundBuffer> m_buffers;
    std::list<sf::Sound> m_activeSounds;
};