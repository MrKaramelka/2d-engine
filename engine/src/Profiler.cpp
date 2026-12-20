#include "Profiler.h"
#include <utility>
ProfileScope::ProfileScope(Profiler& profiler, std::string name) : profiler(profiler), name(std::move(name)) {}
ProfileScope::~ProfileScope() {
    profiler.Add(name, std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - start).count());
}

