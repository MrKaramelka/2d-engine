#pragma once

#include "Component.h"
#include <string>
#include <unordered_map>

class Inventory: public Component {
private:
    std::unordered_map<std::string, int> items;
public:
    void Add(const std::string& id) {
        ++items[id];
    }

    int Count(const std::string& id) const {
        auto it = items.find(id);
        return it == items.end() ? 0 : it->second;
    }

    bool TryConsume(const std::string& id) {
        auto it = items.find(id);
        if (it == items.end()) {
            return false;
        }

        if (--it->second == 0) {
            items.erase(it);
        }

        return true;
    }

    void Clear() {
        items.clear();
    }
};