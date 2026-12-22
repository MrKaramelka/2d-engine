#include "QuestScene.h"

namespace ember {
// Наполнение карты предметами, декорациями и персонажами.
void QuestScene::MakeWorld(EngineContext& c) {
    // Общие для глав находки: экипировка, ключи, зелья и монеты.
    auto sword = swordSite[level], armor = armorSite[level], key = keySite[level], key2 = secondKey[level];
    Loot(c, "sword" + std::to_string(level + 1), sword.x, sword.y);
    Loot(c, "armor" + std::to_string(level + 1), armor.x, armor.y);
    Loot(c, "potion", 12, 16);
    Loot(c, "potion", 29, 16);
    Loot(c, "potion", 44, 16);
    for (auto pt : std::array<Site, 7>{Site{6, 14}, Site{14, 16}, Site{19, 17}, Site{25, 16}, Site{33, 16},
                                       Site{43, 16}, Site{45, 15}}) {
        Loot(c, "coin", pt.x, pt.y);
    }

    // Каждой запертой двери соответствует ровно один ключ.
    gate = DoorWithKey(c, mainDoor[level], key, true);
    bonusGate = DoorWithKey(c, sideDoor[level], key2, false);

    // Дополнительная запертая комната с наградой.
    Site bonus = sideLoot[level];
    Loot(c, "potion", bonus.x, bonus.y);
    for (int i = 0; i < 3; i++) {
        Loot(c, "coin", bonus.x - 2 + i, bonus.y + 1);
    }

    // Основная комната с печатью; в финальной главе печать оставляет дракон.
    Site main = mainLoot[level];
    if (level != 3) {
        Loot(c, "seal", main.x, main.y);
    }

    Loot(c, "potion", main.x - 2, main.y + 1);
    Loot(c, "coin", main.x - 1, main.y - 2);
    Loot(c, "coin", main.x + 1, main.y - 2);

    // Создаем выход и выбираем уникальное наполнение главы.
    exit = Prop(c, "portal", 47, 16, 56, 56, false, 0);
    switch (level) {
    case 0:
        BuildPlains(c);
        break;
    case 1:
        BuildTown(c);
        break;
    case 2:
        BuildCastle(c);
        break;
    case 3:
        BuildLair(c);
        break;
    }
}

// Наполняет равнины деревьями, домами, кустами, животными, слизнями и находками.
void QuestScene::BuildPlains(EngineContext& c) {
    // Деревья с коллайдером у ствола.
    for (auto pt : std::array<Site, 24>{Site{2, 4},   Site{5, 3},   Site{8, 5},   Site{12, 3},  Site{24, 3},
                                        Site{28, 5},  Site{32, 4},  Site{36, 5},  Site{45, 4},  Site{46, 8},
                                        Site{4, 10},  Site{11, 10}, Site{23, 11}, Site{29, 10}, Site{36, 11},
                                        Site{44, 12}, Site{5, 23},  Site{8, 28},  Site{2, 29},  Site{23, 23},
                                        Site{28, 29}, Site{46, 27}, Site{29, 31}, Site{46, 31}}) {
        Decor(c, "tree", pt, 72, 96, true, {27, 66, 21, 24});
    }

    // Небольшие домики с твердым основанием.
    for (Site site : {Site{4, 5}, {11, 6}, {31, 7}, {43, 7}, {6, 25}, {25, 28}, {5, 12}, {11, 19}}) {
        Decor(c, "cottage", site, 100, 84, true, {10, 32, 80, 48});
    }

    // Кустарники как декорации без коллизий.
    for (Site site : {Site{4, 12},
                      {9, 20},
                      {18, 7},
                      {22, 6},
                      {30, 12},
                      {38, 9},
                      {45, 20},
                      {24, 31},
                      {7, 30},
                      {29, 22},
                      {19, 11},
                      {13, 9}}) {
        Decor(c, "shrub", site, 42, 38);
    }

    // Олени и куры с мирным патрулем.
    for (Site site : {Site{5, 8}, {12, 12}, {27, 12}, {37, 7}, {6, 20}, {24, 26}, {45, 10}}) {
        Animal(c, site, "deer");
    }

    for (Site site : {Site{5, 6}, {10, 6}, {31, 8}, {7, 24}, {24, 28}, {43, 8}}) {
        Animal(c, site, "chicken");
    }

    // Слабые противники первой главы.
    for (auto pt : std::array<Site, 8>{Site{13, 13}, Site{18, 13}, Site{26, 14}, Site{35, 14}, Site{42, 13},
                                       Site{22, 22}, Site{15, 25}, Site{39, 24}}) {
        EnemyAt(c, "slime", pt.x, pt.y, 30, 8);
    }

    for (Site site : {Site{9, 8}, {28, 19}, {42, 9}, {6, 27}}) {
        EnemyAt(c, "slime", site.x, site.y, 30, 8);
    }

    // Дополнительная ловушка и предметы.
    TrapAt(c, 34, 25, .5f);
    Loot(c, "coin", 8, 8);
    Loot(c, "potion", 26, 8);
}

// Создает дома, горожан, торговцев, разбойников и находки.
void QuestScene::BuildTown(EngineContext& c) {
    // Основные городские здания.
    for (auto pt : std::array<Site, 10>{Site{5, 5}, Site{13, 4}, Site{19, 5}, Site{5, 11}, Site{16, 11},
                                        Site{29, 5}, Site{38, 5}, Site{45, 5}, Site{33, 12}, Site{44, 12}}) {
        Decor(c, "house", pt, 136, 112, true, {12, 42, 112, 64});
    }

    // Дополнительные кварталы оставляют проходы шириной не менее тайла.
    for (Site site : {Site{9, 4},
                      {17, 4},
                      {33, 5},
                      {41, 5},
                      {9, 10},
                      {13, 11},
                      {20, 11},
                      {30, 11},
                      {37, 12},
                      {46, 10},
                      {4, 23},
                      {4, 28},
                      {22, 24},
                      {29, 27},
                      {46, 25},
                      {22, 30}}) {
        Decor(c, "house", site, 128, 106, true, {12, 40, 104, 62});
    }

    // Бочки украшают улицы, не блокируя движение.
    for (Site site : {Site{8, 13}, {18, 13}, {28, 12}, {36, 13}, {44, 13}, {5, 19}, {29, 19}, {20, 28}}) {
        Decor(c, "barrel", site, 34, 38);
    }

    // Мирные жители; часть получает роль торговца.
    for (auto pt : std::array<Site, 12>{Site{5, 14}, Site{9, 17}, Site{12, 14}, Site{16, 17}, Site{20, 13},
                                        Site{24, 7}, Site{25, 12}, Site{24, 20}, Site{28, 16}, Site{34, 17},
                                        Site{42, 17}, Site{46, 14}}) {
        Villager(c, pt.x, pt.y, pt.x % 3 == 0);
    }

    for (Site site : {Site{8, 15}, {18, 14}, {30, 17}, {39, 14}, {43, 18}, {21, 19}}) {
        Villager(c, site.x, site.y);
    }

    // Разбойники, ловушка и дополнительные находки.
    EnemyAt(c, "bandit", 29, 24, 38, 10);
    EnemyAt(c, "bandit", 39, 23, 38, 10);
    EnemyAt(c, "bandit", 14, 25, 38, 10);
    TrapAt(c, 39, 26, 1);
    Loot(c, "coin", 24, 5);
    Loot(c, "potion", 24, 28);
}

// Создает факелы, скелетов, усиленных стражей, шипы и лечебные предметы замка.
void QuestScene::BuildCastle(EngineContext& c) {
    // Факелы в проходах и помещениях.
    for (auto pt : std::array<Site, 12>{Site{5, 5}, Site{14, 5}, Site{25, 5}, Site{35, 5}, Site{45, 5},
                                        Site{5, 27}, Site{23, 25}, Site{27, 27}, Site{34, 23}, Site{42, 23},
                                        Site{11, 24}, Site{19, 24}}) {
        Decor(c, "torch", pt, 30, 50);
    }

    // Скелеты; фактическое здоровье и урон удваиваются в EnemyAt.
    for (auto pt :
         std::array<Site, 10>{Site{7, 9}, Site{14, 12}, Site{17, 15}, Site{24, 13}, Site{28, 9}, Site{34, 13},
                              Site{43, 8}, Site{45, 14}, Site{25, 23}, Site{36, 24}}) {
        EnemyAt(c, "skeleton", pt.x, pt.y, 55, 14);
    }

    for (Site site : {Site{5, 12}, {14, 6}, {18, 9}, {23, 5}, {33, 8}, {45, 10}, {6, 26}, {29, 25}}) {
        EnemyAt(c, "skeleton", site.x, site.y, 55, 14);
    }

    // Пять более сильных стражей.
    EnemyAt(c, "guard", 27, 6, 90, 20);
    EnemyAt(c, "guard", 36, 27, 90, 20);
    EnemyAt(c, "guard", 16, 27, 90, 20);
    EnemyAt(c, "guard", 41, 26, 90, 20);
    EnemyAt(c, "guard", 44, 28, 90, 20);

    // Ловушки с разными фазами активации.
    for (auto pt : std::array<Site, 4>{Site{18, 16}, Site{28, 16}, Site{33, 25}, Site{39, 28}}) {
        TrapAt(c, pt.x, pt.y, float(pt.x % 3) * .65f);
    }

    // Дополнительные зелья компенсируют увеличение силы противников.
    Loot(c, "potion", 5, 18);
    Loot(c, "potion", 29, 13);
    Loot(c, "potion", 42, 18);
    Loot(c, "potion", 24, 7);
    Loot(c, "coin", 45, 5);
}

// Наполняет логово скалами, кристаллами, костями, демонами, ловушками и драконом.
void QuestScene::BuildLair(EngineContext& c) {
    // Основные каменные препятствия.
    for (auto pt :
         std::array<Site, 10>{Site{3, 5}, Site{16, 4}, Site{18, 9}, Site{25, 5}, Site{42, 7}, Site{46, 10},
                              Site{8, 19}, Site{27, 27}, Site{30, 28}, Site{44, 31}}) {
        Decor(c, "rock", pt, 52, 52, true, {7, 19, 38, 27});
    }

    // Декоративные магматические кристаллы.
    for (Site site : {Site{5, 4},
                      {5, 11},
                      {16, 6},
                      {23, 6},
                      {28, 10},
                      {40, 4},
                      {45, 6},
                      {7, 13},
                      {11, 18},
                      {16, 20},
                      {21, 18},
                      {29, 21},
                      {31, 28},
                      {47, 29},
                      {28, 31}}) {
        Decor(c, "crystal", site, 48, 54);
    }

    // Кости как детали окружения.
    for (Site site : {Site{3, 10},
                      {18, 12},
                      {39, 12},
                      {7, 20},
                      {10, 28},
                      {21, 29},
                      {34, 23},
                      {44, 24},
                      {42, 29},
                      {46, 19}}) {
        Decor(c, "bones", site, 48, 36);
    }

    for (Site site : {Site{3, 7}, {17, 4}, {26, 8}, {41, 5}, {47, 11}, {10, 19}, {30, 25}, {44, 30}}) {
        Decor(c, "rock", site, 46, 46, true, {7, 19, 32, 23});
    }

    // Обычные противники финальной главы.
    for (auto pt : std::array<Site, 8>{Site{13, 13}, Site{17, 16}, Site{26, 13}, Site{34, 14}, Site{44, 14},
                                       Site{15, 25}, Site{35, 25}, Site{45, 23}}) {
        EnemyAt(c, "demon", pt.x, pt.y, 92, 23);
    }

    // Финальный босс, ловушки и дополнительные зелья.
    EnemyAt(c, "dragon", 43, 27, 330, 32, true);
    for (auto pt : std::array<Site, 4>{Site{19, 16}, Site{31, 16}, Site{36, 27}, Site{45, 28}}) {
        TrapAt(c, pt.x, pt.y, float(pt.x % 3) * .7f);
    }

    Loot(c, "potion", 27, 19);
    Loot(c, "potion", 40, 29);
}
} // namespace ember
