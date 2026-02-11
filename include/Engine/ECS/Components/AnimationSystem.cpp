#include "AnimationSystem.h"

void AnimationSystem::Play(std::string name) {
    this->playing = true;

    this->animation_index = 0;
    this->current_frame = 0;
    this->current_animation = name;
}

void AnimationSystem::Stop() {
    this->playing = false;
}

void AnimationSystem::Add(std::string name, std::vector<int> data) {
    this->data.insert({name, data});
}

void AnimationSystem::Update() {
    if (playing) {
        animation_index++;
    
        if (animation_index >= 30) {
            animation_index = 0;
            this->animation_frame++;

            if (this->animation_frame >= this->data[this->current_animation].size()) {
                this->animation_frame = 0;
            }
        }
    }
    
    this->current_frame = this->data[this->current_animation][this->animation_frame];
}