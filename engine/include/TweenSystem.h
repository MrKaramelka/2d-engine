#pragma once
#include <functional>
#include <memory>
#include <map>
#include <cstdint>
enum class Easing { Linear, SmoothStep, EaseIn, EaseOut };

// Интерполирует число; callback применяет его к любому свойству объекта или UI.
class TweenSystem {
    struct Tween {float from,to,duration,elapsed;Easing easing;std::shared_ptr<std::function<void(float)>> apply;};
    std::map<std::uint64_t,Tween> tweens;
    std::uint64_t nextID=1;
public:
    using ID=std::uint64_t;
    ID Add(float from,float to,float duration,std::function<void(float)> apply,Easing easing=Easing::Linear);
    bool Cancel(ID id);
    void Update(float dt);
    void Clear(){tweens.clear();}
};

