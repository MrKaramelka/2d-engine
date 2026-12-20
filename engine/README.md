# Engine2D: API новых модулей

## Быстрый старт

Старые проекты могут по-прежнему использовать Window, Renderer и собственный
цикл. Для новой игры можно наследоваться от Application:

```cpp
#include "Application.h"
#include "ShapeRenderer.h"

class Game : public Application {
    void OnStart() override {
        auto& ctx = Context();
        ctx.scenes.Register("main", [] { return std::make_unique<GameScene>(); });
        ctx.scenes.Request("main");
        ctx.input.Bind("exit", {SDL_SCANCODE_Q});
    }
    void OnUpdate(float dt) override {
        if (Context().input.Pressed("exit")) Quit();
    }
};

int main(int argc, char** argv) {
    Game game;
    return game.Run();
}
```

Вызов Context() допустим только внутри Run, включая OnStart и OnShutdown.
Application владеет временем жизни SDL, ресурсами и сценами. SDL2 main и
Engine2D::Core подключаются через CMake как раньше.

## Порядок кадра

События (сначала UI), обновление времени, FixedUpdate (до 8 шагов),
таймеры, анимация числовых свойств, OnUpdate, SystemPhase::Update,
GameScene::OnUpdate, LateUpdate, очистка экрана, GameScene::OnRender,
Render, OnRender, UI, Present, отложенный переход, Window::Tick.
OnUpdate при scale=0 получает dt=0, но продолжает вызываться для меню.
Time::UnscaledDelta() можно использовать для анимации меню во время паузы.
У таймеров и tween используются игровые секунды.

SystemManager::Register(name, phase, order, callback) регистрирует
пользовательскую систему. Старые системы включаются явно через callback:
нельзя автоматически предполагать, что в любой игре есть игрок, карта,
фракции или камера. При переходе между сценами снимаются подписки
и системы, которые захватывают указатели на старую сцену: это делает
пользователь в OnExit. Общие системы могут оставаться зарегистрированными.

## Ресурсы и конфигурации

ResourceManager::Resolve относителен к каталогу приложения (SDL_GetBasePath)
или заданному ApplicationConfig::resourceRoot. Рабочий каталог процесса
не изменяется. Texture(id, fallback) возвращает существующую текстуру по ID
либо явно загруженную запасную текстуру. Текстуры остаются собственностью
TextureManager до уничтожения менеджера: отдельное освобождение пока
намеренно не добавлено, поскольку старые GameObject хранят сырые SDL_Texture*.
FontManager использует разделяемое владение шрифтом и слабый кеш.
TextLabel может принимать FontHandle либо старые путь и размер.
AudioManager: громкость музыки и эффектов (0–1), пауза, продолжение,
остановка и воспроизведение звука на канале, возвращаемом PlaySoundChannel.

PrefabManager принимает EntityConfig или собственную фабрику. LoadJSON
загружает шаблоны, SpawnJSON — размещения этих шаблонов на сцене.
Примеры в tests/prefabs.json и tests/layout.json. Формат намеренно
ограничен объектами, строками UTF-8, числами и bool; неизвестные поля,
дубли и некорректные типы отклоняются. Не поддерживает массивы, null,
escape-последовательности Unicode и сохранение произвольных C++ компонентов.
Пользовательские поведения регистрируются в C++, карты тайлов остаются CSV.

## Графика и UI

ShapeRenderer — Rectangle, Circle, Outline без текстур;
SpriteRenderer — текстура, кадр, цвет, отражение и видимость;
Transform — визуальный масштаб и угол спрайта, позиция по-прежнему в
GameObject, коллайдер не изменяется. renderLayer, SetYSort и опциональный
SetRenderCulling задают порядок и отсечение. Для собственных классов Draw
использовать Camera2D::WorldToScreen, если нужен zoom/shake; при включении
culling графика должна помещаться в границах объекта. ParallaxLayer рисует
горизонтально повторяемый дальний фон. Camera2D::SetZoom, Shake,
WorldToScreen, ScreenToWorld и ViewBounds работают с тайлами и спрайтами.

UIManager хранит дерево элементов с координатами относительно родителя,
масштабирует их при изменении размера окна. UIPanel, UILabel, UIImage,
UIButton, UIProgressBar, UICheckbox, UISlider, UITextInput.
Callback наполняется игровой логикой разработчика. UIManager не является
полноценным редактором, не имеет layout constraints, прокрутки, клиппинга,
табуляции и сложного IME. Элементы UI не должны образовывать циклы владения.

## Физика и жизненный цикл

GameObject::GetID и Scene::FindByID позволяют хранить ID вместо сырого
указателя. Scene откладывает удаление или очистку во время Update.
ColliderConfig расширен isTrigger и shape (Box/Circle).
CollisionSystem::Update вызывается после перемещения и публикует события
Enter/Stay/Exit через EventManager. В событиях только ID, поэтому при
удалении можно проверить FindByID. Reset перед переиспользованием.
SpatialGrid строит индекс снимка мира: перестраивать после изменения позиций.
Raycast возвращает ближайшее пересечение с прямоугольником или окружностью.
MovementSystem::SetContinuous(true) проверяет промежуточные позиции
с шагом <=1 пикселя по каждой оси, старый режим остаётся по умолчанию.
Rigidbody2D — простая интеграция скорости, ускорения, гравитации и затухания;
grounded выставляется при блокировке вниз. Не реализует динамическое
разрешение контактов, вращение тел, массу, силы трения между телами.
Коллайдеры круглых тел не вращаются, контакты кругов требуют пересечения.
SpatialGrid используется в CollisionSystem, основная проверка движения
остаётся линейной по объектам.

## Вспомогательные инструменты

TimerManager (одноразовые/повторяемые задачи, отмена), TweenSystem
(интерполяция с easing), ObjectPool (Acquire/Release unique_ptr),
FiniteStateMachine (enter/exit/update), AnimationStateMachine (условия
перехода между клипами Animator, при использовании автоматических walk/idle
необходимо явно согласовать выбор анимации), Logger (уровни и sink),
Profiler/ProfileScope (измерения в миллисекундах за кадр).

## Сборка и тестирование

```powershell
cmake -S . -B build -DENGINE2D_BUILD_TESTS=ON
cmake --build build
ctest --test-dir build --output-on-failure
cmake -S . -B build -DENGINE2D_BUILD_EXAMPLES=ON
cmake --build build
```

Тесты можно отключить -DENGINE2D_BUILD_TESTS=OFF. Sandbox сохраняет прежний
main.cpp. Circuit Lab можно по-прежнему собирать отдельно из examples.
Визуальный редактор и сохранение состояния игры — отдельные задачи.
