#include "IconConstants.h"
#include <stdio.h>
#include <allegro5/allegro_primitives.h>

// Path to the icons directory
#define ICONS_DIR "resources/icons/"

// Icon file paths
static const char* icon_files[ICON_COUNT] = {
    ICONS_DIR "icon_add.png",
    ICONS_DIR "icon_edit.png",
    ICONS_DIR "icon_delete.png",
    ICONS_DIR "icon_favorite.png",
    ICONS_DIR "icon_favorite_filled.png",
    ICONS_DIR "icon_name.png",
    ICONS_DIR "icon_address.png",
    ICONS_DIR "icon_phone.png",
    ICONS_DIR "icon_arrow_up.png",
    ICONS_DIR "icon_arrow_down.png",
};

// Icon cache
static ALLEGRO_BITMAP* icon_cache[ICON_COUNT] = { NULL };

// Fallback icon creator for when files don't exist
static ALLEGRO_BITMAP* create_fallback_icon(IconType type) {
    ALLEGRO_BITMAP* icon = al_create_bitmap(16, 16);
    if (!icon) return NULL;
    
    ALLEGRO_BITMAP* prev_target = al_get_target_bitmap();
    al_set_target_bitmap(icon);
    
    // Clear with transparent background
    al_clear_to_color(al_map_rgba(0, 0, 0, 0));
    
    // Draw different icons based on type
    ALLEGRO_COLOR white = al_map_rgb(255, 255, 255);
    ALLEGRO_COLOR red = al_map_rgb(255, 50, 50);
    
    switch (type) {
        case ICON_ADD: // Plus sign
            // Horizontal line
            al_draw_filled_rectangle(4, 7, 12, 9, white);
            // Vertical line
            al_draw_filled_rectangle(7, 4, 9, 12, white);
            break;
            
        case ICON_EDIT: // Pencil
            al_draw_line(4, 12, 12, 4, white, 1);
            al_draw_line(12, 4, 14, 6, white, 1);
            al_draw_line(4, 12, 2, 14, white, 1);
            break;
            
        case ICON_DELETE: // X
            al_draw_line(4, 4, 12, 12, white, 2);
            al_draw_line(4, 12, 12, 4, white, 2);
            break;
            
        case ICON_FAVORITE: // Heart outline (without filled arc)
            // Draw heart outline using lines
            al_draw_line(8, 6, 12, 3, white, 1);  // Upper right
            al_draw_line(8, 6, 4, 3, white, 1);   // Upper left
            al_draw_line(4, 3, 2, 6, white, 1);   // Left side
            al_draw_line(14, 6, 12, 3, white, 1); // Right side
            al_draw_line(2, 6, 8, 13, white, 1);  // Bottom left
            al_draw_line(14, 6, 8, 13, white, 1); // Bottom right
            break;
            
        case ICON_FAVORITE_FILLED: // Filled heart (without filled arc)
            // Draw filled heart using triangles
            // Center triangle
            al_draw_filled_triangle(8, 13, 2, 6, 14, 6, red);
            // Upper left
            al_draw_filled_triangle(4, 3, 8, 6, 2, 6, red);
            // Upper right
            al_draw_filled_triangle(12, 3, 14, 6, 8, 6, red);
            break;
            
        case ICON_NAME: // Person symbol
            al_draw_filled_circle(8, 5, 3, white); // Head
            al_draw_filled_triangle(5, 9, 11, 9, 8, 14, white); // Body
            break;
            
        case ICON_ADDRESS: // House symbol
            al_draw_filled_triangle(2, 8, 14, 8, 8, 2, white); // Roof
            al_draw_filled_rectangle(4, 8, 12, 14, white); // Base
            al_draw_filled_rectangle(7, 10, 9, 14, al_map_rgb(0, 0, 0)); // Door
            break;
            
        case ICON_PHONE: // Phone handset
            al_draw_filled_rounded_rectangle(4, 2, 12, 14, 2, 2, white);
            al_draw_filled_circle(8, 6, 1, al_map_rgb(0, 0, 0)); // Speaker
            al_draw_filled_circle(8, 9, 1, al_map_rgb(0, 0, 0)); // Microphone
            break;
            
        case ICON_ARROW_UP: // Up arrow
            al_draw_filled_triangle(3, 10, 13, 10, 8, 3, white);
            al_draw_filled_rectangle(7, 8, 9, 14, white);
            break;
            
        case ICON_ARROW_DOWN: // Down arrow
            al_draw_filled_triangle(3, 6, 13, 6, 8, 13, white);
            al_draw_filled_rectangle(7, 2, 9, 8, white);
            break;
            
        default:
            // Default fallback is a simple square
            al_draw_filled_rectangle(4, 4, 12, 12, white);
            break;
    }
    
    al_set_target_bitmap(prev_target);
    return icon;
}

void icon_constants_init(void) {
    // Try to load each icon from file, or create a fallback if it fails
    for (int i = 0; i < ICON_COUNT; ++i) {
        icon_cache[i] = al_load_bitmap(icon_files[i]);
        
        if (!icon_cache[i]) {
            printf("Failed to load icon: %s\n", icon_files[i]);
            icon_cache[i] = create_fallback_icon((IconType)i);
        }
    }
}

void icon_constants_cleanup(void) {
    for (int i = 0; i < ICON_COUNT; ++i) {
        if (icon_cache[i]) {
            al_destroy_bitmap(icon_cache[i]);
            icon_cache[i] = NULL;
        }
    }
}

ALLEGRO_BITMAP* icon_constants_get(IconType type) {
    if (type < 0 || type >= ICON_COUNT) return NULL;
    return icon_cache[type];
}