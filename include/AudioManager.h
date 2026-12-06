#pragma once
#include <SDL_mixer.h>
#include <string>
#include <unordered_map>

class AudioManager {
private:
    bool ready = false;
    Mix_Music* music = nullptr;
    std::unordered_map<std::string, Mix_Chunk*> sounds;
public:
    AudioManager();
    ~AudioManager();

    AudioManager(const AudioManager&) = delete;
    AudioManager& operator=(const AudioManager&) = delete;

    bool LoadSound(const std::string& id, const std::string& path);
    bool PlaySound(const std::string& id) const;

    bool PlayMusic(const std::string& path);
};