#pragma once
#include <allegro5/allegro_color.h>
#include "../contact/ContactType.h"
#include "../constants/FontConstants.h"
#include "Button.h"

// Maximum number of buttons per table
#define MAX_TABLE_BUTTONS 100

// Callback function for table row action buttons
typedef void (*TableRowButtonCallback)(Contact* contact, void* user_data);

// Helper structure for button callbacks
typedef struct RowButtonData {
    Contact* contact;
    TableRowButtonCallback callback;
    void* user_data;
} RowButtonData;

// Structure to hold table row button information
typedef struct TableRowButtons {
    Button* buttons[MAX_TABLE_BUTTONS];
    int button_count;
} TableRowButtons;

// Button click handler for row buttons
void row_button_click_handler(void* user_data);

// Create table row buttons container
TableRowButtons* table_row_buttons_create();

// Destroy table row buttons container
void table_row_buttons_destroy(TableRowButtons* buttons);

// Clear all buttons from container (without destroying)
void table_row_buttons_clear(TableRowButtons* buttons);

// Handle events for all table row buttons
bool table_row_buttons_handle_event(TableRowButtons* buttons, ALLEGRO_EVENT* ev);

// Draws a contact table at (x, y) with given column widths and row height.
// headers: array of header strings, header_count: number of columns
// scroll_row: first row to display, max_visible_rows: how many rows to display
void table_display_draw(
    int x, int y,
    int row_height,
    const int* col_widths, int header_count,
    const char** headers,
    Contact* contact_head,
    FontType fontType,
    ALLEGRO_COLOR header_color,
    ALLEGRO_COLOR cell_color,
    ALLEGRO_COLOR grid_color,
    int scroll_row,
    int max_visible_rows,
    TableRowButtonCallback edit_callback,
    TableRowButtonCallback delete_callback,
    void* user_data,
    TableRowButtons* row_buttons
);

// Helper to format address for display
void format_address(const Contact* contact, char* buf, int bufsize);