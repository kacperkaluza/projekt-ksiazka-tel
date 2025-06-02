#define _CRT_SECURE_NO_WARNINGS

/**
 * @file InputField.c
 * @brief Implementacja pola wprowadzania tekstu z walidacj¹
 * 
 * Modu³ zapewnia funkcjonalnoœæ pola tekstowego z obs³ug¹:
 * - Walidacji wprowadzanych danych
 * - Kursora tekstowego
 * - Zaznaczania tekstu
 * - Pól wymaganych
 * - Hase³ (maskowanie znaków)
 * - Etykiet i tekstów podpowiedzi
 */

#include "InputField.h"
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

/**
 * @brief Sprawdza poprawnoœæ pojedynczego znaku wed³ug typu walidacji
 * 
 * @param c Znak do sprawdzenia
 * @param validation_type Typ walidacji
 * @return true jeœli znak jest dozwolony, false w przeciwnym razie
 */
static bool is_valid_char(char c, InputValidationType validation_type) {
    switch (validation_type) {
    case INPUT_VALIDATE_ALPHA:
    case INPUT_VALIDATE_ALPHA_REQUIRED:
        return isalpha(c) || c == ' ' || c == '-';

    case INPUT_VALIDATE_NUMERIC:
    case INPUT_VALIDATE_NUMERIC_REQUIRED:
        return isdigit(c);

    case INPUT_VALIDATE_ALPHANUMERIC:
        return isalnum(c) || c == ' ' || c == '-';

    case INPUT_VALIDATE_PHONE:
        return isdigit(c) || c == '+' || c == '-' || c == '(' || c == ')' || c == ' ';

    case INPUT_VALIDATE_REQUIRED:
    case INPUT_VALIDATE_NONE:
    default:
        return true;
    }
}

/**
 * @brief Sprawdza poprawnoœæ ca³ego tekstu wed³ug typu walidacji
 * 
 * @param text Tekst do sprawdzenia
 * @param validation_type Typ walidacji
 * @return true jeœli tekst jest poprawny, false w przeciwnym razie
 */
static bool validate_text(const char* text, InputValidationType validation_type) {
    // Check for required fields first
    if ((validation_type == INPUT_VALIDATE_REQUIRED ||
        validation_type == INPUT_VALIDATE_ALPHA_REQUIRED ||
        validation_type == INPUT_VALIDATE_NUMERIC_REQUIRED) &&
        (!text || *text == '\0')) {
        return false;  // Empty text is invalid for required fields
    }

    // Empty text is considered valid for non-required fields
    if (!text || *text == '\0') return true;

    int len = strlen(text);

    // Basic validation - check each character
    for (int i = 0; i < len; i++) {
        // For alpha and alpha_required
        if ((validation_type == INPUT_VALIDATE_ALPHA ||
            validation_type == INPUT_VALIDATE_ALPHA_REQUIRED) &&
            !(isalpha(text[i]) || text[i] == ' ' || text[i] == '-')) {
            return false;
        }

        // For numeric and numeric_required
        if ((validation_type == INPUT_VALIDATE_NUMERIC ||
            validation_type == INPUT_VALIDATE_NUMERIC_REQUIRED) &&
            !isdigit(text[i])) {
            return false;
        }

        // For alphanumeric
        if (validation_type == INPUT_VALIDATE_ALPHANUMERIC &&
            !(isalnum(text[i]) || text[i] == ' ' || text[i] == '-')) {
            return false;
        }

        // For phone
        if (validation_type == INPUT_VALIDATE_PHONE &&
            !(isdigit(text[i]) || text[i] == '+' || text[i] == '-' ||
                text[i] == '(' || text[i] == ')' || text[i] == ' ')) {
            return false;
        }
    }

    // Additional format-specific validation
    switch (validation_type) {
    case INPUT_VALIDATE_PHONE:
        // Basic phone validation - check minimum digits
    {
        int digit_count = 0;
        for (int i = 0; i < len; i++) {
            if (isdigit(text[i])) digit_count++;
        }
        if (digit_count < 7) return false;  // At least 7 digits in a phone number
    }
    break;

    default:
        break;
    }

    return true;
}

/**
 * @brief Tworzy nowe pole wprowadzania tekstu
 * 
 * @param x Pozycja X pola
 * @param y Pozycja Y pola
 * @param width Szerokoœæ pola
 * @param height Wysokoœæ pola
 * @param label Etykieta pola (mo¿e byæ NULL)
 * @param placeholder Tekst podpowiedzi (mo¿e byæ NULL)
 * @param font_type Typ czcionki
 * @param is_password Czy pole jest polem has³a
 * @param validation_type Typ walidacji
 * @param max_length Maksymalna d³ugoœæ tekstu
 * @return InputField* WskaŸnik na utworzone pole lub NULL w przypadku b³êdu
 */
InputField* input_field_create(float x, float y, float width, float height, 
                             const char* label, const char* placeholder,
                             FontType font_type, bool is_password,
                             InputValidationType validation_type, int max_length) {
    InputField* field = (InputField*)malloc(sizeof(InputField));
    if (!field) return NULL;
    
    field->x = x;
    field->y = y;
    field->width = width;
    field->height = height;
    field->font_type = font_type;
    field->is_password = is_password;
    field->has_focus = false;
    field->cursor_pos = 0;
    field->selection_start = -1;
    field->selection_end = -1;
    field->validation_type = validation_type;
    
    // Set colors
    field->text_color = COLOR_TEXT;
    field->bg_color = COLOR_WHITE;
    field->border_color = COLOR_GRAY;
    field->focus_color = COLOR_BLUE;
    
    // Initialize text buffer
    field->text[0] = '\0';
    
    // Copy label
    if (label) {
        strncpy(field->label, label, sizeof(field->label) - 1);
        field->label[sizeof(field->label) - 1] = '\0';
    } else {
        field->label[0] = '\0';
    }
    
    // Copy placeholder
    if (placeholder) {
        strncpy(field->placeholder, placeholder, sizeof(field->placeholder) - 1);
        field->placeholder[sizeof(field->placeholder) - 1] = '\0';
    } else {
        field->placeholder[0] = '\0';
    }
    
    // Set maximum length, enforce limits
    if (max_length > 0 && max_length <= INPUT_MAX_LENGTH) {
        field->max_length = max_length;
    } else {
        field->max_length = INPUT_MAX_LENGTH - 1;
    }
    
    return field;
}

/**
 * @brief Zwalnia zasoby pola wprowadzania
 * 
 * @param field Pole do zniszczenia
 */
void input_field_destroy(InputField* field) {
    if (field) {
        free(field);
    }
}

/**
 * @brief Rysuje pole wprowadzania
 * 
 * @param field Pole do narysowania
 */
void input_field_draw(InputField* field) {
    if (!field) return;
    
    // Get font
    ALLEGRO_FONT* font = font_constants_get(field->font_type);
    if (!font) return;
    
    // Draw label if present
    if (field->label[0] != '\0') {
        al_draw_text(font, field->text_color, field->x, field->y - 20, 0, field->label);
    }
    
    // Choose background color - slightly tint the background when focused
    ALLEGRO_COLOR bg_color = field->bg_color;
    if (field->has_focus) {
        // Create a light blue tint for focused fields
        bg_color = al_map_rgb(240, 248, 255); // Light blue background when focused
    }
    
    // Choose border color based on focus state
    ALLEGRO_COLOR border = field->has_focus ? field->focus_color : field->border_color;
    
    // Background
    al_draw_filled_rectangle(field->x, field->y, 
                           field->x + field->width, field->y + field->height, 
                           bg_color);
    
    // Border - make it thicker when focused
    float border_thickness = field->has_focus ? 2.0 : 1.0;
    al_draw_rectangle(field->x, field->y, 
                     field->x + field->width, field->y + field->height, 
                     border, border_thickness);
    
    // Calculate padding and text position
    float padding_x = 8;  // Horizontal padding inside the field
    float padding_y = (field->height - al_get_font_line_height(font)) / 2;
    
    // Determine text to display
    const char* display_text = field->text;
    char password_text[INPUT_MAX_LENGTH] = {""};
    
    if (field->is_password && field->text[0] != '\0') {
        // Create a string of asterisks for password
        int len = strlen(field->text);
        for (int i = 0; i < len; i++) {
            password_text[i] = '*';
        }
        password_text[len] = '\0';
        display_text = password_text;
    }
    
    // Draw placeholder if text is empty
    if (field->text[0] == '\0' && field->placeholder[0] != '\0') {
        al_draw_text(font, al_map_rgb(180, 180, 180), field->x + padding_x, 
                   field->y + padding_y, 0, field->placeholder);
    }
    // Draw actual text if not empty
    else if (field->text[0] != '\0') {
        al_draw_text(font, field->text_color, field->x + padding_x, 
                   field->y + padding_y, 0, display_text);
    }
    
    // Draw cursor if field has focus - regardless of whether there's text or not
    if (field->has_focus) {
        // Calculate cursor position
        int text_width = 0;
        
        // If cursor position is > 0 and we have text, calculate width up to cursor
        if (field->cursor_pos > 0 && field->text[0] != '\0') {
            char temp[INPUT_MAX_LENGTH];
            strncpy(temp, display_text, field->cursor_pos);
            temp[field->cursor_pos] = '\0';
            text_width = al_get_text_width(font, temp);
        }
        
        // Draw cursor as a vertical line
        float cursor_x = field->x + padding_x + text_width;
        
        // Make cursor more visible with animation based on current time
        double current_time = al_get_time();
        double blink_time = current_time - (int)current_time;  // Get fractional part (0.0-0.9999...)
        
        // Always draw the cursor when in the first half of the blink cycle
        if (blink_time < 0.3) {  // Visible for half a second
            al_draw_line(cursor_x, field->y + padding_y, 
                       cursor_x, field->y + field->height - padding_y, 
                       field->text_color, 2.0);  // Make cursor thicker
        }
    }
}

/**
 * @brief Obs³uguje zdarzenia dla pola wprowadzania
 * 
 * @param field Pole wprowadzania
 * @param ev Zdarzenie do obs³u¿enia
 * @return true jeœli zdarzenie zosta³o obs³u¿one, false w przeciwnym razie
 */
bool input_field_handle_event(InputField* field, ALLEGRO_EVENT* ev) {
    if (!field || !ev) return false;
    
    // Handle mouse events for focus
    if (ev->type == ALLEGRO_EVENT_MOUSE_BUTTON_DOWN) {
        if (ev->mouse.button == 1) {  // Left button
            // Check if mouse is inside the field
            bool inside = (ev->mouse.x >= field->x && ev->mouse.x <= field->x + field->width &&
                          ev->mouse.y >= field->y && ev->mouse.y <= field->y + field->height);
            
            if (inside) {
                // Set focus to this field
                field->has_focus = true;
                
                // Set cursor position based on click position
                ALLEGRO_FONT* font = font_constants_get(field->font_type);
                if (font) {
                    float padding_x = 8;
                    float click_x = ev->mouse.x - field->x - padding_x;
                    
                    // Find the closest character position
                    int best_pos = 0;
                    float min_dist = click_x;
                    
                    for (int i = 0; i <= strlen(field->text); i++) {
                        char temp[INPUT_MAX_LENGTH];
                        strncpy(temp, field->text, i);
                        temp[i] = '\0';
                        
                        float pos_x = al_get_text_width(font, temp);
                        float dist = fabs(click_x - pos_x);
                        
                        if (dist < min_dist) {
                            min_dist = dist;
                            best_pos = i;
                        }
                    }
                    
                    field->cursor_pos = best_pos;
                    field->selection_start = -1;
                    field->selection_end = -1;
                }
                
                return true;
            } else {
                // Remove focus if clicked elsewhere
                field->has_focus = false;
            }
        }
    }
    
    // Only handle keyboard events if field has focus
    if (!field->has_focus) return false;
    
    if (ev->type == ALLEGRO_EVENT_KEY_CHAR) {
        size_t text_len = strlen(field->text);
        int keycode = ev->keyboard.keycode;
        int unichar = ev->keyboard.unichar;
        
        // Handle control keys
        switch (keycode) {
            case ALLEGRO_KEY_BACKSPACE:
                if (field->cursor_pos > 0) {
                    // If there's a selection, delete it
                    if (field->selection_start >= 0) {
                        int start = field->selection_start;
                        int end = field->selection_end;
                        
                        if (start > end) {
                            int temp = start;
                            start = end;
                            end = temp;
                        }
                        
                        // Delete selected text
                        memmove(field->text + start, field->text + end, text_len - end + 1);
                        field->cursor_pos = start;
                        field->selection_start = -1;
                        field->selection_end = -1;
                    } else {
                        // Delete character before cursor
                        memmove(field->text + field->cursor_pos - 1, field->text + field->cursor_pos, 
                                text_len - field->cursor_pos + 1);
                        field->cursor_pos--;
                    }
                }
                return true;
                
            case ALLEGRO_KEY_DELETE:
                if (field->cursor_pos < text_len) {
                    // If there's a selection, delete it
                    if (field->selection_start >= 0) {
                        int start = field->selection_start;
                        int end = field->selection_end;
                        
                        if (start > end) {
                            int temp = start;
                            start = end;
                            end = temp;
                        }
                        
                        // Delete selected text
                        memmove(field->text + start, field->text + end, text_len - end + 1);
                        field->cursor_pos = start;
                        field->selection_start = -1;
                        field->selection_end = -1;
                    } else {
                        // Delete character at cursor
                        memmove(field->text + field->cursor_pos, field->text + field->cursor_pos + 1, 
                                text_len - field->cursor_pos);
                    }
                }
                return true;
                
            case ALLEGRO_KEY_LEFT:
                if (field->cursor_pos > 0) {
                    field->cursor_pos--;
                }
                field->selection_start = -1;
                field->selection_end = -1;
                return true;
                
            case ALLEGRO_KEY_RIGHT:
                if (field->cursor_pos < text_len) {
                    field->cursor_pos++;
                }
                field->selection_start = -1;
                field->selection_end = -1;
                return true;
                
            case ALLEGRO_KEY_HOME:
                field->cursor_pos = 0;
                field->selection_start = -1;
                field->selection_end = -1;
                return true;
                
            case ALLEGRO_KEY_END:
                field->cursor_pos = text_len;
                field->selection_start = -1;
                field->selection_end = -1;
                return true;
                
            case ALLEGRO_KEY_TAB:
                // Tab should move focus to next field, not handled here
                return false;
        }
        
        // Handle text input
        if (unichar >= 32 && unichar < 127) {  // Printable ASCII
            char c = (char)unichar;
            
            // Check if character is valid for this field
            if (!is_valid_char(c, field->validation_type)) {
                return true;  // Handled but ignored
            }
            
            // Check if field is full
            if (text_len >= field->max_length) {
                return true;  // Handled but ignored
            }
            
            // If there's a selection, delete it first
            if (field->selection_start >= 0) {
                int start = field->selection_start;
                int end = field->selection_end;
                
                if (start > end) {
                    int temp = start;
                    start = end;
                    end = temp;
                }
                
                // Delete selected text
                memmove(field->text + start, field->text + end, text_len - end + 1);
                field->cursor_pos = start;
                field->selection_start = -1;
                field->selection_end = -1;
                text_len = strlen(field->text); // update cached length after deletion
            }
            
            // Insert character at cursor position
            memmove(field->text + field->cursor_pos + 1, field->text + field->cursor_pos, 
                    text_len - field->cursor_pos + 1);
            field->text[field->cursor_pos] = c;
            field->cursor_pos++;
            
            return true;
        }
    }
    
    return false;
}

/**
 * @brief Ustawia tekst w polu wprowadzania
 * 
 * @param field Pole wprowadzania
 * @param text Tekst do ustawienia
 */
void input_field_set_text(InputField* field, const char* text) {
    if (!field || !text) return;
    
    // Copy text, limiting to max length
    strncpy(field->text, text, field->max_length);
    field->text[field->max_length] = '\0';
    
    // Reset cursor and selection
    field->cursor_pos = strlen(field->text);
    field->selection_start = -1;
    field->selection_end = -1;
}

/**
 * @brief Pobiera aktualny tekst z pola wprowadzania
 * 
 * @param field Pole wprowadzania
 * @return const char* WskaŸnik na tekst lub NULL w przypadku b³êdu
 */
const char* input_field_get_text(InputField* field) {
    if (!field) return NULL;
    return field->text;
}

/**
 * @brief Sprawdza czy zawartoœæ pola jest poprawna
 * 
 * @param field Pole wprowadzania
 * @return true jeœli zawartoœæ jest poprawna, false w przeciwnym razie
 */
bool input_field_is_valid(InputField* field) {
    if (!field) return false;
    
    return validate_text(field->text, field->validation_type);
}

/**
 * @brief Czyœci zawartoœæ pola
 * 
 * @param field Pole wprowadzania
 */
void input_field_clear(InputField* field) {
    if (!field) return;
    
    field->text[0] = '\0';
    field->cursor_pos = 0;
    field->selection_start = -1;
    field->selection_end = -1;
}

/**
 * @brief Ustawia fokus na polu
 * 
 * @param field Pole wprowadzania
 * @param has_focus Czy pole ma mieæ fokus
 */
void input_field_set_focus(InputField* field, bool has_focus) {
    if (!field) return;
    field->has_focus = has_focus;
}