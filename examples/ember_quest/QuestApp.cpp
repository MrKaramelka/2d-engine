#include "QuestApp.h"
#include "QuestScene.h"
#include <iostream>
#include <stdexcept>

namespace ember {
// Главное меню и экран победы.
class TitleScene : public GameScene {
    Campaign& campaign;
    Labels labels;
    bool won;

  public:
    // Создает экран начала игры или победы в зависимости от флага victory.
    TitleScene(Campaign& c, bool victory = false) : campaign(c), won(victory) {
    }

    // При входе создает кнопку меню с обработчиком начала игры.
    void OnEnter(EngineContext& c) override {
        auto button = std::make_shared<UIButton>(c.renderer, c.resources.Font(Asset("font.ttf"), 24),
                                                 won ? "Играть снова" : "Начать путешествие");
        button->bounds = {450, 494, 380, 58};
        button->color = {100, 72, 53, 255};
        button->pressedColor = {155, 106, 65, 255};
        button->onClick = [this, &c] { Start(c); };
        c.ui.Add(button);
    }

    // Сбрасывает прогресс, создает контрольную точку и запрашивает первую главу.
    void Start(EngineContext& c) {
        campaign.current = Progress{};
        campaign.checkpoint = campaign.current;
        campaign.level = 0;
        campaign.finished = false;
        c.scenes.Request(LevelKey(0));
    }

    // Обрабатывает Enter и завершает автоматический тест после победы.
    void OnUpdate(EngineContext& c, float) override {
        if (campaign.test && won) {
            std::cout << (campaign.finished ? "PASS: campaign victory" : "FAIL: campaign victory")
                      << std::endl;
            campaign.failed |= !campaign.finished;
            SDL_Event e{};
            e.type = SDL_QUIT;
            SDL_PushEvent(&e);
            return;
        }

        if (c.input.Pressed("start")) {
            Start(c);
        }
    }

    // Удаляет элементы меню из UIManager при выходе со сцены.
    void OnExit(EngineContext& c) override {
        c.ui.Clear();
    }

    // Рисует фон и содержимое главного меню или экрана победы.
    void OnRender(EngineContext& c) override {
        auto& r = c.renderer;
        auto* atlas = Tex(c, "terrain");

        // Отрисовываем фон из тайлов и затемняем его.
        for (int y = 0; y < H / 64 + 1; y++) {
            for (int x = 0; x < W / 64 + 1; x++) {
                int id = (x + y) % 3 == 0 ? 6 : 5;
                r.DrawTexture(atlas, id * 32, 0, 32, 32, x * 64, y * 64, 64, 64);
            }
        }

        Fill(r, {0, 0, W, H}, {17, 15, 28, 190});
        for (int x : {110, 1100}) {
            r.DrawTexture(Tex(c, "torch"), x, 150, 70, 108);
            r.DrawTexture(Tex(c, "torch"), x, 460, 70, 108);
        }

        // Центральная панель с содержимым текущего экрана.
        Panel(r, {250, 80, 780, 560});
        Fill(r, {250, 80, 780, 4}, gold);

        // При победе выводим статистику; иначе показываем начало путешествия.
        if (won) {
            labels.Draw(c, "title", "ПОБЕДА!", 278, 124, 48, 724);
            labels.Draw(c, "sub", "Пепельный дракон повержен.", 286, 207, 25, 708);
            labels.Draw(c, "stats",
                        "Монеты: " + std::to_string(campaign.current.coins) +
                            "   Победы: " + std::to_string(campaign.current.kills),
                        300, 300, 23, 680);
            Icon(c, "seal", 600, 365, 80);
        } else {
            labels.Draw(c, "title", "EMBER QUEST", 290, 118, 52, 700);
            labels.Draw(c, "sub", "ПЕЧАТЬ ПЕПЕЛЬНОГО ДРАКОНА", 285, 195, 23, 710);
            r.DrawTexture(Tex(c, "hero"), 0, 0, 32, 32, 400, 260, 116, 116);
            r.DrawTexture(Tex(c, "dragon"), 0, 0, 32, 32, 760, 244, 140, 140);
            Icon(c, "sword4", 602, 267, 76);
            labels.Draw(c, "intro", "Четыре земли. Четыре печати. Один дракон.", 280, 404, 21, 720);
            labels.Draw(c, "intro2", "Исследуй мир, собери экипировку и победи.", 280, 440, 18, 720);
        }

        labels.Draw(c, "keys", "ENTER — начать    ESC — выход", 285, 574, 19, 710);
    }
};

// Регистрация ресурсов, действий и сцен приложения.
class QuestApp : public Application {
    Campaign campaign;

  public:
    // Настраивает приложение, размеры окна и режим автоматического теста.
    explicit QuestApp(bool test) : Application({"Ember Quest | Engine2D", W, H, {}, !test}) {
        campaign.test = test;
    }

    // Возвращает признак ошибки хотя бы одной автоматической проверки.
    bool Failed() const {
        return campaign.failed;
    }

    // Загружает ресурсы, настраивает управление и регистрирует сцены.
    void OnStart() override {
        auto& c = Context();

        // Загружаем текстуры по именам; отсутствующий файл прерывает запуск.
        for (const auto& id :
             {"cottage", "shrub",   "deer",   "chicken",  "barrel",   "crystal",  "bones",     "terrain",
              "hero",    "slime",   "bandit", "villager", "merchant", "skeleton", "guard",     "demon",
              "dragon",  "tree",    "house",  "rock",     "torch",    "door",     "door_open", "portal",
              "trap",    "trap_on", "coin",   "key",      "potion",   "seal",     "sword1",    "sword2",
              "sword3",  "sword4",  "armor1", "armor2",   "armor3",   "armor4"}) {
            if (!c.resources.LoadTexture(id, Asset(std::string(id) + ".png"))) {
                throw std::runtime_error(std::string("Texture missing: ") + id);
            }
        }

        // Подключаем звуковые эффекты и настраиваем громкость.
        if (c.audio && c.audio->IsReady()) {
            c.audio->SetSoundVolume(.55f);
            for (const auto& snd :
                 {"pickup_sound", "attack_sound", "hurt_sound", "door_sound", "victory_sound"}) {
                c.resources.LoadSound(*c.audio, snd, Asset(std::string(snd) + ".wav"));
            }
        }

        // Назначаем клавиши игровым действиям.
        c.input.Bind("up", {SDL_SCANCODE_W, SDL_SCANCODE_UP});
        c.input.Bind("down", {SDL_SCANCODE_S, SDL_SCANCODE_DOWN});
        c.input.Bind("left", {SDL_SCANCODE_A, SDL_SCANCODE_LEFT});
        c.input.Bind("right", {SDL_SCANCODE_D, SDL_SCANCODE_RIGHT});
        c.input.Bind("attack", {SDL_SCANCODE_SPACE});
        c.input.Bind("interact", {SDL_SCANCODE_E});
        c.input.Bind("heal", {SDL_SCANCODE_Q});
        c.input.Bind("restart", {SDL_SCANCODE_R});
        c.input.Bind("pause", {SDL_SCANCODE_P});
        c.input.Bind("inventory", {SDL_SCANCODE_TAB});
        c.input.Bind("start", {SDL_SCANCODE_RETURN});
        c.input.Bind("debug", {SDL_SCANCODE_F1});

        // Регистрируем фабрики игрового меню и четырех глав.
        c.scenes.Register("title", [this] { return std::make_unique<TitleScene>(campaign); });
        c.scenes.Register("victory", [this] { return std::make_unique<TitleScene>(campaign, true); });
        for (int i = 0; i < 4; i++) {
            c.scenes.Register(LevelKey(i), [this, i] { return std::make_unique<QuestScene>(campaign, i); });
        }

        // Обычный запуск начинается с меню, тестовый — с первой главы.
        c.scenes.Request(campaign.test ? LevelKey(0) : "title");
    }
};

} // namespace ember

// Запускает игровой цикл и возвращает код завершения приложения.
int RunQuest(bool test) {
    ember::QuestApp app(test);
    int result = app.Run();
    return result || app.Failed() ? 1 : 0;
}
