#pragma once

struct Entity {
    uint32_t id;

    bool operator==(const Entity& other) const {
        return (this->id == other.id);
    }
};
