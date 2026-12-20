#pragma once
#include <chrono>
#include <string>
#include <unordered_map>

// Собирает длительность участков кода за текущий кадр.
class Profiler {
    std::unordered_map<std::string, double> milliseconds;
public:
    void BeginFrame() { milliseconds.clear(); }
    void Add(const std::string& name, double ms) { milliseconds[name] += ms; }
    const auto& Samples() const { return milliseconds; }
};

class ProfileScope {
    Profiler& profiler;
    std::string name;
    std::chrono::steady_clock::time_point start = std::chrono::steady_clock::now();
public:
    ProfileScope(Profiler& profiler, std::string name);
    ~ProfileScope();
    ProfileScope(const ProfileScope&) = delete;
    ProfileScope& operator=(const ProfileScope&) = delete;
};

