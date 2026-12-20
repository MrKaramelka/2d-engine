#include "AudioManager.h"
#include <iostream>
#include <algorithm>
#include <cmath>

AudioManager::AudioManager() {
    ready = Mix_OpenAudio(44100, MIX_DEFAULT_FORMAT, 2, 2048) == 0;

    if (!ready) {
        std::cerr << "Mix_OpenAudio Error: " << Mix_GetError() << '\n';
    }
}

AudioManager::~AudioManager() {
    if (!ready) {
        return;
    }

    Mix_HaltChannel(-1);

    for (const auto& sound : sounds) {
        Mix_FreeChunk(sound.second);
    }

    if (music) {
        Mix_HaltMusic();
        Mix_FreeMusic(music);
    }

    Mix_CloseAudio();
}

bool AudioManager::LoadSound(const std::string& id, const std::string& path) {
    if (!ready) {
        return false;
    }

    if (sounds.find(id) != sounds.end()) {
        return true;
    }

    Mix_Chunk* sound = Mix_LoadWAV(path.c_str());
    if (!sound) {
        std::cerr << "Failed to load sound " << path << ": " << Mix_GetError() << '\n';
        return false;
    }

    Mix_VolumeChunk(sound,soundVolume);
    sounds.emplace(id, sound);
    return true;
}

bool AudioManager::PlaySound(const std::string& id) const {
    auto sound = sounds.find(id);
    if (sound == sounds.end()) {
        return false;
    }

    return Mix_PlayChannel(-1, sound->second, 0) >= 0;
}

bool AudioManager::PlayMusic(const std::string& path) {
    if (!ready) {
        return false;
    }

    Mix_Music* track = Mix_LoadMUS(path.c_str());
    if (!track) {
        std::cerr << "Failed to load music " << path << ": " << Mix_GetError() << '\n';
        return false;
    }

    Mix_VolumeMusic(musicVolume);

    if (Mix_PlayMusic(track, -1) != 0) {
        std::cerr << "Failed to play music: " << Mix_GetError() << '\n';
        Mix_FreeMusic(track);
        return false;
    }

    if(music) {
        Mix_FreeMusic(music);
    }

    music = track;
    return true;
}
void AudioManager::SetMusicVolume(float ratio) {
    if(!std::isfinite(ratio))return;
    musicVolume=int(std::clamp(ratio,0.0f,1.0f)*MIX_MAX_VOLUME);
    if(ready)Mix_VolumeMusic(musicVolume);
}
void AudioManager::SetSoundVolume(float ratio) {
    if(!std::isfinite(ratio))return;
    soundVolume=int(std::clamp(ratio,0.0f,1.0f)*MIX_MAX_VOLUME);
    if(ready)for(auto& entry:sounds)Mix_VolumeChunk(entry.second,soundVolume);
}
void AudioManager::StopMusic(){if(ready)Mix_HaltMusic();}
void AudioManager::PauseMusic(){if(ready)Mix_PauseMusic();}
void AudioManager::ResumeMusic(){if(ready)Mix_ResumeMusic();}
int AudioManager::PlaySoundChannel(const std::string& id,int loops) const {
    auto it=sounds.find(id);return ready&&it!=sounds.end()?Mix_PlayChannel(-1,it->second,loops):-1;
}
bool AudioManager::StopSoundChannel(int channel){return ready&&channel>=0&&Mix_HaltChannel(channel)==0;}
