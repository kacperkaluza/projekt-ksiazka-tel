#include "Window.h"
#include <allegro5/allegro.h>
#include <stdio.h>
#include <stdlib.h>

Window* window_create(int width, int height, const char* title) {
    Window* window = (Window*)malloc(sizeof(Window));
    if (!window) return NULL;

    window->display = al_create_display(width, height);

    if (!window->display) {
        free(window);
        return NULL;
    }
    al_set_window_title(window->display, title);

    window->queue = al_create_event_queue();
    if (!window->queue) {
        al_destroy_display(window->display);
        free(window);
        return NULL;
    }
    al_register_event_source(window->queue, al_get_display_event_source(window->display));

    return window;
}

void window_destroy(Window* window) {
    if (!window) return;
    if (window->queue) al_destroy_event_queue(window->queue);
    if (window->display) al_destroy_display(window->display);
    free(window);
}