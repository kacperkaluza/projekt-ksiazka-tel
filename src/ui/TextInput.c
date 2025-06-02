/**
 * @file TextInput.c
 * @brief Implementacja pola wprowadzania tekstu z zaawansowanymi funkcjami edycji
 * 
 * Modu³ zapewnia interaktywne pole tekstowe z obs³ug¹:
 * - Kursora tekstowego z miganiem
 * - Zaznaczania tekstu
 * - Schowka (kopiuj/wklej)
 * - Tekstu zastêpczego (placeholder)
 * - Trybu tylko do odczytu
 */

#define _CRT_SECURE_NO_WARNINGS

#include "TextInput.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

/**
 * @brief Sta³e wewnêtrzne modu³u
 */
#define TEXT_PADDING_X 10        ///< Odstêp tekstu od krawêdzi w poziomie
#define TEXT_PADDING_Y 8         ///< Odstêp tekstu od krawêdzi w pionie
#define CURSOR_BLINK_RATE 0.5    ///< Czêstotliwoœæ migania kursora w sekundach

/**
 * @brief Oblicza pozycjê kursora na podstawie wspó³rzêdnej X myszy
 * 
 * @param input Pole tekstowe
 * @param mouse_x Wspó³rzêdna X myszy
 * @return int Pozycja kursora w tekœcie
 */
static int get_cursor_pos_from_x(TextInput* input, float mouse_x) {
    if (!input) return 0;
    
    ALLEGRO_FONT* font = font_constants_get(input->font_type);
    if (!font) return 0;
    
    // Calculate text start position
    float text_x = input->x + TEXT_PADDING_X;
    
    // If mouse is before text start, return beginning
    if (mouse_x <= text_x) return 0;
    
    // If mouse is after text end, return end
    const char* text = input->text[0] ? input->text : input->placeholder;
    if (mouse_x >= text_x + al_get_text_width(font, text)) {
        return (int)strlen(input->text);
    }
    
    // Find position by measuring text width at each character
    int pos = 0;
    int len = (int)strlen(input->text);
    char temp[TEXT_INPUT_MAX_LENGTH];
    
    for (pos = 1; pos <= len; pos++) {
        strncpy(temp, input->text, pos);
        temp[pos] = '\0';
        float width = al_get_text_width(font, temp);
        if (text_x + width >= mouse_x) {
            // Check if we're closer to previous or current position
            float prev_width = pos > 1 ? al_get_text_width(font, temp) : 0;
            if (mouse_x - (text_x + prev_width) < (text_x + width) - mouse_x) {
                return pos - 1;
            }
            return pos;
        }
    }
    
    return len;
}

/**
 * @brief Tworzy nowe pole wprowadzania tekstu
 * 
 * @param x Pozycja X pola
 * @param y Pozycja Y pola
 * @param width Szerokoœæ pola
 * @param height Wysokoœæ pola
 * @param placeholder Tekst zastêpczy
 * @param font_type Typ czcionki
 * @return TextInput* WskaŸnik na utworzone pole lub NULL w przypadku b³êdu
 */
TextInput* text_input_create(
    float x, float y, 
    float width, float height,
    const char* placeholder,
    FontType font_type
) {
    TextInput* input = (TextInput*)malloc(sizeof(TextInput));
    if (!input) return NULL;
    
    // Initialize input properties
    input->x = x;
    input->y = y;
    input->width = width;
    input->height = height;
    input->text[0] = '\0';
    input->cursor_pos = 0;
    input->selection_start = -1;
    input->selection_end = -1;
    input->has_focus = false;
    input->font_type = font_type;
    input->text_color = COLOR_TEXT;
    input->bg_color = COLOR_WHITE;
    input->border_color = COLOR_GRAY;
    input->focus_color = COLOR_BLUE;
    input->placeholder_color = COLOR_GRAY;
    input->last_blink_time = 0;
    input->cursor_visible = true;
    input->read_only = false;
    
    // Copy placeholder
    strncpy(input->placeholder, placeholder ? placeholder : "", sizeof(input->placeholder) - 1);
    input->placeholder[sizeof(input->placeholder) - 1] = '\0';
    
    return input;
}

/**
 * @brief Zwalnia zasoby pola tekstowego
 * 
 * @param input Pole do zniszczenia
 */
void text_input_destroy(TextInput* input) {
    if (input) {
        free(input);
    }
}

/**
 * @brief Rysuje pole tekstowe
 * 
 * @param input Pole do narysowania
 */
void text_input_draw(TextInput* input) {
    if (!input) return;
    
    ALLEGRO_FONT* font = font_constants_get(input->font_type);
    if (!font) return;
    
    // Draw input box background
    al_draw_filled_rectangle(
        input->x, input->y,
        input->x + input->width, input->y + input->height,
        input->bg_color
    );
    
    // Draw input box border - use focus_color if focused
    ALLEGRO_COLOR border = input->has_focus ? input->focus_color : input->border_color;
    al_draw_rectangle(
        input->x, input->y,
        input->x + input->width, input->y + input->height,
        border, 1.0f
    );
    
    // Calculate text start position
    float text_x = input->x + TEXT_PADDING_X;
    float text_y = input->y + (input->height - al_get_font_line_height(font)) / 2;
    
    // Draw text or placeholder
    if (input->text[0] != '\0') {
        // Draw selection background if there's a selection
        if (input->selection_start >= 0 && input->selection_start != input->selection_end) {
            int start = input->selection_start < input->selection_end ? 
                        input->selection_start : input->selection_end;
            int end = input->selection_start < input->selection_end ? 
                      input->selection_end : input->selection_start;
            
            // Measure text before selection
            char before[TEXT_INPUT_MAX_LENGTH];
            strncpy(before, input->text, start);
            before[start] = '\0';
            float before_width = al_get_text_width(font, before);
            
            // Measure selected text
            char selected[TEXT_INPUT_MAX_LENGTH];
            strncpy(selected, input->text + start, end - start);
            selected[end - start] = '\0';
            float selected_width = al_get_text_width(font, selected);
            
            // Draw selection background
            al_draw_filled_rectangle(
                text_x + before_width, text_y,
                text_x + before_width + selected_width, text_y + al_get_font_line_height(font),
                al_map_rgb(173, 214, 255)  // Light blue selection
            );
        }
        
        // Draw text
        al_draw_text(font, input->text_color, text_x, text_y, ALLEGRO_ALIGN_LEFT, input->text);
        
        // Draw cursor if focused and visible
        if (input->has_focus && input->cursor_visible && 
            input->selection_start == -1) { // Don't draw cursor if there's a selection
            
            // Measure text before cursor
            char before_cursor[TEXT_INPUT_MAX_LENGTH];
            strncpy(before_cursor, input->text, input->cursor_pos);
            before_cursor[input->cursor_pos] = '\0';
            float cursor_x = text_x + al_get_text_width(font, before_cursor);
            
            // Draw cursor line
            al_draw_line(
                cursor_x, text_y,
                cursor_x, text_y + al_get_font_line_height(font),
                input->text_color, 1.0f
            );
        }
    } else if (input->placeholder[0] != '\0') {
        // Draw placeholder text
        al_draw_text(font, input->placeholder_color, text_x, text_y, 
                    ALLEGRO_ALIGN_LEFT, input->placeholder);
        
        // Draw cursor if focused and visible
        if (input->has_focus && input->cursor_visible) {
            // Cursor at start position
            al_draw_line(
                text_x, text_y,
                text_x, text_y + al_get_font_line_height(font),
                input->text_color, 1.0f
            );
        }
    }
}

/**
 * @brief Obs³uguje zdarzenia dla pola tekstowego
 * 
 * @param input Pole tekstowe
 * @param ev Zdarzenie do obs³u¿enia
 * @return true jeœli zdarzenie zosta³o obs³u¿one
 */
bool text_input_handle_event(TextInput* input, ALLEGRO_EVENT* ev) {
    if (!input || !ev) return false;
    
    // Check for cursor blink timing
    double current_time = al_get_time();
    if (current_time - input->last_blink_time > CURSOR_BLINK_RATE) {
        input->last_blink_time = current_time;
        input->cursor_visible = !input->cursor_visible;
        // Return true to trigger redraw if focused
        if (input->has_focus) return true;
    }
    
    // Handle mouse click
    if (ev->type == ALLEGRO_EVENT_MOUSE_BUTTON_DOWN) {
        float mx = ev->mouse.x;
        float my = ev->mouse.y;
        
        // Check if click is inside input
        bool is_inside = mx >= input->x && mx <= input->x + input->width &&
                        my >= input->y && my <= input->y + input->height;
        
        // Toggle focus
        bool old_focus = input->has_focus;
        input->has_focus = is_inside;
        
        // Reset selection when losing focus
        if (!input->has_focus && old_focus) {
            input->selection_start = -1;
            input->selection_end = -1;
            return true;
        }
        
        // Set cursor position and reset selection if clicked inside
        if (is_inside) {
            input->cursor_pos = get_cursor_pos_from_x(input, mx);
            input->selection_start = -1; // Reset selection
            input->selection_end = -1;
            input->cursor_visible = true; // Make cursor visible immediately
            input->last_blink_time = current_time; // Reset blink timer
            return true;
        }
    }
    
    // If not focused, ignore keyboard events
    if (!input->has_focus || input->read_only) return false;
    
    // Handle keyboard input
    if (ev->type == ALLEGRO_EVENT_KEY_CHAR) {
        // Reset cursor blink
        input->cursor_visible = true;
        input->last_blink_time = current_time;
        
        int key = ev->keyboard.unichar;
        int keycode = ev->keyboard.keycode;
        
        // Delete selection if any
        if (input->selection_start >= 0 && input->selection_start != input->selection_end) {
            int start = input->selection_start < input->selection_end ? 
                        input->selection_start : input->selection_end;
            int end = input->selection_start < input->selection_end ? 
                      input->selection_end : input->selection_start;
            
            // Remove selected text
            memmove(input->text + start, input->text + end, strlen(input->text) - end + 1);
            input->cursor_pos = start;
            input->selection_start = -1;
            input->selection_end = -1;
        }
        
        // Handle special keys
        if (keycode == ALLEGRO_KEY_BACKSPACE) {
            if (input->selection_start >= 0 && input->selection_start != input->selection_end) {
                // Selection is already deleted above
            } else if (input->cursor_pos > 0) {
                memmove(input->text + input->cursor_pos - 1, input->text + input->cursor_pos, 
                        strlen(input->text) - input->cursor_pos + 1);
                input->cursor_pos--;
            }
            return true;
        }
        else if (keycode == ALLEGRO_KEY_DELETE) {
            if (input->selection_start >= 0 && input->selection_start != input->selection_end) {
                // Selection is already deleted above
            } else if (input->cursor_pos < (int)strlen(input->text)) {
                memmove(input->text + input->cursor_pos, input->text + input->cursor_pos + 1, 
                        strlen(input->text) - input->cursor_pos);
            }
            return true;
        }
        else if (keycode == ALLEGRO_KEY_LEFT) {
            if (input->cursor_pos > 0) {
                input->cursor_pos--;
            }
            input->selection_start = -1; // Clear selection
            return true;
        }
        else if (keycode == ALLEGRO_KEY_RIGHT) {
            if (input->cursor_pos < (int)strlen(input->text)) {
                input->cursor_pos++;
            }
            input->selection_start = -1; // Clear selection
            return true;
        }
        else if (keycode == ALLEGRO_KEY_HOME) {
            input->cursor_pos = 0;
            input->selection_start = -1; // Clear selection
            return true;
        }
        else if (keycode == ALLEGRO_KEY_END) {
            input->cursor_pos = (int)strlen(input->text);
            input->selection_start = -1; // Clear selection
            return true;
        }
        // For normal characters
        else if (key >= 32 && key <= 126) { // Printable ASCII
            // Check if there's room for more characters
            if (strlen(input->text) < TEXT_INPUT_MAX_LENGTH - 1) {
                // Make room for new character
                memmove(input->text + input->cursor_pos + 1, input->text + input->cursor_pos,
                        strlen(input->text) - input->cursor_pos + 1);
                // Insert character
                input->text[input->cursor_pos] = (char)key;
                input->cursor_pos++;
            }
            return true;
        }
    }
    
    // Add support for selection
    if (ev->type == ALLEGRO_EVENT_MOUSE_BUTTON_DOWN && ev->mouse.button == 1) {
        float mx = ev->mouse.x;
        if (mx >= input->x && mx <= input->x + input->width) {
            input->selection_start = get_cursor_pos_from_x(input, mx);
            input->selection_end = input->selection_start;
            input->cursor_pos = input->selection_start;
            return true;
        }
    }
    else if (ev->type == ALLEGRO_EVENT_MOUSE_AXES && ev->mouse.pressure > 0) {
        // Mouse drag for selection
        float mx = ev->mouse.x;
        if (input->selection_start >= 0) {
            input->selection_end = get_cursor_pos_from_x(input, mx);
            input->cursor_pos = input->selection_end;
            return true;
        }
    }
    
    return false;
}

/**
 * @brief Ustawia tekst w polu
 * 
 * @param input Pole tekstowe
 * @param text Tekst do ustawienia
 */
void text_input_set_text(TextInput* input, const char* text) {
    if (!input || !text) return;
    
    strncpy(input->text, text, TEXT_INPUT_MAX_LENGTH - 1);
    input->text[TEXT_INPUT_MAX_LENGTH - 1] = '\0';
    input->cursor_pos = (int)strlen(input->text);
    input->selection_start = -1;
    input->selection_end = -1;
}

/**
 * @brief Pobiera aktualny tekst z pola
 * 
 * @param input Pole tekstowe
 * @return const char* WskaŸnik na tekst lub NULL w przypadku b³êdu
 */
const char* text_input_get_text(TextInput* input) {
    if (!input) return NULL;
    return input->text;
}

/**
 * @brief Czyœci zawartoœæ pola
 * 
 * @param input Pole tekstowe
 */
void text_input_clear(TextInput* input) {
    if (!input) return;
    
    input->text[0] = '\0';
    input->cursor_pos = 0;
    input->selection_start = -1;
    input->selection_end = -1;
}

/**
 * @brief Ustawia fokus na polu
 * 
 * @param input Pole tekstowe
 * @param has_focus Czy pole ma mieæ fokus
 */
void text_input_set_focus(TextInput* input, bool has_focus) {
    if (!input) return;
    
    input->has_focus = has_focus;
    input->cursor_visible = has_focus; // Reset cursor visibility
    input->last_blink_time = al_get_time(); // Reset blink timer
}

/**
 * @brief Ustawia tryb tylko do odczytu
 * 
 * @param input Pole tekstowe
 * @param read_only Czy pole ma byæ tylko do odczytu
 */
void text_input_set_readonly(TextInput* input, bool read_only) {
    if (!input) return;
    
    input->read_only = read_only;
}