#define _CRT_SECURE_NO_WARNINGS

#include "DropdownList.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include <allegro5/allegro_primitives.h>

// Internal constants
#define DROPDOWN_ARROW_SIZE 10
#define DROPDOWN_PADDING_X 8
#define DROPDOWN_PADDING_Y 4
#define DROPDOWN_SCROLL_AMOUNT 3

// Helper function declarations
static void draw_dropdown_arrow(float x, float y, ALLEGRO_COLOR color);
static bool is_point_in_rect(float x, float y, float rx, float ry, float rw, float rh);
static void clamp_scroll_offset(DropdownList* dropdown);

DropdownList* dropdown_list_create(
    float x, float y, 
    float width, float height,
    const char* label, 
    const char* placeholder,
    FontType font_type
) {
    DropdownList* dropdown = (DropdownList*)malloc(sizeof(DropdownList));
    if (!dropdown) return NULL;

    // Initialize dropdown properties
    dropdown->x = x;
    dropdown->y = y;
    dropdown->width = width;
    dropdown->height = height;
    dropdown->list_height = height * 5;  // Default list height is 5x the closed height
    dropdown->item_count = 0;
    dropdown->selected_index = -1;
    dropdown->is_open = false;
    dropdown->has_focus = false;
    dropdown->font_type = font_type;
    dropdown->text_color = COLOR_TEXT;
    dropdown->bg_color = COLOR_WHITE;
    dropdown->border_color = COLOR_GRAY;
    dropdown->focus_color = COLOR_BLUE;
    dropdown->hover_color = COLOR_LIGHT_GRAY;
    dropdown->hover_index = -1;
    dropdown->scroll_offset = 0;
    dropdown->max_visible_items = 5;  // Default number of visible items
    dropdown->on_item_selected = NULL;
    dropdown->user_data = NULL;

    // Copy label and placeholder
    strncpy(dropdown->label, label ? label : "", sizeof(dropdown->label) - 1);
    dropdown->label[sizeof(dropdown->label) - 1] = '\0';
    
    strncpy(dropdown->placeholder, placeholder ? placeholder : "", sizeof(dropdown->placeholder) - 1);
    dropdown->placeholder[sizeof(dropdown->placeholder) - 1] = '\0';

    return dropdown;
}

void dropdown_list_destroy(DropdownList* dropdown) {
    if (dropdown) {
        free(dropdown);
    }
}

void dropdown_list_draw(DropdownList* dropdown) {
    if (!dropdown) return;

    ALLEGRO_FONT* font = font_constants_get(dropdown->font_type);
    if (!font) return;

    // Draw label if present
    if (dropdown->label && dropdown->label[0] != '\0') {
        al_draw_text(font, dropdown->text_color, 
            dropdown->x, dropdown->y - al_get_font_line_height(font) - 4,
            ALLEGRO_ALIGN_LEFT, dropdown->label);
    }

    // Draw the main dropdown box
    ALLEGRO_COLOR border = dropdown->has_focus ? dropdown->focus_color : dropdown->border_color;
    
    // Draw dropdown box background
    al_draw_filled_rectangle(
        dropdown->x, dropdown->y,
        dropdown->x + dropdown->width, dropdown->y + dropdown->height,
        dropdown->bg_color
    );
    
    // Draw dropdown box border
    al_draw_rectangle(
        dropdown->x, dropdown->y,
        dropdown->x + dropdown->width, dropdown->y + dropdown->height,
        border, 1.0f
    );

    // Draw selected text or placeholder
    const char* display_text;
    if (dropdown->selected_index >= 0 && dropdown->selected_index < dropdown->item_count) {
        display_text = dropdown->items[dropdown->selected_index];
    } else {
        display_text = dropdown->placeholder;
    }

    al_draw_text(font, dropdown->text_color,
        dropdown->x + DROPDOWN_PADDING_X, 
        dropdown->y + (dropdown->height - al_get_font_line_height(font)) / 2,
        ALLEGRO_ALIGN_LEFT, display_text);

    // Draw dropdown arrow
    draw_dropdown_arrow(
        dropdown->x + dropdown->width - DROPDOWN_ARROW_SIZE - DROPDOWN_PADDING_X,
        dropdown->y + (dropdown->height / 2),
        dropdown->text_color
    );

    // If dropdown is open, draw the list
    if (dropdown->is_open) {
        float list_y = dropdown->y + dropdown->height;
        float item_height = dropdown->height;  // Each item has the same height as the dropdown
        int max_visible = dropdown->max_visible_items;
        int visible_items = dropdown->item_count > max_visible ? 
                            max_visible : dropdown->item_count;
        float actual_list_height = item_height * visible_items;

        // Draw a semi-transparent overlay behind the dropdown list for better visibility
        al_draw_filled_rectangle(
            dropdown->x - 5, list_y - 5,
            dropdown->x + dropdown->width + 5, list_y + actual_list_height + 5,
            al_map_rgba(245, 245, 245, 240)  // Semi-transparent background
        );

        // Draw list background with stronger border
        al_draw_filled_rectangle(
            dropdown->x, list_y,
            dropdown->x + dropdown->width, list_y + actual_list_height,
            dropdown->bg_color
        );
        
        // Draw list border with increased width for better visibility
        al_draw_rectangle(
            dropdown->x, list_y,
            dropdown->x + dropdown->width, list_y + actual_list_height,
            border, 2.0f  // Increased border width from 1.0f to 2.0f
        );

        // Draw list items
        for (int i = 0; i < visible_items && i + dropdown->scroll_offset < dropdown->item_count; i++) {
            int item_index = i + dropdown->scroll_offset;
            float item_y = list_y + (i * item_height);
            
            // Draw item background (highlight if hovered or selected)
            if (item_index == dropdown->hover_index || item_index == dropdown->selected_index) {
                al_draw_filled_rectangle(
                    dropdown->x, item_y,
                    dropdown->x + dropdown->width, item_y + item_height,
                    dropdown->hover_color
                );
            }
            
            // Draw item text
            al_draw_text(font, dropdown->text_color,
                dropdown->x + DROPDOWN_PADDING_X, 
                item_y + (item_height - al_get_font_line_height(font)) / 2,
                ALLEGRO_ALIGN_LEFT, dropdown->items[item_index]);
            
            // Draw separator line between items (except after the last item)
            if (i < visible_items - 1) {
                al_draw_line(
                    dropdown->x, item_y + item_height,
                    dropdown->x + dropdown->width, item_y + item_height,
                    dropdown->border_color, 1.0f
                );
            }
        }
        
        // Draw scroll indicators if needed
        if (dropdown->scroll_offset > 0) {
            // Draw up arrow at top of list
            draw_dropdown_arrow(
                dropdown->x + dropdown->width - DROPDOWN_ARROW_SIZE - DROPDOWN_PADDING_X,
                list_y + 10,
                dropdown->text_color
            );
        }
        
        if (dropdown->scroll_offset + visible_items < dropdown->item_count) {
            // Draw down arrow at bottom of list
            draw_dropdown_arrow(
                dropdown->x + dropdown->width - DROPDOWN_ARROW_SIZE - DROPDOWN_PADDING_X,
                list_y + actual_list_height - 10,
                dropdown->text_color
            );
        }
    }
}

bool dropdown_list_handle_event(DropdownList* dropdown, ALLEGRO_EVENT* ev) {
    if (!dropdown || !ev) return false;

    float list_y = dropdown->y + dropdown->height;
    float item_height = dropdown->height;
    int visible_items = dropdown->item_count > dropdown->max_visible_items ? 
                        dropdown->max_visible_items : dropdown->item_count;
    float list_height = item_height * visible_items;
    
    // Handle mouse events
    if (ev->type == ALLEGRO_EVENT_MOUSE_BUTTON_DOWN) {
        float mx = ev->mouse.x;
        float my = ev->mouse.y;
        
        // Check if click is in the main dropdown box
        if (is_point_in_rect(mx, my, dropdown->x, dropdown->y, 
                            dropdown->width, dropdown->height)) {
            // Toggle dropdown open/closed
            dropdown->is_open = !dropdown->is_open;
            dropdown->has_focus = true;
            return true;
        }
        // Check if click is in the dropdown list (when open)
        else if (dropdown->is_open && 
                is_point_in_rect(mx, my, dropdown->x, list_y, 
                                dropdown->width, list_height)) {
            // Calculate which item was clicked
            int item_idx = (int)((my - list_y) / item_height) + dropdown->scroll_offset;
            if (item_idx >= 0 && item_idx < dropdown->item_count) {
                dropdown->selected_index = item_idx;
                dropdown->is_open = false;
                
                // Call the selection callback if set
                if (dropdown->on_item_selected) {
                    dropdown->on_item_selected(
                        dropdown->selected_index, 
                        dropdown->items[dropdown->selected_index], 
                        dropdown->user_data
                    );
                }
            }
            return true;
        }
        // If clicked outside, close dropdown and remove focus
        else if (dropdown->is_open) {
            dropdown->is_open = false;
            dropdown->has_focus = false;
            return true;
        }
    }
    // Handle mouse movement for hover effect
    else if (ev->type == ALLEGRO_EVENT_MOUSE_AXES) {
        float mx = ev->mouse.x;
        float my = ev->mouse.y;
        
        // Check if mouse is in dropdown list when open
        if (dropdown->is_open && 
            is_point_in_rect(mx, my, dropdown->x, list_y, 
                            dropdown->width, list_height)) {
            // Calculate which item is being hovered
            int item_idx = (int)((my - list_y) / item_height) + dropdown->scroll_offset;
            if (item_idx >= 0 && item_idx < dropdown->item_count) {
                if (dropdown->hover_index != item_idx) {
                    dropdown->hover_index = item_idx;
                    return true;  // Trigger a redraw
                }
            }
            
            // Handle mouse wheel for scrolling
            if (ev->mouse.dz != 0) {
                if (ev->mouse.dz < 0) {  // Scroll down
                    dropdown->scroll_offset += DROPDOWN_SCROLL_AMOUNT;
                } else {  // Scroll up
                    dropdown->scroll_offset -= DROPDOWN_SCROLL_AMOUNT;
                }
                clamp_scroll_offset(dropdown);
                return true;
            }
        } 
        // If mouse moves outside the list, reset hover
        else if (dropdown->hover_index != -1) {
            dropdown->hover_index = -1;
            return true;
        }
    }
    // Handle keyboard events when focused
    else if (dropdown->has_focus && ev->type == ALLEGRO_EVENT_KEY_DOWN) {
        if (ev->keyboard.keycode == ALLEGRO_KEY_ESCAPE && dropdown->is_open) {
            dropdown->is_open = false;
            return true;
        }
        else if (ev->keyboard.keycode == ALLEGRO_KEY_ENTER || 
                 ev->keyboard.keycode == ALLEGRO_KEY_SPACE) {
            if (dropdown->is_open && dropdown->hover_index >= 0) {
                dropdown->selected_index = dropdown->hover_index;
                dropdown->is_open = false;
                
                // Call the selection callback if set
                if (dropdown->on_item_selected) {
                    dropdown->on_item_selected(
                        dropdown->selected_index, 
                        dropdown->items[dropdown->selected_index], 
                        dropdown->user_data
                    );
                }
                return true;
            } 
            else if (!dropdown->is_open) {
                dropdown->is_open = true;
                return true;
            }
        }
        else if (dropdown->is_open) {
            if (ev->keyboard.keycode == ALLEGRO_KEY_DOWN) {
                if (dropdown->hover_index < dropdown->item_count - 1) {
                    dropdown->hover_index++;
                    
                    // If hovered item is outside visible area, scroll down
                    if (dropdown->hover_index >= dropdown->scroll_offset + dropdown->max_visible_items) {
                        dropdown->scroll_offset++;
                        clamp_scroll_offset(dropdown);
                    }
                }
                return true;
            }
            else if (ev->keyboard.keycode == ALLEGRO_KEY_UP) {
                if (dropdown->hover_index > 0) {
                    dropdown->hover_index--;
                    
                    // If hovered item is outside visible area, scroll up
                    if (dropdown->hover_index < dropdown->scroll_offset) {
                        dropdown->scroll_offset--;
                        clamp_scroll_offset(dropdown);
                    }
                }
                return true;
            }
            else if (ev->keyboard.keycode == ALLEGRO_KEY_PGDN) {
                dropdown->scroll_offset += dropdown->max_visible_items;
                clamp_scroll_offset(dropdown);
                return true;
            }
            else if (ev->keyboard.keycode == ALLEGRO_KEY_PGUP) {
                dropdown->scroll_offset -= dropdown->max_visible_items;
                clamp_scroll_offset(dropdown);
                return true;
            }
        }
    }
    
    return false;
}

int dropdown_list_add_item(DropdownList* dropdown, const char* item_text) {
    if (!dropdown || !item_text || dropdown->item_count >= DROPDOWN_MAX_ITEMS) {
        return -1;
    }
    
    strncpy(dropdown->items[dropdown->item_count], item_text, DROPDOWN_ITEM_MAX_LENGTH - 1);
    dropdown->items[dropdown->item_count][DROPDOWN_ITEM_MAX_LENGTH - 1] = '\0';
    
    return dropdown->item_count++;
}

void dropdown_list_clear(DropdownList* dropdown) {
    if (dropdown) {
        dropdown->item_count = 0;
        dropdown->selected_index = -1;
        dropdown->hover_index = -1;
        dropdown->scroll_offset = 0;
    }
}

bool dropdown_list_select_item(DropdownList* dropdown, int index) {
    if (!dropdown || index < -1 || index >= dropdown->item_count) {
        return false;
    }
    
    dropdown->selected_index = index;
    
    // Call the selection callback if set and index is valid
    if (index >= 0 && dropdown->on_item_selected) {
        dropdown->on_item_selected(
            dropdown->selected_index, 
            dropdown->items[dropdown->selected_index], 
            dropdown->user_data
        );
    }
    
    return true;
}

const char* dropdown_list_get_selected_text(DropdownList* dropdown) {
    if (!dropdown || dropdown->selected_index < 0 || 
        dropdown->selected_index >= dropdown->item_count) {
        return NULL;
    }
    
    return dropdown->items[dropdown->selected_index];
}

int dropdown_list_get_selected_index(DropdownList* dropdown) {
    if (!dropdown) {
        return -1;
    }
    
    return dropdown->selected_index;
}

void dropdown_list_set_focus(DropdownList* dropdown, bool has_focus) {
    if (dropdown) {
        dropdown->has_focus = has_focus;
        
        // Close dropdown when losing focus
        if (!has_focus) {
            dropdown->is_open = false;
        }
    }
}

void dropdown_list_set_item_selected_callback(
    DropdownList* dropdown, 
    DropdownItemSelectedCallback callback, 
    void* user_data
) {
    if (dropdown) {
        dropdown->on_item_selected = callback;
        dropdown->user_data = user_data;
    }
}

// Helper function to draw a dropdown arrow
static void draw_dropdown_arrow(float x, float y, ALLEGRO_COLOR color) {
    float size = DROPDOWN_ARROW_SIZE;
    float half_size = size / 2;
    
    // Draw a triangle pointing down
    al_draw_filled_triangle(
        x - half_size, y - half_size,  // Top left
        x + half_size, y - half_size,  // Top right
        x, y + half_size,             // Bottom center
        color
    );
}

// Helper function to check if a point is within a rectangle
static bool is_point_in_rect(float x, float y, float rx, float ry, float rw, float rh) {
    return (x >= rx && x <= rx + rw && y >= ry && y <= ry + rh);
}

// Helper function to ensure scroll offset is within valid range
static void clamp_scroll_offset(DropdownList* dropdown) {
    if (!dropdown) return;
    
    if (dropdown->scroll_offset < 0) {
        dropdown->scroll_offset = 0;
    }
    
    int max_scroll = dropdown->item_count - dropdown->max_visible_items;
    if (max_scroll < 0) max_scroll = 0;
    
    if (dropdown->scroll_offset > max_scroll) {
        dropdown->scroll_offset = max_scroll;
    }
}