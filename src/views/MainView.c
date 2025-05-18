#define _CRT_SECURE_NO_WARNINGS

#include "MainView.h"
#include <stdlib.h>
#include "../ui/Label.h"
#include "../ui/TableDisplay.h"
#include "../types/contactType.h"
#include "../utils/contact/contact.h"
#include <stdio.h>
#include "../ui/FontConstants.h"
// Extern declaration to access contact_head from main.c
extern Contact* contact_head;

void main_view_create(int width, int height, const char* title) {
    // Initialize fonts with smaller size (18 instead of 24)
    font_constants_init(18);
    Window* window = window_create(width, height, title);
    if (!window) return;
    main_view_loop(window);
    window_destroy(window);
    font_constants_cleanup();
}

void main_view_loop(Window* window) {
    bool running = true;
    int scroll_row = 0;
    int max_visible_rows = 0;
    bool need_redraw = true;

    // Table display parameters - adjusted for smaller font
    int x = 10, y = 40;
    int row_height = 32;  // Reduced from 40 for smaller font
    
    // Adjusted column widths for Polish headers
    int col_widths[] = { 40, 100, 120, 120, 160, 100, 80 };
    
    // Updated headers to Polish
    const char* headers[] = { "ID", "Imię", "Nazwisko", "Telefon", "Adres", "Miasto", "Kraj" };
    int header_count = 7;

    while (running) {
        // Recalculate max_visible_rows in case window is resized
        int window_height = window->height;
        
        // Fix: Calculate max_visible_rows correctly
        // Account for the header row and margin at bottom
        int table_header_height = row_height;
        int table_start_y = y;
        int bottom_margin = 40; // Space at bottom of window
        
        // Available height for rows = window height - header position - header height - bottom margin
        int available_height = window_height - table_start_y - table_header_height - bottom_margin;
        
        // Calculate how many rows fit in available height
        max_visible_rows = available_height / row_height;
        if (max_visible_rows < 1) max_visible_rows = 1;
        
        printf("Window height: %d, Available height: %d, Row height: %d, Max visible rows: %d\n",
               window_height, available_height, row_height, max_visible_rows);

        ALLEGRO_EVENT ev;
        al_wait_for_event(window->queue, &ev);

        if (ev.type == ALLEGRO_EVENT_DISPLAY_CLOSE) {
            running = false;
        }
        // Handle keyboard for scrolling
        if (ev.type == ALLEGRO_EVENT_KEY_DOWN) {
            if (ev.keyboard.keycode == ALLEGRO_KEY_DOWN) {
                ++scroll_row;
                need_redraw = true;
                printf("KEY DOWN pressed, scroll_row=%d\n", scroll_row);
            } else if (ev.keyboard.keycode == ALLEGRO_KEY_UP) {
                --scroll_row;
                need_redraw = true;
                printf("KEY UP pressed, scroll_row=%d\n", scroll_row);
            } else if (ev.keyboard.keycode == ALLEGRO_KEY_PGDN) {
                scroll_row += max_visible_rows;
                need_redraw = true;
                printf("PAGE DOWN pressed, scroll_row=%d\n", scroll_row);
            } else if (ev.keyboard.keycode == ALLEGRO_KEY_PGUP) {
                scroll_row -= max_visible_rows;
                need_redraw = true;
                printf("PAGE UP pressed, scroll_row=%d\n", scroll_row);
            }
        }
        // Handle mouse wheel for scrolling
        if (ev.type == ALLEGRO_EVENT_MOUSE_AXES) {
            // Debug info - print mouse event info
            int mouse_event_count = 0;
            mouse_event_count++;
            printf("Mouse event #%d: dx=%d, dy=%d, dz=%d, x=%d, y=%d\n", 
                   mouse_event_count, ev.mouse.dx, ev.mouse.dy, ev.mouse.dz, 
                   ev.mouse.x, ev.mouse.y);
                   
            // Check if mouse wheel was moved
            if (ev.mouse.dz != 0) {
                // Scroll more lines at once for better feel
                int scroll_amount = 3;
                if (ev.mouse.dz < 0) { // scroll down (wheel away from user)
                    scroll_row += scroll_amount;
                    need_redraw = true;
                    printf("Mouse wheel DOWN, scroll_row=%d\n", scroll_row);
                } else if (ev.mouse.dz > 0) { // scroll up (wheel toward user)
                    scroll_row -= scroll_amount;
                    need_redraw = true;
                    printf("Mouse wheel UP, scroll_row=%d\n", scroll_row);
                }
            }
        }

        // Get total number of rows
        int total_rows = 0;
        for (Contact* c = contact_head; c; c = c->next) ++total_rows;

        // Clamp scroll_row
        if (scroll_row < 0) scroll_row = 0;
        int max_scroll_row = total_rows - max_visible_rows;
        if (max_scroll_row < 0) max_scroll_row = 0;
        if (scroll_row > max_scroll_row) scroll_row = max_scroll_row;

        // Only redraw when needed
        if (need_redraw) {
            al_clear_to_color(al_map_rgb(255, 255, 255));

            FontType fontType = FONT_TYPE_DISPLAY;

            draw_label(10, 10, "Lista Kontaków:", al_map_rgb(0, 0, 0), fontType);
            
            // Debug info on screen
            char debug_buf[128];
            sprintf_s(debug_buf, sizeof(debug_buf), "Total rows: %d, Visible rows: %d, Scroll row: %d", 
                    total_rows, max_visible_rows, scroll_row);
            draw_label(10, window->height - 30, debug_buf, al_map_rgb(0, 0, 0), fontType);

            table_display_draw(
                x, y,
                row_height,
                col_widths, header_count,
                headers,
                contact_head,
                fontType,
                al_map_rgb(0, 0, 0),      // header color
                al_map_rgb(0, 0, 0),      // cell color
                al_map_rgb(0, 0, 0),      // grid color
                scroll_row,
                max_visible_rows
            );

            al_flip_display();
            need_redraw = false;
        }
    }
}