#pragma once
#include "Renderer.h"
#include "TextLabel.h"
#include <functional>
#include <memory>
#include <vector>

// Все координаты виджетов заданы относительно родителя в логических пикселях.
struct UIElement {
    SDL_Rect bounds{};
    bool visible = true;
    bool enabled = true;
    std::vector<std::shared_ptr<UIElement>> children;
    virtual ~UIElement() = default;
    virtual void Draw(Renderer&, SDL_Rect) {}
    virtual bool Event(const SDL_Event&, SDL_Rect) { return false; }
    virtual void Cancel() {}
    virtual bool WantsFocus() const { return false; }
    virtual void SetFocused(bool) {}
};

struct UIPanel : UIElement {
    SDL_Color color{30,40,55,230};
    void Draw(Renderer& r, SDL_Rect rect) override;
};
struct UILabel : UIElement {
    TextLabel label;
    UILabel(Renderer& renderer, FontHandle font, const std::string& text);
    void Draw(Renderer& r, SDL_Rect rect) override;
};
struct UIImage : UIElement {
    SDL_Texture* texture = nullptr;
    void Draw(Renderer& r, SDL_Rect rect) override;
};
struct UIProgressBar : UIElement {
    float value = 0;
    SDL_Color background{40,40,50,255}, fill{40,200,100,255};
    void Draw(Renderer& r, SDL_Rect rect) override;
};
struct UIButton : UILabel {
    std::function<void()> onClick;
    SDL_Color color{55,70,100,255}, pressedColor{35,45,65,255};
    bool pressed = false;
    using UILabel::UILabel;
    bool Event(const SDL_Event& event, SDL_Rect rect) override;
    void Cancel() override { pressed=false; }
    void Draw(Renderer& r, SDL_Rect rect) override;
};
struct UICheckbox : UIButton {
    bool checked = false;
    std::function<void(bool)> onChange;
    UICheckbox(Renderer& r, FontHandle font,const std::string& text);
    void Draw(Renderer& r, SDL_Rect rect) override;
};
struct UISlider : UIProgressBar {
    std::function<void(float)> onChange;
    bool dragging = false;
    bool Event(const SDL_Event& event, SDL_Rect rect) override;
    void Cancel() override { dragging=false; }
};

struct UITextInput : UILabel {
    std::string text;
    bool focused=false;
    std::function<void(const std::string&)> onChange;
    UITextInput(Renderer& r,FontHandle font,const std::string& value = {});
    ~UITextInput() override;
    bool WantsFocus() const override { return true; }
    void SetFocused(bool value) override;
    bool Event(const SDL_Event& event,SDL_Rect rect) override;
    void Draw(Renderer& r,SDL_Rect rect) override;
};

// Корневой контейнер: масштабирование, вложенность, порядок и обработка событий.
class UIManager {
    std::vector<std::shared_ptr<UIElement>> roots;
    int logicalWidth,logicalHeight,screenWidth,screenHeight;
    std::weak_ptr<UIElement> focused;
    void Focus(std::shared_ptr<UIElement> element);
    SDL_Rect ScreenRect(SDL_Rect logical) const;
    void DrawNode(Renderer&,const std::shared_ptr<UIElement>&,SDL_Point origin) const;
    bool EventNode(const SDL_Event&,const std::shared_ptr<UIElement>&,SDL_Point origin);
    void CancelNode(const std::shared_ptr<UIElement>&);
public:
    UIManager(int width,int height);
    ~UIManager() { Clear(); }
    void Resize(int width,int height);
    void Add(std::shared_ptr<UIElement> element);
    void Clear();
    void Draw(Renderer& renderer) const;
    bool HandleEvent(const SDL_Event& event);
};

