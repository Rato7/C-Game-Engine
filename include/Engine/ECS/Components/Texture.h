#pragma once

#include <SDL2/SDL.h>
#include <GL/gl.h>
#include <string>

using TextureID = uint32_t;

class Texture {
public:
    Texture();
    ~Texture();

    bool Load(const std::string& path);

    TextureID id;
    int width;
    int height;
};