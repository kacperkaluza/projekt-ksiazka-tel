#pragma once

#include <allegro5/allegro.h>
#include <allegro5/allegro_font.h>
#include <allegro5/allegro_primitives.h>
#include "../constants/FontConstants.h"

// Button states
typedef enum {
    BUTTON_STATE_NORMAL,
    BUTTON_STATE_HOVER,
    BUTTON_STATE_PRESSED
} ButtonState;

// Function pointer type for button click handlers
typedef void (*ButtonClickHandler)(void* user_data);

// Button structure
typedef struct Button {
    float x, y;                     // Position
    float width, height;            // Size
    ALLEGRO_COLOR bg_color;         // Background color (normal state)
    ALLEGRO_COLOR hover_color;      // Background color when hovered
    ALLEGRO_COLOR pressed_color;    // Background color when pressed
    ALLEGRO_COLOR text_color;       // Text color
    char* label;                    // Optional button label (NULL if no label)
    FontType font_type;             // Font type for label
    ALLEGRO_BITMAP* icon;           // Optional button icon (NULL if no icon)
    ButtonState state;              // Current button state
    ButtonClickHandler on_click;    // Click callback function
    void* user_data;                // User data passed to click handler
} Button;

// Create a new button
Button* button_create(float x, float y, float width, float height, 
                     ALLEGRO_COLOR bg_color, ALLEGRO_COLOR text_color,
                     const char* label, FontType font_type);

// Create a button with an icon
Button* button_create_with_icon(float x, float y, float width, float height, 
                              ALLEGRO_COLOR bg_color, ALLEGRO_COLOR text_color,
                              const char* label, FontType font_type, 
                              ALLEGRO_BITMAP* icon);

// Free button resources
void button_destroy(Button* button);

// Draw button
void button_draw(Button* button);

// Handle mouse events for the button
// Returns 1 if button was clicked, 0 otherwise
int button_handle_event(Button* button, ALLEGRO_EVENT* ev);

// Set button click handler
void button_set_click_handler(Button* button, ButtonClickHandler handler, void* user_data);

// Set button colors
void button_set_colors(Button* button, ALLEGRO_COLOR bg_color, ALLEGRO_COLOR hover_color, 
                      ALLEGRO_COLOR pressed_color);