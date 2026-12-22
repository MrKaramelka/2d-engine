#include "UIManager.h"
#include <algorithm>
#include <cmath>

namespace {
// Заливает прямоугольную область заданным цветом.
void Fill(Renderer& r, SDL_Rect b, SDL_Color c) {
    r.DrawRect(b.x, b.y, b.w, b.h, c.r, c.g, c.b, c.a);
}

// Проверяет попадание экранной точки в прямоугольник.
bool Contains(SDL_Rect r, int x, int y) {
    SDL_Point p{x, y};
    return SDL_PointInRect(&p, &r);
}
}

// Отрисовывает фон панели.
void UIPanel::Draw(Renderer& r, SDL_Rect rect) {
    Fill(r, rect, color);
}

// Создаёт текстовую метку интерфейса.
UILabel::UILabel(Renderer& r, FontHandle font, const std::string& text) : label(r, std::move(font)) {
    label.SetText(text);
}

// Отрисовывает текст в области элемента.
void UILabel::Draw(Renderer&, SDL_Rect rect) {
    label.DrawFit(rect);
}

// Отрисовывает изображение в области элемента.
void UIImage::Draw(Renderer& r, SDL_Rect rect) {
    r.DrawTexture(texture, rect.x, rect.y, rect.w, rect.h);
}

// Рисует фон и заполненную часть полосы прогресса.
void UIProgressBar::Draw(Renderer& r, SDL_Rect rect) {
    Fill(r, rect, background);
    rect.w = int(rect.w * std::clamp(std::isfinite(value) ? value : 0.0f, 0.0f, 1.0f));
    Fill(r, rect, fill);
}

// Обрабатывает нажатие и отпускание кнопки мыши.
bool UIButton::Event(const SDL_Event& e, SDL_Rect rect) {
    if (e.type == SDL_MOUSEBUTTONDOWN && e.button.button == SDL_BUTTON_LEFT) {
        pressed = Contains(rect, e.button.x, e.button.y);
        return pressed;
    }

    if (e.type == SDL_MOUSEBUTTONUP && e.button.button == SDL_BUTTON_LEFT && pressed) {
        pressed = false;
        if (Contains(rect, e.button.x, e.button.y) && onClick)
            onClick();
        return true;
    }

    return false;
}

// Отрисовывает кнопку и её текст.
void UIButton::Draw(Renderer& r, SDL_Rect rect) {
    Fill(r, rect, pressed ? pressedColor : color);
    UILabel::Draw(r, rect);
}

// Настраивает переключение флажка при нажатии.
UICheckbox::UICheckbox(Renderer& r, FontHandle font, const std::string& text)
    : UIButton(r, std::move(font), text) {
    onClick = [this] {
        checked = !checked;
        if (onChange)
            onChange(checked);
    };
}

// Отрисовывает состояние флажка и подпись.
void UICheckbox::Draw(Renderer& r, SDL_Rect rect) {
    Fill(r, rect, pressed ? pressedColor : color);
    int s = std::max(1, std::min(rect.h - 8, 20));
    Fill(r, {rect.x + 4, rect.y + (rect.h - s) / 2, s, s},
         checked ? SDL_Color{70, 225, 120, 255} : SDL_Color{60, 60, 70, 255});
    rect.x += s + 8;
    rect.w -= s + 8;
    UILabel::Draw(r, rect);
}

// Обрабатывает перетаскивание и изменение значения ползунка.
bool UISlider::Event(const SDL_Event& e, SDL_Rect rect) {
    int x = 0;
    if (e.type == SDL_MOUSEBUTTONDOWN && e.button.button == SDL_BUTTON_LEFT) {
        dragging = Contains(rect, e.button.x, e.button.y);
        x = e.button.x;
    } else if (e.type == SDL_MOUSEMOTION && dragging)
        x = e.motion.x;
    else if (e.type == SDL_MOUSEBUTTONUP && e.button.button == SDL_BUTTON_LEFT && dragging) {
        x = e.button.x;
        dragging = false;
    } else
        return false;
    if (e.type == SDL_MOUSEBUTTONDOWN && !dragging)
        return false;
    if (rect.w > 0) {
        value = std::clamp(float(x - rect.x) / rect.w, 0.0f, 1.0f);
        if (onChange)
            onChange(value);
    }

    return true;
}

// Задаёт логические и экранные размеры интерфейса.
UIManager::UIManager(int w, int h)
    : logicalWidth(std::max(1, w)), logicalHeight(std::max(1, h)), screenWidth(logicalWidth),
      screenHeight(logicalHeight) {
}

// Обновляет размеры экранной области.
void UIManager::Resize(int w, int h) {
    screenWidth = std::max(1, w);
    screenHeight = std::max(1, h);
}

// Переводит логический прямоугольник интерфейса в экранный.
SDL_Rect UIManager::ScreenRect(SDL_Rect r) const {
    return {int(float(r.x) * screenWidth / logicalWidth), int(float(r.y) * screenHeight / logicalHeight),
            int(float(r.w) * screenWidth / logicalWidth), int(float(r.h) * screenHeight / logicalHeight)};
}

// Добавляет корневой элемент интерфейса.
void UIManager::Add(std::shared_ptr<UIElement> e) {
    if (e)
        roots.push_back(std::move(e));
}

// Сбрасывает фокус и очищает дерево интерфейса.
void UIManager::Clear() {
    Focus({});
    for (auto& r : roots)
        CancelNode(r);
    roots.clear();
}

// Отменяет активное взаимодействие с элементом и его детьми.
void UIManager::CancelNode(const std::shared_ptr<UIElement>& e) {
    if (!e)
        return;
    e->Cancel();
    for (auto& c : e->children)
        CancelNode(c);
}

// Рекурсивно отрисовывает элемент и его дочерние элементы.
void UIManager::DrawNode(Renderer& r, const std::shared_ptr<UIElement>& e, SDL_Point origin) const {
    if (!e || !e->visible)
        return;
    auto b = e->bounds;
    b.x += origin.x;
    b.y += origin.y;
    e->Draw(r, ScreenRect(b));
    for (auto& c : e->children)
        DrawNode(r, c, {b.x, b.y});
}

// Передаёт событие элементам дерева с учётом порядка и видимости.
bool UIManager::EventNode(const SDL_Event& ev, const std::shared_ptr<UIElement>& e, SDL_Point origin) {
    if (!e)
        return false;
    if (!e->visible || !e->enabled) {
        CancelNode(e);
        return false;
    }

    auto b = e->bounds;
    b.x += origin.x;
    b.y += origin.y;
    auto children = e->children;
    for (auto it = children.rbegin(); it != children.rend(); ++it)
        if (EventNode(ev, *it, {b.x, b.y}))
            return true;
    bool handled = e->Event(ev, ScreenRect(b));
    if (handled && ev.type == SDL_MOUSEBUTTONDOWN && ev.button.button == SDL_BUTTON_LEFT && e->WantsFocus())
        Focus(e);
    return handled;
}

// Отрисовывает дерево интерфейса.
void UIManager::Draw(Renderer& renderer) const {
    for (auto& e : roots)
        DrawNode(renderer, e, {});
}

// Обрабатывает событие SDL для интерфейса.
bool UIManager::HandleEvent(const SDL_Event& event) {
    auto snapshot = roots;
    if (event.type == SDL_MOUSEBUTTONDOWN && event.button.button == SDL_BUTTON_LEFT)
        Focus({});
    if (event.type == SDL_TEXTINPUT || event.type == SDL_KEYDOWN || event.type == SDL_KEYUP) {
        if (auto e = focused.lock()) {
            if (e->visible && e->enabled && e->Event(event, {}))
                return true;
            if (!e->visible || !e->enabled)
                Focus({});
        }
    }

    if (event.type == SDL_WINDOWEVENT) {
        if (event.window.event == SDL_WINDOWEVENT_SIZE_CHANGED)
            Resize(event.window.data1, event.window.data2);
        if (event.window.event == SDL_WINDOWEVENT_FOCUS_LOST) {
            Focus({});
            for (auto& r : snapshot)
                CancelNode(r);
        }
    }

    bool handled = false;
    for (auto it = snapshot.rbegin(); it != snapshot.rend(); ++it)
        if (EventNode(event, *it, {})) {
            handled = true;
            break;
        }
    if (event.type == SDL_MOUSEBUTTONUP && event.button.button == SDL_BUTTON_LEFT)
        for (auto& r : snapshot)
            CancelNode(r);
    return handled;
}

// Меняет активный элемент ввода.
void UIManager::Focus(std::shared_ptr<UIElement> element) {
    auto old = focused.lock();
    if (old == element)
        return;
    if (old)
        old->SetFocused(false);
    focused = element;
    if (element)
        element->SetFocused(true);
}

// Создаёт поле ввода с начальным текстом.
UITextInput::UITextInput(Renderer& r, FontHandle font, const std::string& value)
    : UILabel(r, std::move(font), value), text(value) {
}

// Завершает работу поля ввода.
UITextInput::~UITextInput() {
    if (focused)
        SDL_StopTextInput();
}

// Обновляет фокус и режим текстового ввода.
void UITextInput::SetFocused(bool value) {
    if (focused == value)
        return;
    focused = value;
    if (focused)
        SDL_StartTextInput();
    else
        SDL_StopTextInput();
}

// Обрабатывает события редактирования текста.
bool UITextInput::Event(const SDL_Event& event, SDL_Rect rect) {
    if (event.type == SDL_MOUSEBUTTONDOWN && event.button.button == SDL_BUTTON_LEFT)
        return Contains(rect, event.button.x, event.button.y);
    if (!focused)
        return false;
    bool changed = false;
    if (event.type == SDL_TEXTINPUT) {
        text += event.text.text;
        changed = true;
    } else if (event.type == SDL_KEYDOWN && event.key.keysym.sym == SDLK_BACKSPACE && !text.empty()) {
        auto i = text.size() - 1;
        while (i > 0 && (static_cast<unsigned char>(text[i]) & 0xc0) == 0x80)
            --i;
        text.erase(i);
        changed = true;
    }

    if (changed) {
        label.SetText(text);
        if (onChange)
            onChange(text);
    }

    return event.type == SDL_TEXTINPUT || event.type == SDL_KEYDOWN || event.type == SDL_KEYUP;
}

// Отрисовывает поле ввода и его содержимое.
void UITextInput::Draw(Renderer& r, SDL_Rect rect) {
    Fill(r, rect, {25, 35, 50, 255});
    r.DrawOutline(rect, focused ? SDL_Color{80, 210, 220, 255} : SDL_Color{80, 90, 100, 255});
    rect.x += 4;
    rect.y += 4;
    rect.w -= 8;
    rect.h -= 8;
    UILabel::Draw(r, rect);
}
