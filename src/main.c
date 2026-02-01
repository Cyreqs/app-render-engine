#include <stdio.h>
#include <stdlib.h>

// Other includes from elsewhere
#include <cglm/cglm.h>

#include <freetype2/ft2build.h>
#include FT_FREETYPE_H  

#include "window.h"
#include "text.h"
#include "shader.h"

void RenderText(Shader shader, char *text, float x, float y, float scale, vec3 color);

static int screenWidth = 1280;
static int screenHeight = 720;

static int baseTextSize = 16; // pxls

float deltaTime = 0.0f;
float lastTime = 0.0f;

int main(void) {

    window_init(screenWidth, screenHeight, "UITestwindow");
    glViewport(0, 0, screenWidth, screenHeight);
    glfwSwapInterval(0);

    // Shaders

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA); 
    Shader textShader = sprogram_from_files("assets/shaders/text.vert", "assets/shaders/text.frag");

    useProgram(textShader);
    shader_set_i(textShader, "text", 0);
    mat4 projection;
    glm_ortho(0.0f, (float)screenWidth, 0.0f, (float)screenHeight, 0.0f, 100.0f, projection);
    shader_set_m4(textShader, "projection", projection);
    checkGLError("After shader setup");

    FontInit();


    while(!window_should_close()) {

        glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
           glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        RenderText(textShader, "Sorry finlay i love you dearly and i will cuddle with you for the rest of eternity", 25.0f, 25.0f, 1.0f, (vec3){0.5, 0.8f, 0.2f});
        RenderText(textShader, "Little sample text up the top here...", 540.0f, 570.0f, 0.5f, (vec3){0.3, 0.7f, 0.9f});

        double currTime = glfwGetTime();
        deltaTime = currTime - lastTime;
        lastTime = currTime;
        double frameRate = 1.0f / deltaTime;

        char buffer[32];
        sprintf(buffer, "%.0lf FPS", frameRate);
        RenderText(textShader, buffer, (float)(10), (float)(screenHeight - 10 - baseTextSize), 1.0f, (vec3){0.5, 0.8f, 0.2f});
        
        window_swap_buffers();
        glfwPollEvents();

    }


    return 0;
}