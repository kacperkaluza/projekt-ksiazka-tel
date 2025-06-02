#pragma once

#include <allegro5/allegro.h>
#include <allegro5/allegro_font.h>
#include <allegro5/allegro_primitives.h>
#include <stdbool.h>
#include "../constants/FontConstants.h"
#include "Colors.h"

// Maximum length of text in an input field
#define INPUT_MAX_LENGTH 256

// Input field validation types
typedef enum {
    INPUT_VALIDATE_NONE,
    INPUT_VALIDATE_ALPHA,         // Letters only
    INPUT_VALIDATE_NUMERIC,       // Numbers only
    INPUT_VALIDATE_ALPHANUMERIC,  // Letters and numbers
    INPUT_VALIDATE_PHONE,         // Phone number format
    INPUT_VALIDATE_REQUIRED,      // Field cannot be empty
    INPUT_VALIDATE_ALPHA_REQUIRED,// Letters only and required
    INPUT_VALIDATE_NUMERIC_REQUIRED // Numbers only and required
} InputValidationType;

// Input field structure
typedef struct {
    float x, y;                    // Position
    float width, height;           // Size
    char text[INPUT_MAX_LENGTH];   // Current text content
    int cursor_pos;                // Current cursor position in text
    int selection_start;           // Start of text selection (-1 if no selection)
    int selection_end;             // End of text selection
    bool has_focus;                // Whether the field currently has input focus
    bool is_password;              // Whether to display text as asterisks (for passwords)
    FontType font_type;            // Font to use for text display
    ALLEGRO_COLOR text_color;      // Color of text
    ALLEGRO_COLOR bg_color;        // Background color
    ALLEGRO_COLOR border_color;    // Border color
    ALLEGRO_COLOR focus_color;     // Border color when focused
    char label[64];                // Label text
    InputValidationType validation_type; // Type of validation to perform
    char placeholder[64];          // Placeholder text when empty
    int max_length;                // Maximum character limit (<= INPUT_MAX_LENGTH)
    bool has_validation_error;     // Whether the field has a validation error
    ALLEGRO_COLOR error_color;     // Color to indicate validation error
} InputField;


// Create a new input field
InputField* input_field_create(float x, float y, float width, float height, 
                             const char* label, const char* placeholder,
                             FontType font_type, bool is_password,
                             InputValidationType validation_type, int max_length);

// Destroy input field and free resources
void input_field_destroy(InputField* field);

// Draw input field
void input_field_draw(InputField* field);

// Handle input events (keyboard, mouse)
// Returns true if the field handled the event, false otherwise
bool input_field_handle_event(InputField* field, ALLEGRO_EVENT* ev);

// Set input field text
void input_field_set_text(InputField* field, const char* text);

// Get input field text
const char* input_field_get_text(InputField* field);

// Check if input field text is valid according to validation type
bool input_field_is_valid(InputField* field);

// Clear input field text
void input_field_clear(InputField* field);

// Set input field focus
void input_field_set_focus(InputField* field, bool has_focus);

// Set validation error state for input field
void input_field_set_validation_error(InputField* field, bool has_error);