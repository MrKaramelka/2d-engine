#pragma once
#include "Renderer.h"
#include <SDL.h>
#include <string>
#include <unordered_map>

class TextureManager {
private:
    Renderer* renderer; // Указатель на рендерер, чтобы уметь загружать текстуры
    // Хранилище. Ключ - имя (строка), Значение - сама текстура
    std::unordered_map<std::string, SDL_Texture*> textures;
public:
    TextureManager(Renderer* renderer);

    ~TextureManager();
    TextureManager(const TextureManager&) = delete;
    TextureManager& operator=(const TextureManager&) = delete;

    bool Load(const std::string& id, const std::string& path);

    SDL_Texture* Get(const std::string& id);
};