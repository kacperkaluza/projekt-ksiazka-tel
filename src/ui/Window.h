#pragma once
#include <allegro5/allegro.h>
#include <allegro5/allegro_primitives.h>

typedef struct {
    ALLEGRO_DISPLAY* display;
    ALLEGRO_EVENT_QUEUE* queue;
    int width;  // Add width field
    int height; // Add height field
} Window;

Window* window_create(int width, int height, const char* title);
void window_destroy(Window* window);