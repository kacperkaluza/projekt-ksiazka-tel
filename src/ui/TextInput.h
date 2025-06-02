#pragma once

#include <allegro5/allegro.h>
#include <allegro5/allegro_font.h>
#include <allegro5/allegro_primitives.h>
#include <stdbool.h>
#include "../constants/FontConstants.h"
#include "Colors.h"

// Maximum text length for TextInput
#define TEXT_INPUT_MAX_LENGTH 128

// TextInput structure
typedef struct TextInput {
    float x, y;                     // Position
    float width, height;            // Size
    char text[TEXT_INPUT_MAX_LENGTH]; // Current text
    int cursor_pos;                 // Cursor position
    int selection_start;            // Selection start position (-1 for no selection)
    int selection_end;              // Selection end position
    bool has_focus;                 // Whether the input has focus
    FontType font_type;             // Font type for text
    ALLEGRO_COLOR text_color;       // Text color
    ALLEGRO_COLOR bg_color;         // Background color
    ALLEGRO_COLOR border_color;     // Border color
    ALLEGRO_COLOR focus_color;      // Border color when focused
    char placeholder[64];           // Placeholder text when empty
    ALLEGRO_COLOR placeholder_color; // Color for placeholder text
    float last_blink_time;          // Time for cursor blinking
    bool cursor_visible;            // Whether cursor is currently visible
    bool read_only;                 // Whether input is read-only
} TextInput;

// Create a new text input
TextInput* text_input_create(
    float x, float y, 
    float width, float height,
    const char* placeholder,
    FontType font_type
);

// Destroy text input and free resources
void text_input_destroy(TextInput* input);

// Draw text input
void text_input_draw(TextInput* input);

// Handle input events (keyboard, mouse)
// Returns true if the input handled the event, false otherwise
bool text_input_handle_event(TextInput* input, ALLEGRO_EVENT* ev);

// Set text in the input field
void text_input_set_text(TextInput* input, const char* text);

// Get text from the input field
const char* text_input_get_text(TextInput* input);

// Clear text input
void text_input_clear(TextInput* input);

// Set focus state
void text_input_set_focus(TextInput* input, bool has_focus);

// Set read-only state
void text_input_set_readonly(TextInput* input, bool read_only);