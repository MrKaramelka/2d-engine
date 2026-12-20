#pragma once
#include "TextureManager.h"
#include "FontManager.h"
#include "AudioManager.h"
#include <filesystem>
#include <string>

// Единый корень ресурсов, без изменения рабочего каталога процесса.
class ResourceManager {
    std::filesystem::path root;
    TextureManager textures;
    FontManager fonts;
public:
    explicit ResourceManager(Renderer& renderer, std::filesystem::path root = {});
    std::filesystem::path Resolve(const std::filesystem::path& path) const;
    const std::filesystem::path& Root() const { return root; }
    bool LoadTexture(const std::string& id, const std::filesystem::path& path);
    SDL_Texture* Texture(const std::string& id, const std::string& fallback = {});
    FontHandle Font(const std::filesystem::path& path, int size);
    bool LoadSound(AudioManager& audio, const std::string& id, const std::filesystem::path& path);
    bool PlayMusic(AudioManager& audio, const std::filesystem::path& path);
    TextureManager& Textures() { return textures; }
    FontManager& Fonts() { return fonts; }
};

