#include "ResourceManager.h"
#include <SDL_filesystem.h>
#include <stdexcept>
#include <utility>

// Настраивает корневой путь и менеджеры ресурсов.
ResourceManager::ResourceManager(Renderer& renderer, std::filesystem::path path)
    : root(std::move(path)), textures(&renderer) {
    if (root.empty()) {
        char* base = SDL_GetBasePath();
        if (base) {
            root = std::filesystem::u8path(base);
            SDL_free(base);
        } else
            root = std::filesystem::current_path();
    }

    root = std::filesystem::absolute(root).lexically_normal();
}

// Преобразует путь ресурса в путь относительно корня.
std::filesystem::path ResourceManager::Resolve(const std::filesystem::path& path) const {
    return (path.is_absolute() ? path : root / path).lexically_normal();
}

// Загружает текстуру из каталога ресурсов.
bool ResourceManager::LoadTexture(const std::string& id, const std::filesystem::path& path) {
    return textures.Load(id, Resolve(path).u8string());
}

// Возвращает текстуру по ключу с запасным вариантом.
SDL_Texture* ResourceManager::Texture(const std::string& id, const std::string& fallback) {
    auto* texture = textures.Get(id);
    return texture || fallback.empty() ? texture : textures.Get(fallback);
}

// Получает шрифт заданного размера.
FontHandle ResourceManager::Font(const std::filesystem::path& path, int size) {
    return fonts.Load(Resolve(path), size);
}

// Загружает звук через аудиоменеджер.
bool ResourceManager::LoadSound(AudioManager& audio, const std::string& id,
                                const std::filesystem::path& path) {
    return audio.LoadSound(id, Resolve(path).u8string());
}

// Запускает музыку из каталога ресурсов.
bool ResourceManager::PlayMusic(AudioManager& audio, const std::filesystem::path& path) {
    return audio.PlayMusic(Resolve(path).u8string());
}
