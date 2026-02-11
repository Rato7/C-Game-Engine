#pragma once

#include <string>
#include <unordered_map>
#include <vector>
#include <iostream>

class AnimationSystem {
public:
    AnimationSystem() {};
    ~AnimationSystem() {};

    void Play(std::string name);
    void Stop();

    void Add(std::string name, std::vector<int> data);
    // void Remove(const char* name);

    void Update();

    int current_frame;

    bool playing = true;
    int animation_index = 0, animation_frame = 0;
    std::string current_animation;

    std::unordered_map<std::string, std::vector<int>> data;
};