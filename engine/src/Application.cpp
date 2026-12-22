#include "Application.h"
#include <stdexcept>
#include <utility>

// Создаёт контекст с ресурсами и службами приложения.
EngineContext::EngineContext(Window& w, Renderer& r, std::filesystem::path root, bool enableAudio)
    : window(w), renderer(r), resources(r, std::move(root)),
      audio(enableAudio ? std::make_unique<AudioManager>() : nullptr), prefabs(resources.Textures()),
      ui(
          [&] {
              int width = 0;
              SDL_GetWindowSize(w.GetNativeWindow(), &width, nullptr);
              return width;
          }(),
          [&] {
              int height = 0;
              SDL_GetWindowSize(w.GetNativeWindow(), nullptr, &height);
              return height;
          }()) {
}

// Сохраняет конфигурацию приложения.
Application::Application(ApplicationConfig config) : config(std::move(config)) {
}

// Предоставляет доступ к активному контексту.
EngineContext& Application::Context() {
    if (!context)
        throw std::logic_error("Application context is not active");
    return *context;
}

// Запрашивает завершение основного цикла.
void Application::Quit() {
    running = false;
}

// Управляет запуском, игровым циклом и завершением приложения.
int Application::Run() {
    if (context)
        return 1;
    Window window(config.title, config.width, config.height);
    if (!window.IsRunning())
        return 1;
    Renderer renderer(window.GetNativeWindow());
    if (!renderer.IsReady())
        return 1;
    EngineContext ctx(window, renderer, config.resourceRoot, config.enableAudio);
    context = &ctx;
    running = true;
    int result = 0;
    try {
        OnStart();
        ctx.scenes.ApplyPending(ctx);

        // Каждый кадр: события, обновление времени, логика и отрисовка.
        while (running && window.IsRunning()) {
            ctx.profiler.BeginFrame();
            ProfileScope frame(ctx.profiler, "Frame");
            ctx.input.BeginFrame();
            if (!window.ProcessEvents([&](const SDL_Event& event) {
                    bool handled = ctx.ui.HandleEvent(event);
                    if (!handled || event.type == SDL_KEYUP || event.type == SDL_WINDOWEVENT)
                        ctx.input.HandleEvent(event);
                    if (!handled) {
                        OnEvent(event);
                        if (auto* scene = ctx.scenes.Current())
                            scene->OnEvent(ctx, event);
                    }
                }) ||
                !running)
                break;
            ctx.time.Advance(window.GetDeltaTime());

            // Выполняем накопленные шаги симуляции с постоянным интервалом.
            while (ctx.time.ConsumeFixedStep() && running) {
                float dt = ctx.time.FixedDelta();
                OnFixedUpdate(dt);
                if (auto* scene = ctx.scenes.Current())
                    scene->OnFixedUpdate(ctx, dt);
                ctx.systems.Run(SystemPhase::FixedUpdate, dt);
            }

            // Обновляем игровую логику с учётом времени текущего кадра.
            const float dt = ctx.time.Delta();
            {
                ProfileScope update(ctx.profiler, "Update");
                ctx.timers.Update(dt);
                ctx.tweens.Update(dt);
                OnUpdate(dt);
                ctx.systems.Run(SystemPhase::Update, dt);
                if (auto* scene = ctx.scenes.Current())
                    scene->OnUpdate(ctx, dt);
                ctx.systems.Run(SystemPhase::LateUpdate, dt);
            }

            if (!running)
                break;
            {
                ProfileScope render(ctx.profiler, "Render");
                renderer.Clear();
                if (auto* scene = ctx.scenes.Current())
                    scene->OnRender(ctx);
                ctx.systems.Run(SystemPhase::Render, dt);
                OnRender();
                ctx.ui.Draw(renderer);
                renderer.Present();
            }

            // Меняем запрошенную сцену после завершения отрисовки.
            ctx.scenes.ApplyPending(ctx);
            window.Tick();
        }
    } catch (const std::exception& e) {
        ctx.logger.Write(LogLevel::Error, e.what());
        result = 1;
    }

    try {
        ctx.scenes.Shutdown(ctx);
        OnShutdown();
    } catch (const std::exception& e) {
        ctx.logger.Write(LogLevel::Error, e.what());
        result = 1;
    }

    running = false;
    context = nullptr;
    return result;
}
