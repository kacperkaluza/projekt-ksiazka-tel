#include "MainView.h"
#include <stdlib.h>
#include "../ui/Label.h"
#include "../types/contactType.h"
#include "../utils/contact/contact.h"
#include <stdio.h>
// Extern declaration to access contact_head from main.c
extern Contact* contact_head;

void main_view_create(int width, int height, const char* title) {
    Window* window = window_create(width, height, title);
    if (!window) return;
    main_view_loop(window);
    window_destroy(window);
}

void main_view_loop(Window* window) {
    bool running = true;
    while (running) {
        ALLEGRO_EVENT ev;
        al_wait_for_event(window->queue, &ev);

        if (ev.type == ALLEGRO_EVENT_DISPLAY_CLOSE) {
            running = false;
        }
        al_clear_to_color(al_map_rgb(255, 255, 255));

		draw_label(10, 10, "Lista Kontaków:", al_map_rgb(0, 0, 0));
        
        
        // Assume you have Contact* current = contact_head;
        int x = 10, y = 40;
        int row_height = 30;
        int col_widths[] = { 40, 100, 100, 120 }; // Example column widths

        // Draw header
        draw_label(x, y, "ID", al_map_rgb(0, 0, 0));
        draw_label(x + col_widths[0], y, "First Name", al_map_rgb(0, 0, 0));
        draw_label(x + col_widths[0] + col_widths[1], y, "Last Name", al_map_rgb(0, 0, 0));
        draw_label(x + col_widths[0] + col_widths[1] + col_widths[2], y, "Phone", al_map_rgb(0, 0, 0));

        // Draw rows
        y += row_height;
        Contact* current = contact_head;
        while (current) {
            char buf[32];
            sprintf_s(buf, sizeof(buf), "%d", current->id);
            draw_label(x, y, buf, al_map_rgb(0, 0, 0));
            draw_label(x + col_widths[0], y, current->firstname, al_map_rgb(0, 0, 0));
            draw_label(x + col_widths[0] + col_widths[1], y, current->lastname, al_map_rgb(0, 0, 0));
            draw_label(x + col_widths[0] + col_widths[1] + col_widths[2], y, current->phone, al_map_rgb(0, 0, 0));
            y += row_height;
            current = current->next;
        }

        // Optionally, draw grid lines
        int table_width = col_widths[0] + col_widths[1] + col_widths[2] + col_widths[3];
        for (int i = 0; i <= 4; ++i) {
            int col_x = x;
            for (int j = 0; j < i; ++j) col_x += col_widths[j];
            al_draw_line(col_x, 40, col_x, y, al_map_rgb(0, 0, 0), 1);
        }
        for (int i = 0, row_y = 40; row_y <= y; i++, row_y += row_height) {
            al_draw_line(x, row_y, x + table_width, row_y, al_map_rgb(0, 0, 0), 1);
        }

        al_flip_display();
    }
}