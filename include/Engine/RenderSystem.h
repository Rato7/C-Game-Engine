#pragma once

class World;

class RenderSystem {
public:
    void Init();
    void Update(World& world);
    void Shutdown();
};