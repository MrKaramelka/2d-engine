#pragma once
#include <functional>
#include <string>
#include <unordered_map>

// Универсальный автомат состояний, не привязанный к врагам или меню.
class FiniteStateMachine {
public:
    struct State {std::function<void()> enter,exit;std::function<void(float)> update;};
private:
    std::unordered_map<std::string,State> states;
    std::string current;
    bool transitioning=false;
public:
    bool Register(std::string name,State state);
    bool Transition(const std::string& name);
    void Update(float dt);
    const std::string& Current()const{return current;}
};

