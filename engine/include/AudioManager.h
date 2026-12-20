#pragma once
#include <SDL_mixer.h>
#include <string>
#include <unordered_map>

class AudioManager {
private:
    bool ready = false;
    Mix_Music* music = nullptr;
    int musicVolume = MIX_MAX_VOLUME / 4;
    int soundVolume = MIX_MAX_VOLUME;
    std::unordered_map<std::string, Mix_Chunk*> sounds;
public:
    AudioManager();
    ~AudioManager();

    AudioManager(const AudioManager&) = delete;
    AudioManager& operator=(const AudioManager&) = delete;

    bool LoadSound(const std::string& id, const std::string& path);
    bool PlaySound(const std::string& id) const;

    bool PlayMusic(const std::string& path);
    bool IsReady() const { return ready; }
    void SetMusicVolume(float ratio);
    void SetSoundVolume(float ratio);
    void StopMusic();
    void PauseMusic();
    void ResumeMusic();
    int PlaySoundChannel(const std::string& id,int loops = 0) const;
    bool StopSoundChannel(int channel);

};