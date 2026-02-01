#ifndef TEXT_H
#define TEXT_H

#include "glad/glad.h"
#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>

#include <cglm/cglm.h>

#include <freetype2/ft2build.h>
#include FT_FREETYPE_H  

#include "shader.h"

struct Character {
    unsigned int TextureID;
    vec2 Size;
    vec2 Bearing;
    unsigned int Advance;
};

void FontInit();
void RenderText(Shader shader, char *text, float x, float y, float scale, vec3 color);

#endif