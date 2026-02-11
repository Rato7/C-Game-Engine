#include "Input.h"
#include <cstring>

const Uint8* Input::current = nullptr;
Uint8 Input::previous[SDL_NUM_SCANCODES];

void Input::Update() {
    SDL_PumpEvents();
    current = SDL_GetKeyboardState(nullptr);

    static bool initializated = false;
    if (!initializated) {
        std::memcpy(previous, current, SDL_NUM_SCANCODES);
        initializated = true;
    }
}

void Input::EndFrame() {
    std::memcpy(previous, current, SDL_NUM_SCANCODES);
}

bool Input::IsKeyDown(SDL_Scancode key) {
    return current && current[key];
}

bool Input::IsKeyPressed(SDL_Scancode key) {
    return current && current[key] && !previous[key];
}

bool Input::IsKeyReleased(SDL_Scancode key) {
    return current && !current[key] && previous[key];
}