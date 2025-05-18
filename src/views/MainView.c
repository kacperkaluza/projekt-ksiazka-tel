#define _CRT_SECURE_NO_WARNINGS

#include "MainView.h"
#include <stdlib.h>
#include "../ui/Label.h"
#include "../ui/TableDisplay.h"
#include "../ui/Button.h"
#include "../ui/Colors.h"
#include "../types/contactType.h"
#include "../utils/contact/contact.h"
#include <stdio.h>
#include "../ui/FontConstants.h"
#include "ContactFormView.h"

// Extern declaration to access contact_head from main.c
extern Contact* contact_head;

// Forward declarations
static void add_contact_button_click(void* user_data);
static ALLEGRO_BITMAP* load_plus_icon();
static void handle_contact_submit(Contact* contact, void* user_data);

void main_view_create(int width, int height, const char* title) {
    // Initialize fonts with smaller size (18)
    font_constants_init(18);
    Window* window = window_create(width, height, title);
    if (!window) return;
    
    // Register contact form submit callback
    contact_form_set_submit_callback(handle_contact_submit, window);
    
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
    
    // Adjusted column widths for smaller font and Polish headers
    int col_widths[] = { 40, 100, 100, 120, 160, 100, 80 };
    
    // Updated headers to Polish
    const char* headers[] = { "ID", "Imię", "Nazwisko", "Telefon", "Adres", "Miasto", "Kraj" };
    int header_count = 7;
    
    // Create the "Add Contact" button
    ALLEGRO_BITMAP* plus_icon = load_plus_icon();
    Button* add_button = button_create_with_icon(
        window->width - 180, 10,  // Position in top right corner
        160, 30,                  // Button size
        COLOR_BUTTON_GREEN,       // Green background color
        COLOR_BUTTON_TEXT,        // White text color
        "Dodaj Kontakt", FONT_TYPE_BOLD, // Label and font
        plus_icon                  // Plus icon
    );
    
    // Set button click handler
    button_set_click_handler(add_button, add_contact_button_click, window);

    // Force initial redraw
    need_redraw = true;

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

        ALLEGRO_EVENT ev;
        al_wait_for_event(window->queue, &ev);

        if (ev.type == ALLEGRO_EVENT_DISPLAY_CLOSE) {
            running = false;
        }
        
        // Handle button events
        if (button_handle_event(add_button, &ev)) {
            // Button was clicked, need_redraw is set inside the callback if needed
        }
        
        // Handle keyboard for scrolling
        if (ev.type == ALLEGRO_EVENT_KEY_DOWN) {
            if (ev.keyboard.keycode == ALLEGRO_KEY_DOWN) {
                ++scroll_row;
                need_redraw = true;
            } else if (ev.keyboard.keycode == ALLEGRO_KEY_UP) {
                --scroll_row;
                need_redraw = true;
            } else if (ev.keyboard.keycode == ALLEGRO_KEY_PGDN) {
                scroll_row += max_visible_rows;
                need_redraw = true;
            } else if (ev.keyboard.keycode == ALLEGRO_KEY_PGUP) {
                scroll_row -= max_visible_rows;
                need_redraw = true;
            }
        }
        // Handle mouse wheel for scrolling
        if (ev.type == ALLEGRO_EVENT_MOUSE_AXES) {
            // Check if mouse wheel was moved
            if (ev.mouse.dz != 0) {
                // Scroll more lines at once for better feel
                int scroll_amount = 3;
                if (ev.mouse.dz < 0) { // scroll down (wheel away from user)
                    scroll_row += scroll_amount;
                } else if (ev.mouse.dz > 0) { // scroll up (wheel toward user)
                    scroll_row -= scroll_amount;
                }
                need_redraw = true;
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
            al_clear_to_color(COLOR_BACKGROUND);

            FontType fontType = FONT_TYPE_DISPLAY;

            draw_label(10, 10, "Lista Kontaków:", COLOR_TEXT, fontType);
            
            // Draw the add contact button
            button_draw(add_button);

            table_display_draw(
                x, y,
                row_height,
                col_widths, header_count,
                headers,
                contact_head,
                fontType,
                COLOR_TABLE_HEADER,   // Header color
                COLOR_TABLE_CELL,     // Cell color
                COLOR_GRID_LINE,      // Grid color
                scroll_row,
                max_visible_rows
            );

            al_flip_display();
            need_redraw = false;
        }
    }
    
    // Clean up resources
    button_destroy(add_button);
    if (plus_icon) {
        al_destroy_bitmap(plus_icon);
    }
}

// Function to load plus icon bitmap
static ALLEGRO_BITMAP* load_plus_icon() {
    // Create a small bitmap for plus icon (16x16)
    ALLEGRO_BITMAP* icon = al_create_bitmap(16, 16);
    if (!icon) return NULL;
    
    // Store current target and set our icon as target
    ALLEGRO_BITMAP* prev_target = al_get_target_bitmap();
    al_set_target_bitmap(icon);
    
    // Clear with transparent background
    al_clear_to_color(al_map_rgba(0, 0, 0, 0));
    
    // Draw plus sign (white)
    ALLEGRO_COLOR white = COLOR_WHITE;
    
    // Horizontal line
    al_draw_filled_rectangle(4, 7, 12, 9, white);
    
    // Vertical line
    al_draw_filled_rectangle(7, 4, 9, 12, white);
    
    // Restore previous target
    al_set_target_bitmap(prev_target);
    
    return icon;
}

// Button click handler for add contact button
static void add_contact_button_click(void* user_data) {
    Window* window = (Window*)user_data;
    
    printf("Add Contact button clicked!\n");
    
    // Open the contact form with no contact to edit (new contact)
    contact_form_view_create(window, NULL);
}

// Contact form submit callback
static void handle_contact_submit(Contact* contact, void* user_data) {
    Window* window = (Window*)user_data;
    
    if (contact) {
        printf("Contact form submitted: %s %s\n", contact->firstname, contact->lastname);
        
        // Add the new contact to the list with a new ID
        int new_id = 0;  // Find the next available ID
        Contact* current = contact_head;
        while (current) {
            if (current->id > new_id) {
                new_id = current->id;
            }
            current = current->next;
        }
        new_id++; // Increment to get the next available ID
        
        // Create a new contact and add it to the list
        Address addr = contact->address;
        contact_head = addContact(contact_head, new_id, 
            contact->firstname, contact->lastname, contact->phone, addr);
    }
}