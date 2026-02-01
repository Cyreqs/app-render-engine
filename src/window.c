#include "window.h"

// This is something that is only within the scope of the file
// This is always loaded into memory as long as the program is running
// this is fine as this is the only file that needs to use this window data
static struct {

    GLFWwindow *handle;
    int width;
    int height;
    float deltaTime;
    float lastFrame;

} gl_window = {0};



void window_init(int width, int height, const char *title) {

    if (!glfwInit()) {
        printf("GLFW3 Initialisation failed!");
        exit(1);
    };
    // Set the version to 3.3
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    gl_window.handle = glfwCreateWindow(width, height, title, NULL, NULL);
    gl_window.width = width;
    gl_window.height = height;
    if (!gl_window.handle) {
        printf("Window Initialisation failed!");
        glfwTerminate();
        exit(1);
    }

    glfwMakeContextCurrent(gl_window.handle);

    if(!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        printf("Failed to initialise GLAD!");
        exit(1);
    }

    glEnable(GL_DEPTH_TEST);
    glfwSetInputMode(gl_window.handle, GLFW_CURSOR, GLFW_CURSOR_NORMAL);

}

void window_shutdown(void) {
    if(gl_window.handle) {
        glfwDestroyWindow(gl_window.handle);
        gl_window.handle = NULL;
    }

    glfwTerminate();
}

bool window_should_close(void) {
    return glfwWindowShouldClose(gl_window.handle);
}

void window_swap_buffers(void) {
    glfwSwapBuffers(gl_window.handle);
}

void window_poll_events(void) {
    glfwPollEvents();
}

void window_get_size(int *width, int *height) {
    if (width) *width = gl_window.width;
    if (height) *height = gl_window.height;
}

float window_get_aspect_ratio(void) {
    return (float)gl_window.width / (float)gl_window.height;
}

void window_set_title(const char *title) {
    glfwSetWindowTitle(gl_window.handle, title);
}

void window_set_cursor_mode (CursorMode mode) {

    switch (mode) {
        case CURSOR_NORMAL: (gl_window.handle, GLFW_CURSOR, GLFW_CURSOR_NORMAL); break;
        case CURSOR_HIDDEN: (gl_window.handle, GLFW_CURSOR, GLFW_CURSOR_HIDDEN); break;
        case CURSOR_DISABLED: (gl_window.handle, GLFW_CURSOR, GLFW_CURSOR_DISABLED); break;
        default: return;
    }

}

void *window_get_handle(void) {
    return gl_window.handle;
}

void checkGLError(const char* where) {
    GLenum err;
    while((err = glGetError()) != GL_NO_ERROR) {
        fprintf(stderr, "OpenGL error at %s: 0x%x\n", where, err);
    }
}