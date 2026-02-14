#pragma once
#include <SFML/Audio.hpp>
#include <vector>

class AudioSystem {
public:
    sf::Music backgroundMusic;
    std::vector<sf::SoundBuffer> soundBuffers;
    std::vector<sf::Sound> activeSounds;
    
    bool init();
    void playBackground();
    void stopBackground();
    void playSound(int index);
    void update();
    void shutdown();
};
