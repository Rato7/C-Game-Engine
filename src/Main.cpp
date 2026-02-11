#include <SDL2/SDL.h>
#include <GL/gl.h>
#include <iostream>

#include "ImGui/imgui.h"
#include "ImGui/imgui_impl_opengl2.h"
#include "ImGui/imgui_impl_sdl2.h"

#include "Engine/ECS/World.h"
#include "Engine/RenderSystem.h"

#include "Engine/ECS/Components/Texture.h"
#include "Engine/ECS/Components/Sprite.h"
#include "Engine/ECS/Components/Entity.h"
#include "Engine/ECS/Components/Transform2D.h"
#include "Engine/ECS/Components/AnimationSystem.h"

#include "Engine/Input.h"

#undef main

int main() {
    // SDL + OPENGL INIT
    SDL_Init(SDL_INIT_VIDEO);

    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 2);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 1);

    SDL_Window* window = SDL_CreateWindow(
        "SDL2 + OpenGL",
        SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
        800, 600,
        SDL_WINDOW_OPENGL
    );

    SDL_GLContext ctx = SDL_GL_CreateContext(window);

    // ============================
    // OPENGL SETUP
    // ============================
    RenderSystem renderer;
    renderer.Init();

    // ============================
    // IMGUI SETUP
    // ============================
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGui::StyleColorsClassic();

    ImGui_ImplSDL2_InitForOpenGL(window, ctx);
    ImGui_ImplOpenGL2_Init();

    // ============================
    // ENGINE OBJECTS
    // ============================
    World world;

    Texture player_texture;
    player_texture.Load("data/player-spritesheet.png");

    Entity player = world.CreateEntity();
    AnimationSystem player_animation;

    std::vector<int> a1 = {0, 2, 4, 6};
    player_animation.Add("360 animation", a1);
    player_animation.Play("360 animation");

    Entity player2 = world.CreateEntity();

    world.Add(player, Transform2D {
        100.f, 200.f,
        64.f, 64.f,
        5.f, 5.f
    });

    world.Add(player, Sprite{
        &player_texture,
        16, 24,
        0, 0
    });

    world.Add(player, AnimationSystem{player_animation});

    // p2
    world.Add(player2, Transform2D {
        300.f, 200.f,
        64.f, 64.f,
        1.f, 0.5f
    });

    world.Add(player2, Sprite{
        &player_texture
    });

    // ============================
    // DELTA TIME
    // ============================
    Uint32 last_tick = SDL_GetTicks();

    bool running = true;
    SDL_Event e;

    while (running) {
        while (SDL_PollEvent(&e)) {
            ImGui_ImplSDL2_ProcessEvent(&e);

            if (e.type == SDL_QUIT) running = false;
        }
        // ============================
        // DELTA TIME
        // ============================
        Uint32 now = SDL_GetTicks();
        float delta = (now - last_tick) / 1000.0f;
        last_tick = now;

        // ============================
        // INPUT
        // ============================
        Input::Update();

        auto view = world.View<Transform2D>();

        Entity p1 = view[player.id-1];
        auto& t = world.Get<Sprite>(p1);
        auto& a = world.Get<AnimationSystem>(p1);

        float speed = 200.0f * delta;
        
        ImGui_ImplOpenGL2_NewFrame();
        ImGui_ImplSDL2_NewFrame();
        ImGui::NewFrame();
        ImGui::Begin("Debug");
        ImGui::Text("Player Properties");
        ImGui::InputInt("Player X", &t.frame_x);
        ImGui::Text("Animation frame: %d", a.animation_frame);
        ImGui::Text("Animation index: %d", a.animation_index);
        
        ImGui::End();

        // ============================
        // RENDER
        // ============================
        a.Update();
        
        renderer.Update(world);

        t.frame_x = a.current_frame;

        ImGui::Render();
        ImGui_ImplOpenGL2_RenderDrawData(ImGui::GetDrawData());

        SDL_GL_SwapWindow(window);

        // ============================
        // END FRAME
        // ============================
        Input::EndFrame();
    }

    renderer.Shutdown();

    SDL_GL_DeleteContext(ctx);
    SDL_DestroyWindow(window);

    ImGui_ImplOpenGL2_Shutdown();
    ImGui_ImplSDL2_Shutdown();
    ImGui::DestroyContext();

    SDL_Quit();
    return 0;
}
