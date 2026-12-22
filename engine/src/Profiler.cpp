#include "Profiler.h"
#include <utility>

// Запоминает начало измеряемого участка кода.
ProfileScope::ProfileScope(Profiler& profiler, std::string name) : profiler(profiler), name(std::move(name)) {
}

// Записывает длительность участка при выходе из области видимости.
ProfileScope::~ProfileScope() {
    profiler.Add(name,
                 std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - start).count());
}
