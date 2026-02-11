#pragma once

#include <vector>
#include <unordered_map>
#include <typeindex>

#include "Components/Entity.h"

class World {
public:
    Entity CreateEntity();
    void DestroyEntity(Entity e);

    template <typename T>
    void Add(Entity e, const T& component) {
        components[typeid(T)][e.id] = new T(component);
    }

    template <typename T>
    bool Has(Entity e) const {
        auto it = components.find(typeid(T));
        if (it == components.end())
            return false;

        return it->second.count(e.id) > 0;
    }

    template <typename T>
    T& Get(Entity e) {
        return *static_cast<T*>(components[typeid(T)][e.id]);
    }

    template <typename... Components>
    std::vector<Entity> View() {
        std::vector<Entity> result;

        for (Entity e : entities) {
            if ((Has<Components>(e) && ...)) {
                result.push_back(e);
            }
        }

        return result;
    }

private:
    uint32_t next_id = 1;
    std::vector<Entity> entities;

    std::unordered_map<std::type_index,
        std::unordered_map<uint32_t, void*>> components;
};