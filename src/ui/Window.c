#include "Window.h"
#include <allegro5/allegro.h>
#include <stdio.h>
#include <stdlib.h>

Window* window_create(int width, int height, const char* title) {
    Window* window = (Window*)malloc(sizeof(Window));
    if (!window) {
        fprintf(stderr, "Failed to allocate memory for window\n");
        return NULL;
    }

    window->display = al_create_display(width, height);
    if (!window->display) {
        fprintf(stderr, "Failed to create display\n");
        free(window);
        return NULL;
    }

    window->width = width;  // Initialize width
    window->height = height; // Initialize height

    al_set_window_title(window->display, title);

    window->queue = al_create_event_queue();
    if (!window->queue) {
        fprintf(stderr, "Failed to create event queue\n");
        al_destroy_display(window->display);
        free(window);
        return NULL;
    }

    // Register event sources
    al_register_event_source(window->queue, al_get_display_event_source(window->display));
    al_register_event_source(window->queue, al_get_keyboard_event_source());
    al_register_event_source(window->queue, al_get_mouse_event_source());

    return window;
}

void window_destroy(Window* window) {
    if (window) {
        if (window->queue) al_destroy_event_queue(window->queue);
        if (window->display) al_destroy_display(window->display);
        free(window);
    }
}