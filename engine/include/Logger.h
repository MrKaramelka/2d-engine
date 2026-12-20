#pragma once
#include <functional>
#include <string>

enum class LogLevel { Debug, Info, Warning, Error };

// Настраиваемый вывод диагностики, по умолчанию в консоль.
class Logger {
    LogLevel minimum = LogLevel::Info;
    std::function<void(LogLevel, const std::string&)> sink;
public:
    void SetMinimum(LogLevel level) { minimum = level; }
    void SetSink(std::function<void(LogLevel, const std::string&)> handler);
    void Write(LogLevel level, const std::string& message) const;
};

