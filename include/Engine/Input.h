#pragma once
#include <SDL2/SDL.h>

class Input {
public:
    static void Update();
    static void EndFrame();

    static bool IsKeyDown(SDL_Scancode key);
    static bool IsKeyPressed(SDL_Scancode key);
    static bool IsKeyReleased(SDL_Scancode key);

private:
    static const Uint8* current;
    static Uint8 previous[SDL_NUM_SCANCODES];
};