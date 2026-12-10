#pragma once
#include <SFML/Audio.hpp>
#include <iostream>
#include <unordered_map>
#include <string>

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
        m_sound.setBuffer(it->second);
        m_sound.play();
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

private:
    AudioManager() : m_sound(m_defaultBuffer) {}

    std::unordered_map<std::string, sf::SoundBuffer> m_buffers;
    sf::SoundBuffer m_defaultBuffer;
    sf::Sound m_sound;
};