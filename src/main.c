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

unsigned int VAO, VBO;

struct Character charArray[128];

int main(void) {

    window_init(screenWidth, screenHeight, "UITestwindow");
    glViewport(0, 0, screenWidth, screenHeight);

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


    // FONT HANDLING
    // FONT HANDLING
    // FONT HANDLING

    FT_Library ft;
    // This function returns 0 on success
    if(FT_Init_FreeType(&ft)) {
        perror("Failed to initialise FreeType2");
        exit(1);
    }

    FT_Face ftFace;
    if(FT_New_Face(ft, "/usr/share/fonts/noto/NotoSans-Regular.ttf", 0, &ftFace)) {
        fprintf(stderr, "Failed to load font: add dis");
        exit(1);
    } else {

        FT_Set_Pixel_Sizes(ftFace, 0, 48);

        // Init all of the BMP for all characters that would be needed
        glPixelStorei(GL_UNPACK_ALIGNMENT, 1);

        for (size_t i = 0; i < 128; i++) {

            if(FT_Load_Char(ftFace, i, FT_LOAD_RENDER)) {
                fprintf(stderr, "Failed to load character: %ld", i);
                exit(1);
            }

            unsigned int texture;
            glGenTextures(1, &texture);
            glBindTexture(GL_TEXTURE_2D, texture);
            glTexImage2D (
                GL_TEXTURE_2D,
                0,
                GL_RED,
                ftFace->glyph->bitmap.width,
                ftFace->glyph->bitmap.rows,
                0,
                GL_RED,
                GL_UNSIGNED_BYTE,
                ftFace->glyph->bitmap.buffer
            );
            checkGLError("After glTexImage2D");

            // Tex params
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

            charArray[i].TextureID = texture;
            glm_vec2_copy((vec2){ftFace->glyph->bitmap.width, ftFace->glyph->bitmap.rows}, charArray[i].Size);
            glm_vec2_copy((vec2){ftFace->glyph->bitmap_left, ftFace->glyph->bitmap_top}, charArray[i].Bearing);
            charArray[i].Advance = ftFace->glyph->advance.x;
        }
    }
    // Deload fonts and other things
    FT_Done_Face(ftFace);
    FT_Done_FreeType(ft);


    // Init buffers
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(float) * 6 * 4, NULL, GL_DYNAMIC_DRAW);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 4, GL_FLOAT, GL_FALSE, 4 * sizeof(float), 0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);

    while(!window_should_close()) {

        glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
           glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        RenderText(textShader, "FINLAY DOUGLAS DEAN IS A PEDOHPILE", 25.0f, 25.0f, 1.0f, (vec3){0.5, 0.8f, 0.2f});
        RenderText(textShader, "Little sample text up the top here...", 540.0f, 570.0f, 0.5f, (vec3){0.3, 0.7f, 0.9f});
        
        window_swap_buffers();
        glfwPollEvents();

    }


    return 0;
}

// This was practically ripped off LearnOpenGL.com
void RenderText(Shader shader, char *text, float x, float y, float scale, vec3 color) {

    // activate corresponding render state	
    useProgram(shader);
    shader_set_v3(shader, "textColor", color);
    glActiveTexture(GL_TEXTURE0);
    glBindVertexArray(VAO);

    // This is extremely unsafe C
    for (size_t i = 0; i < strlen(text); i++) {
        struct Character ch = charArray[(int)text[i]];

        // This part of the code could be a breeding ground for bugs
        // These need to be adressed as arrays not vectors because of how CGLM treats them
        float xpos = x + ch.Bearing[0] * scale;
        float ypos = y - (ch.Size[1] - ch.Bearing[1]) * scale;

        // printf("Rednering char at: %f, %f\n", xpos, ypos);

        float w = ch.Size[0] * scale;
        float h = ch.Size[1] * scale;
        // update VBO for each character
        float vertices[6][4] = {
            { xpos,     ypos + h,   0.0f, 0.0f },            
            { xpos,     ypos,       0.0f, 1.0f },
            { xpos + w, ypos,       1.0f, 1.0f },

            { xpos,     ypos + h,   0.0f, 0.0f },
            { xpos + w, ypos,       1.0f, 1.0f },
            { xpos + w, ypos + h,   1.0f, 0.0f }           
        };
        // render glyph texture over quad
        glBindTexture(GL_TEXTURE_2D, ch.TextureID);
        // update content of VBO memory
        glBindBuffer(GL_ARRAY_BUFFER, VBO);
        glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(vertices), vertices); 
        glBindBuffer(GL_ARRAY_BUFFER, 0);
        // render quad
        glDrawArrays(GL_TRIANGLES, 0, 6);
        checkGLError("After glDrawArrays");
        // now advance cursors for next glyph (note that advance is number of 1/64 pixels)
        x += (ch.Advance >> 6) * scale; // bitshift by 6 to get value in pixels (2^6 = 64)
    }
    glBindVertexArray(0);
    glBindTexture(GL_TEXTURE_2D, 0);
}