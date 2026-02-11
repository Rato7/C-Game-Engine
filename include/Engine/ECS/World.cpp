#include "World.h"

Entity World::CreateEntity() {
    Entity e{ next_id++ };
    entities.push_back(e);
    return e;
}