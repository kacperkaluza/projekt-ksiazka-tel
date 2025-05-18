#pragma once
#include <allegro5/allegro_color.h>
#include "../types/contactType.h"
#include "FontConstants.h"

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
    int max_visible_rows
);

// Helper to format address for display
void format_address(const Contact* contact, char* buf, int bufsize);