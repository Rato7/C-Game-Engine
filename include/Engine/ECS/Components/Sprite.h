#pragma once

#include "Texture.h"

struct Sprite {
    Texture* texture = nullptr;
    
    float width = 32;
    float height = 32;

    int frame_x = 0;
    int frame_y = 0;
};