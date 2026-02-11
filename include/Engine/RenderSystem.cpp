#include "RenderSystem.h"
#include "ECS/World.h"
#include "ECS/Components/Transform2D.h"
#include "ECS/Components/Entity.h"
#include "ECS/Components/Sprite.h"

#include <GL/gl.h>

void RenderSystem::Init() {
    glViewport(0, 0, 800, 600);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(0, 800, 600, 0, -1, 1);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    glEnable(GL_TEXTURE_2D);
}

void RenderSystem::Update(World& world) {
    glClearColor(0, 0, 0, 1);
    glClear(GL_COLOR_BUFFER_BIT);

    glLoadIdentity();

    for (Entity e : world.View<Transform2D, Sprite>()) {
    auto& transform = world.Get<Transform2D>(e);
    auto& sprite = world.Get<Sprite>(e);

    if (!sprite.texture)
        continue;

    glBindTexture(GL_TEXTURE_2D, sprite.texture->id);

    float x = transform.x;
    float y = transform.y;
    float w = sprite.width  * transform.scale_x;
    float h = sprite.height * transform.scale_y;

    float texW = (float)sprite.texture->width;
    float texH = (float)sprite.texture->height;

    float u0 = (sprite.frame_x * sprite.width) / texW;
    float v0 = (sprite.frame_y * sprite.height) / texH;
    float u1 = ((sprite.frame_x + 1) * sprite.width) / texW;
    float v1 = ((sprite.frame_y + 1) * sprite.height) / texH;

    glBegin(GL_QUADS);
        glTexCoord2f(u0, v0); glVertex2f(x,     y);
        glTexCoord2f(u1, v0); glVertex2f(x + w, y);
        glTexCoord2f(u1, v1); glVertex2f(x + w, y + h);
        glTexCoord2f(u0, v1); glVertex2f(x,     y + h);
    glEnd();
}

}

void RenderSystem::Shutdown() {

}