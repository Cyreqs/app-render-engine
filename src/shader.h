#ifndef SHADER_H
#define SHADER_H

#include "glad/glad.h"
#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>

#include <cglm/cglm.h>

#include <stdio.h>
#include <stdlib.h>

typedef struct {
    unsigned int ID;
} Shader;

unsigned int shader_from_file(const char* filepath, int shaderType);
Shader sprogram_from_files(const char* vertFile, const char* fragFile);
void useProgram(Shader shader);


// Various functions to set uniforms
void shader_set_i(Shader shader, const char *name, int input);
void shader_set_v3(Shader shader, const char *name, vec3 input);
void shader_set_m4(Shader shader, const char *name, mat4 input);



#endif