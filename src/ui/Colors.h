#pragma once

#include <allegro5/allegro.h>

// Basic colors
#define COLOR_BLACK        al_map_rgb(0, 0, 0)
#define COLOR_WHITE        al_map_rgb(255, 255, 255)
#define COLOR_RED          al_map_rgb(200, 50, 50)
#define COLOR_GREEN        al_map_rgb(50, 200, 50)
#define COLOR_BLUE         al_map_rgb(50, 50, 200)
#define COLOR_LIGHT_GRAY   al_map_rgb(240, 240, 240)
#define COLOR_GRAY         al_map_rgb(128, 128, 128)
#define COLOR_DARK_GRAY    al_map_rgb(80, 80, 80)

// UI Element colors
#define COLOR_TEXT             COLOR_BLACK
#define COLOR_BACKGROUND       al_map_rgb(252, 252, 252)
#define COLOR_FORM_BACKGROUND  COLOR_LIGHT_GRAY
#define COLOR_GRID_LINE        al_map_rgb(200, 200, 200)
#define COLOR_TABLE_HEADER     COLOR_BLACK  // Changed from al_map_rgb(240, 240, 240) to black
#define COLOR_TABLE_CELL       COLOR_BLACK

// Table specific colors
#define COLOR_HEADER_BACKGROUND al_map_rgb(230, 230, 230)
#define COLOR_ROW_EVEN         al_map_rgb(252, 252, 252)
#define COLOR_ROW_ODD          al_map_rgb(245, 245, 245)
#define COLOR_ROW_HOVER        al_map_rgb(235, 245, 255)

// Button colors - improved for better contrast
#define COLOR_BUTTON_GREEN     al_map_rgb(40, 167, 69)
#define COLOR_BUTTON_RED       al_map_rgb(220, 53, 69)
#define COLOR_BUTTON_TEXT      al_map_rgb(255, 255, 255)
#define COLOR_BUTTON_BORDER    COLOR_BLACK

// Define hover and pressed versions of button colors directly
#define COLOR_BUTTON_GREEN_HOVER   al_map_rgb(33, 136, 56)
#define COLOR_BUTTON_GREEN_PRESSED al_map_rgb(28, 116, 48)
#define COLOR_BUTTON_RED_HOVER     al_map_rgb(189, 45, 59)
#define COLOR_BUTTON_RED_PRESSED   al_map_rgb(164, 39, 51)

// Helper function to compare two colors (since Allegro doesn't provide al_color_equal)
static inline int color_equal(ALLEGRO_COLOR a, ALLEGRO_COLOR b) {
    unsigned char r1, g1, b1, a1;
    unsigned char r2, g2, b2, a2;
    
    al_unmap_rgba(a, &r1, &g1, &b1, &a1);
    al_unmap_rgba(b, &r2, &g2, &b2, &a2);
    
    return (r1 == r2 && g1 == g2 && b1 == b2 && a1 == a2);
}

// Helper functions for color manipulation
// Generate darker version of a color for hover states - safely clamping values
static inline ALLEGRO_COLOR color_darker(ALLEGRO_COLOR color, float factor) {
    unsigned char r, g, b, a;
    al_unmap_rgba(color, &r, &g, &b, &a);
    
    // Cast to int first to avoid underflow with unsigned char
    int new_r = (int)(r * factor);
    int new_g = (int)(g * factor);
    int new_b = (int)(b * factor);
    
    // Ensure we stay in valid range
    if (new_r < 0) new_r = 0;
    if (new_g < 0) new_g = 0;
    if (new_b < 0) new_b = 0;
    
    return al_map_rgba((unsigned char)new_r, (unsigned char)new_g, (unsigned char)new_b, a);
}

// Generate a hover color (slightly darker)
static inline ALLEGRO_COLOR color_hover(ALLEGRO_COLOR color) {
    return color_darker(color, 0.9f);
}

// Generate a pressed color (darker)
static inline ALLEGRO_COLOR color_pressed(ALLEGRO_COLOR color) {
    return color_darker(color, 0.8f);
}