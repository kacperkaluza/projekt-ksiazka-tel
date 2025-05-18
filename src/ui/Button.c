#include "Button.h"
#include "Colors.h" // Add the Colors header
#include <stdlib.h>
#include <string.h>

Button* button_create(float x, float y, float width, float height, 
                     ALLEGRO_COLOR bg_color, ALLEGRO_COLOR text_color,
                     const char* label, FontType font_type) {
    Button* button = (Button*)malloc(sizeof(Button));
    if (!button) return NULL;

    button->x = x;
    button->y = y;
    button->width = width;
    button->height = height;
    button->bg_color = bg_color;
    button->text_color = text_color;
    
    // Set default hover and pressed colors
    // Check if we're using predefined button colors
    unsigned char r, g, b, a;
    unsigned char gr, gg, gb, ga;
    unsigned char rr, rg, rb, ra;
    
    // Get RGB values from provided color and predefined colors
    al_unmap_rgba(bg_color, &r, &g, &b, &a);
    al_unmap_rgba(COLOR_BUTTON_GREEN, &gr, &gg, &gb, &ga);
    al_unmap_rgba(COLOR_BUTTON_RED, &rr, &rg, &rb, &ra);
    
    // Compare RGB values to determine which color it is
    if (r == gr && g == gg && b == gb) { // It's green
        button->hover_color = COLOR_BUTTON_GREEN_HOVER;
        button->pressed_color = COLOR_BUTTON_GREEN_PRESSED;
    } else if (r == rr && g == rg && b == rb) { // It's red
        button->hover_color = COLOR_BUTTON_RED_HOVER;
        button->pressed_color = COLOR_BUTTON_RED_PRESSED;
    } else {
        // Use the helper functions for other colors
        button->hover_color = color_hover(bg_color);
        button->pressed_color = color_pressed(bg_color);
    }
    
    button->label = NULL;
    if (label) {
        size_t len = strlen(label) + 1;
        button->label = (char*)malloc(len);
        if (button->label) {
            #ifdef _MSC_VER
                strncpy_s(button->label, len, label, len - 1);
            #else
                strncpy(button->label, label, len - 1);
                button->label[len - 1] = '\0';
            #endif
        }
    }
    
    button->font_type = font_type;
    button->icon = NULL;
    button->state = BUTTON_STATE_NORMAL;
    button->on_click = NULL;
    button->user_data = NULL;

    return button;
}

Button* button_create_with_icon(float x, float y, float width, float height, 
                              ALLEGRO_COLOR bg_color, ALLEGRO_COLOR text_color,
                              const char* label, FontType font_type, 
                              ALLEGRO_BITMAP* icon) {
    Button* button = button_create(x, y, width, height, bg_color, text_color, label, font_type);
    if (button) {
        button->icon = icon;
    }
    return button;
}

void button_destroy(Button* button) {
    if (button) {
        if (button->label) {
            free(button->label);
        }
        // Note: We don't destroy the icon bitmap as it might be used elsewhere
        free(button);
    }
}

void button_draw(Button* button) {
    if (!button) return;
    
    // Choose color based on button state
    ALLEGRO_COLOR bg_color;
    switch (button->state) {
        case BUTTON_STATE_HOVER:
            bg_color = button->hover_color;
            break;
        case BUTTON_STATE_PRESSED:
            bg_color = button->pressed_color;
            break;
        default:
            bg_color = button->bg_color;
            break;
    }
    
    // Draw button background
    al_draw_filled_rectangle(button->x, button->y, 
                            button->x + button->width, button->y + button->height, 
                            bg_color);
    
    // Draw button border
    al_draw_rectangle(button->x, button->y, 
                     button->x + button->width, button->y + button->height, 
                     COLOR_BUTTON_BORDER, 1.0); // Use color constant
    
    float content_x = button->x + button->width / 2;
    float content_y = button->y + button->height / 2;
    
    // Draw icon (if present)
    if (button->icon) {
        int icon_width = al_get_bitmap_width(button->icon);
        int icon_height = al_get_bitmap_height(button->icon);
        
        // If we also have a label, position the icon to the left
        if (button->label) {
            // Position icon to left of center
            float icon_x = content_x - icon_width - 5;
            float icon_y = content_y - icon_height / 2;
            al_draw_bitmap(button->icon, icon_x, icon_y, 0);
            
            // Adjust label position to the right
            content_x += icon_width / 2 + 5;
        } else {
            // Center the icon if no label
            float icon_x = content_x - icon_width / 2;
            float icon_y = content_y - icon_height / 2;
            al_draw_bitmap(button->icon, icon_x, icon_y, 0);
        }
    }
    
    // Draw label text (if present)
    if (button->label) {
        ALLEGRO_FONT* font = font_constants_get(button->font_type);
        if (font) {
            // Center text horizontally, position vertically
            int text_width = al_get_text_width(font, button->label);
            int font_height = al_get_font_line_height(font);
            
            float text_x = content_x - text_width / 2;
            float text_y = content_y - font_height / 2;
            
            al_draw_text(font, button->text_color, text_x, text_y, 0, button->label);
        }
    }
}

int button_handle_event(Button* button, ALLEGRO_EVENT* ev) {
    if (!button || !ev) return 0;
    
    if (ev->type == ALLEGRO_EVENT_MOUSE_AXES) {
        // Check if mouse is inside button
        if (ev->mouse.x >= button->x && ev->mouse.x <= button->x + button->width &&
            ev->mouse.y >= button->y && ev->mouse.y <= button->y + button->height) {
            // Fix: Don't use al_mouse_button_down, just check event state
            ALLEGRO_MOUSE_STATE state;
            al_get_mouse_state(&state);
            
            if (al_mouse_button_down(&state, 1)) { // 1 = left button
                button->state = BUTTON_STATE_PRESSED;
            } else {
                button->state = BUTTON_STATE_HOVER;
            }
        } else {
            button->state = BUTTON_STATE_NORMAL;
        }
    } 
    else if (ev->type == ALLEGRO_EVENT_MOUSE_BUTTON_DOWN) {
        if (ev->mouse.button == 1) { // Left mouse button
            // Check if mouse is inside button
            if (ev->mouse.x >= button->x && ev->mouse.x <= button->x + button->width &&
                ev->mouse.y >= button->y && ev->mouse.y <= button->y + button->height) {
                button->state = BUTTON_STATE_PRESSED;
            }
        }
    } 
    else if (ev->type == ALLEGRO_EVENT_MOUSE_BUTTON_UP) {
        if (ev->mouse.button == 1) { // Left mouse button
            // Check if mouse is inside button and button was previously pressed
            if (button->state == BUTTON_STATE_PRESSED &&
                ev->mouse.x >= button->x && ev->mouse.x <= button->x + button->width &&
                ev->mouse.y >= button->y && ev->mouse.y <= button->y + button->height) {
                
                // Button was clicked
                button->state = BUTTON_STATE_HOVER;
                
                // Call the click handler if defined
                if (button->on_click) {
                    button->on_click(button->user_data);
                }
                
                return 1;
            }
            
            // Reset button state
            if (ev->mouse.x >= button->x && ev->mouse.x <= button->x + button->width &&
                ev->mouse.y >= button->y && ev->mouse.y <= button->y + button->height) {
                button->state = BUTTON_STATE_HOVER;
            } else {
                button->state = BUTTON_STATE_NORMAL;
            }
        }
    }
    
    return 0;
}

void button_set_click_handler(Button* button, ButtonClickHandler handler, void* user_data) {
    if (button) {
        button->on_click = handler;
        button->user_data = user_data;
    }
}

void button_set_colors(Button* button, ALLEGRO_COLOR bg_color, ALLEGRO_COLOR hover_color, 
                      ALLEGRO_COLOR pressed_color) {
    if (button) {
        button->bg_color = bg_color;
        button->hover_color = hover_color;
        button->pressed_color = pressed_color;
    }
}