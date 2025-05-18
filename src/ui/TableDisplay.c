#define _CRT_SECURE_NO_WARNINGS

#include "TableDisplay.h"
#include "Label.h"
#include <allegro5/allegro_primitives.h>
#include <allegro5/allegro_font.h>
#include <stdio.h>
#include <string.h>

// Use _snprintf_s for MSVC, snprintf otherwise
#ifdef _MSC_VER
    #define SNPRINTF(buf, size, fmt, ...) _snprintf_s(buf, size, _TRUNCATE, fmt, __VA_ARGS__)
#else
    #define SNPRINTF(buf, size, fmt, ...) snprintf(buf, size, fmt, __VA_ARGS__)
#endif

// Adjust cell padding for smaller font
#define CELL_H_PADDING 8   // Reduced from 12
#define CELL_V_PADDING 4   // Reduced from 8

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
) {
    int start_x = x;
    int start_y = y;
    int table_width = 0;
    int col_actual_widths[16]; // Support up to 16 columns

    // Get font and font metrics
    ALLEGRO_FONT* font = font_constants_get(fontType);
    int font_line_height = font ? al_get_font_line_height(font) : 24;
    
    // Use the specified row_height directly - don't adjust it
    int effective_row_height = row_height;

    printf("Table drawing: scroll_row=%d, max_visible_rows=%d, effective_row_height=%d\n", 
           scroll_row, max_visible_rows, effective_row_height);

    // Calculate actual column widths based on content
    for (int i = 0; i < header_count; ++i) {
        int max_width = col_widths[i];
        // Check header width
        if (font && headers[i]) {
            int w = al_get_text_width(font, headers[i]) + 2 * CELL_H_PADDING;
            if (w > max_width) max_width = w;
        }
        // Check all rows for this column
        Contact* current = contact_head;
        while (current) {
            const char* cell = "";
            char buf[256];
            switch (i) {
                case 0: SNPRINTF(buf, sizeof(buf), "%d", current->id); cell = buf; break;
                case 1: cell = current->firstname; break;
                case 2: cell = current->lastname; break;
                case 3: cell = current->phone; break;
                case 4: SNPRINTF(buf, sizeof(buf), "%s %s", current->address.street, current->address.number); cell = buf; break;
                case 5: cell = current->address.city; break;
                case 6: cell = current->address.country; break;
                default: break;
            }
            if (font && cell) {
                int w = al_get_text_width(font, cell) + 2 * CELL_H_PADDING;
                if (w > max_width) max_width = w;
            }
            current = current->next;
        }
        col_actual_widths[i] = max_width;
        table_width += max_width;
    }

    // Draw header
    int col_x = x;
    for (int i = 0; i < header_count; ++i) {
        draw_label(col_x + CELL_H_PADDING, y + CELL_V_PADDING, headers[i], header_color, fontType);
        col_x += col_actual_widths[i];
    }

    // Draw rows (with scrolling)
    int row_y = y + effective_row_height; // Start first row below header
    int row_idx = 0;
    Contact* current = contact_head;
    // Skip rows before scroll_row
    while (current && row_idx < scroll_row) {
        current = current->next;
        ++row_idx;
    }
    
    // Draw only up to max_visible_rows
    int drawn = 0;
    printf("Starting to draw rows from scroll_row=%d\n", scroll_row);
    while (current && drawn < max_visible_rows) {
        col_x = x;
        char buf[256];
        // ID
        SNPRINTF(buf, sizeof(buf), "%d", current->id);
        draw_label(col_x + CELL_H_PADDING, row_y + CELL_V_PADDING, buf, cell_color, fontType);
        col_x += col_actual_widths[0];
        // First Name
        draw_label(col_x + CELL_H_PADDING, row_y + CELL_V_PADDING, current->firstname, cell_color, fontType);
        col_x += col_actual_widths[1];
        // Last Name
        draw_label(col_x + CELL_H_PADDING, row_y + CELL_V_PADDING, current->lastname, cell_color, fontType);
        col_x += col_actual_widths[2];
        // Phone
        draw_label(col_x + CELL_H_PADDING, row_y + CELL_V_PADDING, current->phone, cell_color, fontType);
        col_x += col_actual_widths[3];
        // Address (street + number)
        SNPRINTF(buf, sizeof(buf), "%s %s", current->address.street, current->address.number);
        draw_label(col_x + CELL_H_PADDING, row_y + CELL_V_PADDING, buf, cell_color, fontType);
        col_x += col_actual_widths[4];
        // City
        draw_label(col_x + CELL_H_PADDING, row_y + CELL_V_PADDING, current->address.city, cell_color, fontType);
        col_x += col_actual_widths[5];
        // Country
        draw_label(col_x + CELL_H_PADDING, row_y + CELL_V_PADDING, current->address.country, cell_color, fontType);

        row_y += effective_row_height; // Move to next row
        current = current->next;
        ++drawn;
    }
    printf("Drew %d rows out of max_visible_rows=%d\n", drawn, max_visible_rows);

    // Draw grid lines
    int end_y = y + effective_row_height + drawn * effective_row_height;
    col_x = start_x;
    for (int i = 0; i <= header_count; ++i) {
        int cx = col_x;
        al_draw_line(cx, start_y, cx, end_y, grid_color, 1);
        if (i < header_count) col_x += col_actual_widths[i];
    }
    for (int grid_y = start_y; grid_y <= end_y; grid_y += effective_row_height) {
        al_draw_line(start_x, grid_y, start_x + table_width, grid_y, grid_color, 1);
    }
}