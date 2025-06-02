#pragma once

#include <allegro5/allegro.h>
#include <allegro5/allegro_font.h>
#include <allegro5/allegro_primitives.h>
#include <stdbool.h>
#include "../constants/FontConstants.h"
#include "Colors.h"

// Maximum number of items in a dropdown list
#define DROPDOWN_MAX_ITEMS 50
// Maximum length of an item's text
#define DROPDOWN_ITEM_MAX_LENGTH 128

// Forward declaration
typedef struct DropdownList DropdownList;

// Callback function for item selection
typedef void (*DropdownItemSelectedCallback)(int index, const char* value, void* user_data);

// Dropdown list structure
struct DropdownList {
    float x, y;                     // Position
    float width, height;            // Size of the closed dropdown
    float list_height;              // Height of the expanded dropdown list
    char items[DROPDOWN_MAX_ITEMS][DROPDOWN_ITEM_MAX_LENGTH];  // Array of items
    int item_count;                 // Number of items
    int selected_index;             // Currently selected item index (-1 for none)
    bool is_open;                   // Whether the dropdown is open showing the list
    bool has_focus;                 // Whether the dropdown has input focus
    FontType font_type;             // Font to use for text display
    ALLEGRO_COLOR text_color;       // Color of text
    ALLEGRO_COLOR bg_color;         // Background color
    ALLEGRO_COLOR border_color;     // Border color
    ALLEGRO_COLOR focus_color;      // Border color when focused
    ALLEGRO_COLOR hover_color;      // Background color for hovered item
    char label[64];                 // Label text
    char placeholder[64];           // Placeholder text when nothing selected
    int hover_index;                // Index of item being hovered (-1 for none)
    int scroll_offset;              // Scrolling offset (for lists with many items)
    int max_visible_items;          // Maximum number of visible items
    DropdownItemSelectedCallback on_item_selected;  // Callback when an item is selected
    void* user_data;                // User data passed to callback
};

// Create a new dropdown list
DropdownList* dropdown_list_create(
    float x, float y, 
    float width, float height,
    const char* label, 
    const char* placeholder,
    FontType font_type
);

// Destroy dropdown list and free resources
void dropdown_list_destroy(DropdownList* dropdown);

// Draw dropdown list
void dropdown_list_draw(DropdownList* dropdown);

// Handle input events (keyboard, mouse)
// Returns true if the dropdown handled the event, false otherwise
bool dropdown_list_handle_event(DropdownList* dropdown, ALLEGRO_EVENT* ev);

// Add an item to the dropdown list
// Returns the index of the added item, or -1 if the list is full
int dropdown_list_add_item(DropdownList* dropdown, const char* item_text);

// Clear all items from the dropdown list
void dropdown_list_clear(DropdownList* dropdown);

// Select an item by index
// Returns true if successful, false if the index is out of range
bool dropdown_list_select_item(DropdownList* dropdown, int index);

// Get the currently selected item's text
// Returns NULL if no item is selected
const char* dropdown_list_get_selected_text(DropdownList* dropdown);

// Get the currently selected item's index
// Returns -1 if no item is selected
int dropdown_list_get_selected_index(DropdownList* dropdown);

// Set focus state
void dropdown_list_set_focus(DropdownList* dropdown, bool has_focus);

// Set the callback function for item selection
void dropdown_list_set_item_selected_callback(
    DropdownList* dropdown, 
    DropdownItemSelectedCallback callback, 
    void* user_data
);