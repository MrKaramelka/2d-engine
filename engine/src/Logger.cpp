#include "Logger.h"
#include <iostream>
#include <utility>

// Назначает пользовательский обработчик сообщений журнала.
void Logger::SetSink(std::function<void(LogLevel, const std::string&)> handler) {
    sink = std::move(handler);
}

// Передаёт сообщение в журнал с указанным уровнем.
void Logger::Write(LogLevel level, const std::string& message) const {
    if (level < minimum)
        return;
    if (sink) {
        sink(level, message);
        return;
    }

    const char* labels[] = {"DEBUG", "INFO", "WARN", "ERROR"};
    std::clog << '[' << labels[static_cast<int>(level)] << "] " << message << '\n';
}
