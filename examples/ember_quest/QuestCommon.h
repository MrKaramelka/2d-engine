#pragma once
#include "Application.h"
#include <array>
#include <cmath>
#include <memory>
#include <string>
#include <unordered_map>

namespace ember {
// Настройки игры, состояние и общие функции.
inline constexpr int W = 1280, H = 720, T = 48, COLS = 50, ROWS = 34, MAX_HP = 120;
inline const SDL_Color gold{239, 193, 112, 255}, ink{24, 24, 34, 245};
inline const std::array<std::string, 4> names = {"Зелёные равнины", "Город Вальден", "Заброшенный замок",
                                                 "Логово дракона"};
inline const std::array<std::string, 5> blades = {"Старый меч", "Железный меч", "Стальной меч", "Рунный меч",
                                                  "Огненный меч"};
inline const std::array<std::string, 5> armors = {"Без брони", "Кожаная броня", "Кольчуга", "Рунные латы",
                                                  "Драконьи латы"};
inline const std::array<int, 5> damage = {12, 22, 33, 46, 65}, defense = {0, 3, 6, 9, 13};

// Формирует относительный путь к игровому ресурсу.
inline std::string Asset(const std::string& n) {
    return "ember_assets/" + n;
}

// Преобразует индекс главы в ее строковый идентификатор.
inline std::string LevelKey(int n) {
    return "level" + std::to_string(n + 1);
}

// Переводит координаты тайла в мировые координаты центра клетки.
inline Vec2 Cell(int x, int y) {
    return {x * T + T / 2.0f, y * T + T / 2.0f};
}

// Возвращает геометрический центр игрового объекта.
inline Vec2 Center(const GameObject& o) {
    return {o.position.x + o.width / 2.0f, o.position.y + o.height / 2.0f};
}

// Вычисляет евклидово расстояние между двумя точками в пикселях.
inline float Dist(Vec2 a, Vec2 b) {
    return std::hypot(a.x - b.x, a.y - b.y);
}

// Рисует заполненный прямоугольник заданным цветом и прозрачностью.
inline void Fill(Renderer& r, SDL_Rect b, SDL_Color c) {
    r.DrawRect(b.x, b.y, b.w, b.h, c.r, c.g, c.b, c.a);
}

// Рисует темную панель интерфейса с рамкой.
inline void Panel(Renderer& r, SDL_Rect b) {
    Fill(r, b, ink);
    r.DrawOutline(b, {114, 98, 91, 255});
}

// Воспроизводит звуковой эффект по имени, если аудиосистема доступна.
inline void Sound(EngineContext& c, const std::string& n) {
    if (c.audio) {
        c.audio->PlaySound(n);
    }
}

// Возвращает указатель на ранее загруженную текстуру.
inline SDL_Texture* Tex(EngineContext& c, const std::string& id) {
    return c.resources.Texture(id);
}

// Рисует квадратную иконку заданного размера в экранных координатах.
inline void Icon(EngineContext& c, const std::string& id, int x, int y, int size) {
    c.renderer.DrawTexture(Tex(c, id), x, y, size, size);
}

// Переносимые между главами характеристики игрока и накопленные предметы.
struct Progress {
    int sword = 0, armor = 0, coins = 0, potions = 2, hp = MAX_HP, kills = 0;
};

// Состояние прохождения, контрольная точка и флаги тестирования.
struct Campaign {
    Progress current, checkpoint;
    int level = 0;
    bool test = false, failed = false, finished = false;
};

// Кэш текстовых элементов, чтобы не создавать TextLabel каждый кадр.
class Labels {
    std::unordered_map<std::string, std::unique_ptr<TextLabel>> cache;

  public:

    // Находит или создает текстовый элемент, изменяет текст и рисует его.
    void Draw(EngineContext& c, const std::string& id, const std::string& text, int x, int y, int size = 18,
              int maxWidth = 0) {
        auto it = cache.find(id);
        if (it == cache.end()) {
            it = cache
                     .emplace(id, std::make_unique<TextLabel>(c.renderer,
                                                              c.resources.Font(Asset("font.ttf"), size)))
                     .first;
        }
        it->second->SetText(text);
        if (maxWidth > 0) {
            it->second->DrawFit({x, y, maxWidth, size + 5});
        } else {
            it->second->Draw(x, y);
        }
    }
};

// Идентификатор противника, базовый урон и признак босса.
struct Enemy {
    std::uint64_t id;
    int attack;
    bool boss;
};

// Ссылка на ловушку и смещение ее таймера.
struct Trap {
    GameObject* object;
    float phase;
};

// Координаты клетки в тайлах.
struct Site {
    int x, y;
};

// Координаты дверей, комнат, экипировки и ключей по главам.
inline const std::array<Site, 4> mainDoor = {Site{36, 20}, Site{37, 20}, Site{38, 20}, Site{39, 20}},
                                 sideDoor = {Site{15, 21}, Site{12, 21}, Site{15, 22}, Site{15, 22}},
                                 mainLoot = {Site{41, 26}, Site{41, 26}, Site{42, 27}, Site{43, 27}},
                                 sideLoot = {Site{16, 26}, Site{13, 26}, Site{16, 27}, Site{16, 27}},
                                 swordSite = {Site{7, 10}, Site{24, 9}, Site{7, 6}, Site{20, 13}},
                                 armorSite = {Site{23, 17}, Site{25, 22}, Site{25, 10}, Site{26, 20}},
                                 keySite = {Site{25, 9}, Site{24, 26}, Site{35, 8}, Site{42, 12}},
                                 secondKey = {Site{12, 19}, Site{10, 19}, Site{8, 20}, Site{10, 19}};

} // namespace ember
