#pragma once
#include <functional>
#include <memory>
#include <map>
#include <cstdint>

// Таймеры используют переданное игровое или реальное время.
class TimerManager {
    struct Timer {float remaining,interval;bool repeat;std::shared_ptr<std::function<void()>> callback;};
    std::map<std::uint64_t,Timer> timers;
    std::uint64_t nextID=1;
public:
    using ID=std::uint64_t;
    ID Schedule(float seconds,std::function<void()> callback,bool repeat=false);
    bool Cancel(ID id);
    void Update(float dt);
    void Clear(){timers.clear();}
};

