#include "FontManager.h"

// Загружает шрифт или возвращает существующий ресурс из кэша.
FontHandle FontManager::Load(const std::filesystem::path& path, int size) {
    if (size <= 0)
        return {};
    auto key = std::make_pair(path.lexically_normal(), size);
    auto it = cache.find(key);
    if (it != cache.end())
        if (auto font = it->second.lock())
            return font;
    // Каждому открытому шрифту соответствует собственная ссылка на SDL_ttf.
    if (TTF_Init() != 0)
        return {};
    auto* raw = TTF_OpenFont(path.u8string().c_str(), size);
    if (!raw) {
        TTF_Quit();
        return {};
    }

    FontHandle font(raw, [](TTF_Font* f) {
        TTF_CloseFont(f);
        TTF_Quit();
    });
    cache[key] = font;
    return font;
}

// Удаляет записи о шрифтах, которые больше не используются.
void FontManager::CollectUnused() {
    for (auto it = cache.begin(); it != cache.end();)
        if (it->second.expired())
            it = cache.erase(it);
        else
            ++it;
}
