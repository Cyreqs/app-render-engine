#include "shader.h"

// Takes in a filepath and returns shader ID to be linked
// The shader ID should be like the two options and thats up to the
//      user to not mess that up:)
unsigned int shader_from_file(const char* filepath, int shaderType) {

    // Code to open a file and get the entire string out of it
    FILE *file = fopen(filepath, "rb");
    fseek(file, 0, SEEK_END);
    size_t fileLen = ftell(file);
    fseek(file, 0, SEEK_SET);

    // +1 to give way for the null terminator
    // And this needs to be dealloced after the file has been created
    char *fileString = (char *)malloc(fileLen + 1);
    fread(fileString, 1, fileLen, file);
    fileString[fileLen] = '\0';
    fclose(file);



    // Shader Code
    unsigned int Shader = glCreateShader(shaderType);
    // needs to be cast into a const char
    glShaderSource(Shader, 1, (const char **)&fileString, NULL);
    glCompileShader(Shader);
    
    // Success check here
    int success;
    glGetShaderiv(Shader, GL_COMPILE_STATUS, &success);
    if (!success) {
        char infoLog[512];
        glGetShaderInfoLog(Shader, 512, NULL, infoLog);
        fprintf(stderr, "Shader compilation failed!\n%s", infoLog);
    }
    
    free(fileString);
    return Shader;
}

Shader sprogram_from_files(const char* vertFile, const char* fragFile) {

    Shader shader;

    unsigned int vertShader = shader_from_file(vertFile, GL_VERTEX_SHADER);
    unsigned int fragShader = shader_from_file(fragFile, GL_FRAGMENT_SHADER);

    shader.ID = glCreateProgram();
    glAttachShader(shader.ID, vertShader);
    glAttachShader(shader.ID, fragShader);
    glLinkProgram(shader.ID);
    int success;

    glGetProgramiv(shader.ID, GL_LINK_STATUS, &success);
    if (!success) {
        char infoLog[512];
        glGetProgramInfoLog(shader.ID, 512, NULL, infoLog);
        fprintf(stderr, "Shader program linking failed!\n%s\n", infoLog);
    }

    glDeleteShader(vertShader);
    glDeleteShader(fragShader);

    return shader;

}

void useProgram(Shader shader) {
    glUseProgram(shader.ID);
}

void shader_set_v3(Shader shader, const char *name, vec3 input) {
    glUniform3fv(glGetUniformLocation(shader.ID, name), 1, input);
}

void shader_set_m4(Shader shader, const char *name, mat4 input) {
    glUniformMatrix4fv(glGetUniformLocation(shader.ID, name), 1, GL_FALSE, (float *)input);
}

void shader_set_i(Shader shader, const char *name, int input) {
    glUniform1i(glGetUniformLocation(shader.ID, name), input);
}