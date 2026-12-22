#include "TextureManager.h"

// Сохраняет указатель на рендерер.
TextureManager::TextureManager(Renderer* renderer) : renderer(renderer) {
}

// Освобождает загруженные SDL-текстуры.
TextureManager::~TextureManager() {
    for (auto& pair : textures) {
        SDL_DestroyTexture(pair.second);
    }

    textures.clear();
}

// Загружает текстуру и регистрирует её по ключу.
bool TextureManager::Load(const std::string& id, const std::string& path) {
    // Если текстура с таким именем уже есть, не грузим её второй раз
    if (textures.find(id) != textures.end()) {
        return true;
    }
    // если нету текстуры
    SDL_Texture* tex = renderer ? renderer->LoadTexture(path) : nullptr;
    if (tex) {
        textures[id] = tex;
        return true;
    }

    return false;
}

// Возвращает текстуру по строковому ключу.
SDL_Texture* TextureManager::Get(const std::string& id) {
    // ищем текстуру
    if (textures.find(id) != textures.end()) {
        return textures[id];
    }

    return nullptr;
}
