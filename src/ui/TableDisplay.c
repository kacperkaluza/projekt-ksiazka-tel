/**
 * @file TableDisplay.c
 * @brief Implementacja wyœwietlania tabeli kontaktów z przyciskami akcji
 * 
 * Modu³ odpowiada za rysowanie i zarz¹dzanie interaktywn¹ tabel¹ kontaktów,
 * w³¹czaj¹c w to przyciski edycji i usuwania dla ka¿dego wiersza.
 */

#define _CRT_SECURE_NO_WARNINGS

#include "TableDisplay.h"
#include "Label.h"
#include "Colors.h"
#include "../constants/IconConstants.h"
#include <allegro5/allegro_primitives.h>
#include <allegro5/allegro_font.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

/** @brief Odstêp poziomy tekstu w komórce */
#define CELL_H_PADDING 8

/** @brief Odstêp pionowy tekstu w komórce */
#define CELL_V_PADDING 4

/**
 * @brief Obs³uguje klikniêcie przycisku w wierszu tabeli
 * 
 * @param user_data WskaŸnik na dane przycisku (RowButtonData)
 */
void row_button_click_handler(void* user_data) {
    RowButtonData* data = (RowButtonData*)user_data;
    if (data && data->callback) {
        data->callback(data->contact, data->user_data);
        free(data);
    }
}

/**
 * @brief Tworzy kontener na przyciski wierszy tabeli
 * 
 * @return TableRowButtons* Nowy kontener lub NULL w przypadku b³êdu
 */
TableRowButtons* table_row_buttons_create() {
    TableRowButtons* buttons = (TableRowButtons*)malloc(sizeof(TableRowButtons));
    if (buttons) {
        buttons->button_count = 0;
        for (int i = 0; i < MAX_TABLE_BUTTONS; i++) {
            buttons->buttons[i] = NULL;
        }
    }
    return buttons;
}

/**
 * @brief Zwalnia zasoby kontenera przycisków
 * 
 * @param buttons Kontener do zniszczenia
 */
void table_row_buttons_destroy(TableRowButtons* buttons) {
    if (buttons) {
        table_row_buttons_clear(buttons);
        free(buttons);
    }
}

/**
 * @brief Czyœci wszystkie przyciski z kontenera
 * 
 * @param buttons Kontener do wyczyszczenia
 */
void table_row_buttons_clear(TableRowButtons* buttons) {
    if (buttons) {
        for (int i = 0; i < buttons->button_count; i++) {
            if (buttons->buttons[i]) {
                button_destroy(buttons->buttons[i]);
                buttons->buttons[i] = NULL;
            }
        }
        buttons->button_count = 0;
    }
}

/**
 * @brief Obs³uguje zdarzenia dla wszystkich przycisków w tabeli
 * 
 * @param buttons Kontener przycisków
 * @param ev Zdarzenie do obs³u¿enia
 * @return true jeœli zdarzenie zosta³o obs³u¿one
 */
bool table_row_buttons_handle_event(TableRowButtons* buttons, ALLEGRO_EVENT* ev) {
    if (!buttons || !ev) return false;
    
    bool handled = false;
    for (int i = 0; i < buttons->button_count; i++) {
        if (buttons->buttons[i]) {
            if (button_handle_event(buttons->buttons[i], ev)) {
                handled = true;
                break;
            }
        }
    }
    return handled;
}

/**
 * @brief Rysuje tabelê kontaktów z przyciskami akcji
 * 
 * Funkcja rysuje tabelê zawieraj¹c¹ dane kontaktów oraz przyciski
 * edycji i usuwania dla ka¿dego wiersza. Obs³uguje:
 * - Przewijanie wierszy
 * - Automatyczne dopasowanie szerokoœci kolumn
 * - Alternatywne kolory wierszy
 * - Interaktywne przyciski akcji
 * 
 * @param x Pozycja X tabeli
 * @param y Pozycja Y tabeli
 * @param row_height Wysokoœæ wiersza
 * @param col_widths Tablica szerokoœci kolumn
 * @param header_count Liczba kolumn
 * @param headers Tablica nag³ówków kolumn
 * @param contact_head Lista kontaktów
 * @param fontType Typ czcionki
 * @param header_color Kolor nag³ówków
 * @param cell_color Kolor tekstu w komórkach
 * @param grid_color Kolor linii siatki
 * @param scroll_row Numer pierwszego wyœwietlanego wiersza
 * @param max_visible_rows Maksymalna liczba widocznych wierszy
 * @param edit_callback Callback dla przycisku edycji
 * @param delete_callback Callback dla przycisku usuwania
 * @param user_data Dane u¿ytkownika dla callbacków
 * @param row_buttons Kontener na przyciski wierszy
 */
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
) {
    int start_x = x;
    int start_y = y;
    int table_width = 0;
    int col_actual_widths[16] = { 0 }; // Support up to 16 columns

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
                case 0: snprintf(buf, sizeof(buf), "%d", current->id); cell = buf; break;
                case 1: cell = current->firstname; break;
                case 2: cell = current->lastname; break;
                case 3: cell = current->phone; break;
                case 4: snprintf(buf, sizeof(buf), "%s %s", current->address.street, current->address.number); cell = buf; break;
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

    // Add additional columns for buttons
    int buttons_width = 90; // Increased width for buttons column
    table_width += buttons_width;

    // Draw header with improved styling
    int col_x = x;
    for (int i = 0; i < header_count; ++i) {
        // Draw header background
        al_draw_filled_rectangle(
            col_x, y,
            col_x + col_actual_widths[i], y + effective_row_height,
            COLOR_HEADER_BACKGROUND
        );
        // Draw header text centered vertically
        int text_y = y + (effective_row_height - font_line_height) / 2;
        draw_label(col_x + CELL_H_PADDING, text_y, headers[i], header_color, fontType);
        col_x += col_actual_widths[i];
    }

    // Add "Actions" header for the buttons column
    al_draw_filled_rectangle(
        col_x, y,
        col_x + buttons_width, y + effective_row_height,
        COLOR_HEADER_BACKGROUND
    );
    int text_y = y + (effective_row_height - font_line_height) / 2;
    draw_label(col_x + CELL_H_PADDING, text_y, "Akcje", header_color, fontType);

    // Clear the existing row buttons first
    table_row_buttons_clear(row_buttons);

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

        // Apply alternate row background colors for better readability
        ALLEGRO_COLOR row_bg_color = (drawn % 2 == 0) ? COLOR_ROW_EVEN : COLOR_ROW_ODD;
        
        // Draw row background
        al_draw_filled_rectangle(
            start_x, row_y,
            start_x + table_width, row_y + effective_row_height,
            row_bg_color
        );

        // Center text vertically in row for better alignment
        int cell_text_y = row_y + (effective_row_height - font_line_height) / 2;

        // ID
        snprintf(buf, sizeof(buf), "%d", current->id);
        draw_label(col_x + CELL_H_PADDING, cell_text_y, buf, cell_color, fontType);
        col_x += col_actual_widths[0];
        // First Name
        draw_label(col_x + CELL_H_PADDING, cell_text_y, current->firstname, cell_color, fontType);
        col_x += col_actual_widths[1];
        // Last Name
        draw_label(col_x + CELL_H_PADDING, cell_text_y, current->lastname, cell_color, fontType);
        col_x += col_actual_widths[2];
        // Phone
        draw_label(col_x + CELL_H_PADDING, cell_text_y, current->phone, cell_color, fontType);
        col_x += col_actual_widths[3];
        // Address (street + number)
        snprintf(buf, sizeof(buf), "%s %s", current->address.street, current->address.number);
        draw_label(col_x + CELL_H_PADDING, cell_text_y, buf, cell_color, fontType);
        col_x += col_actual_widths[4];
        // City
        draw_label(col_x + CELL_H_PADDING, cell_text_y, current->address.city, cell_color, fontType);
        col_x += col_actual_widths[5];
        // Country
        draw_label(col_x + CELL_H_PADDING, cell_text_y, current->address.country, cell_color, fontType);

        // Add Edit and Delete buttons with improved layout
        col_x += col_actual_widths[6]; // Move past the last data column
        
        // Create buttons for this row and add to the container
        Button* edit_button = button_create_with_icon(
            col_x + 10, row_y + (effective_row_height - 28) / 2.0f, // Center buttons vertically
            32, 28, // Slightly larger buttons for better touch targets
            COLOR_BUTTON_GREEN, COLOR_BUTTON_TEXT,
            NULL, fontType,
            icon_constants_get(ICON_EDIT)
        );
        
        Button* delete_button = button_create_with_icon(
            col_x + buttons_width - 42, row_y + (effective_row_height - 28) / 2.0f, // Better positioning
            32, 28,
            COLOR_BUTTON_RED, COLOR_BUTTON_TEXT,
            NULL, fontType,
            icon_constants_get(ICON_DELETE)
        );
        
        // Draw the buttons
        button_draw(edit_button);
        button_draw(delete_button);
        
        // Store buttons in the container if there's room
        if (row_buttons && row_buttons->button_count < MAX_TABLE_BUTTONS - 2) {
            // Add edit button
            row_buttons->buttons[row_buttons->button_count++] = edit_button;
            
            // Add delete button
            row_buttons->buttons[row_buttons->button_count++] = delete_button;
            
            // Store contact information for button callbacks
            Contact* row_contact = current;
            
            // Setup button click handlers
            if (edit_callback) {
                RowButtonData* edit_data = (RowButtonData*)malloc(sizeof(RowButtonData));
                if (edit_data) {
                    edit_data->contact = row_contact;
                    edit_data->callback = edit_callback;
                    edit_data->user_data = user_data;
                    button_set_click_handler(edit_button, row_button_click_handler, edit_data);
                }
            }
            
            if (delete_callback) {
                RowButtonData* delete_data = (RowButtonData*)malloc(sizeof(RowButtonData));
                if (delete_data) {
                    delete_data->contact = row_contact;
                    delete_data->callback = delete_callback;
                    delete_data->user_data = user_data;
                    button_set_click_handler(delete_button, row_button_click_handler, delete_data);
                }
            }
        }
        else {
            // No room in container, destroy buttons
            button_destroy(edit_button);
            button_destroy(delete_button);
        }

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
    
    // Draw the final vertical line for the action buttons column
    al_draw_line(col_x + buttons_width, start_y, col_x + buttons_width, end_y, grid_color, 1);
    
    // Draw horizontal grid lines
    for (int grid_y = start_y; grid_y <= end_y; grid_y += effective_row_height) {
        al_draw_line(start_x, grid_y, start_x + table_width, grid_y, grid_color, 1);
    }
}