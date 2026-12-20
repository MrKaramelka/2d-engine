#pragma once
#include <SDL_ttf.h>
#include <memory>
#include <filesystem>
#include <map>
#include <utility>

// Шрифт остаётся жив, пока хотя бы одна надпись хранит ссылку.
using FontHandle = std::shared_ptr<TTF_Font>;
class FontManager {
    std::map<std::pair<std::filesystem::path, int>, std::weak_ptr<TTF_Font>> cache;
public:
    FontHandle Load(const std::filesystem::path& path, int size);
    void CollectUnused();
};

