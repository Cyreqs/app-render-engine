#ifndef WINDOW_H
#define WINDOW_H

#include "glad/glad.h"
#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

typedef enum {
    CURSOR_NORMAL,
    CURSOR_HIDDEN,
    CURSOR_DISABLED,
} CursorMode;


void window_init(int width, int height, const char *title);
void window_shutdown(void);

bool window_should_close(void);
void window_swap_buffers(void);
void window_poll_events(void);

void window_get_size(int *width, int *height);
float window_get_aspect_ratio(void);
void window_set_title(const char *title);

void window_set_cursor_mode (CursorMode mode);

void *window_get_handle(void);

void checkGLError(const char* where);

#endif