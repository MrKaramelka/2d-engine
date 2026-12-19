#pragma once

#include <string>
#include "Component.h"

class Faction : public Component {
private:
    std::string name;

public:
    explicit Faction(const std::string& name)
        : name(name) {}

    const std::string& GetName() const {
        return name;
    }

    void SetName(const std::string& newName) {
        name = newName;
    }
};