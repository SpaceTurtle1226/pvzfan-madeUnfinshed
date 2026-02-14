#include "AudioSystem.hpp"

bool AudioSystem::init() {
    // Initialize audio system
    return true;
}

void AudioSystem::playBackground() {
    // backgroundMusic.play();
}

void AudioSystem::stopBackground() {
    // backgroundMusic.stop();
}

void AudioSystem::playSound(int index) {
    if (index >= 0 && index < static_cast<int>(soundBuffers.size())) {
        sf::Sound sound(soundBuffers[index]);
        sound.play();
        activeSounds.push_back(sound);
    }
}

void AudioSystem::update() {
    // Clean up finished sounds
    activeSounds.erase(
        std::remove_if(activeSounds.begin(), activeSounds.end(),
            [](const sf::Sound& s) { return s.getStatus() == sf::Sound::Stopped; }),
        activeSounds.end()
    );
}

void AudioSystem::shutdown() {
    stopBackground();
    activeSounds.clear();
    soundBuffers.clear();
}
