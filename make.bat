@echo off

g++ src/Main.cpp include/Engine/*.cpp include/Engine/ECS/*.cpp include/Engine/ECS/Components/*.cpp include/ImGui/*.cpp -Iinclude -Llib -lSDL2 -lopengl32 -o bin/Game.exe