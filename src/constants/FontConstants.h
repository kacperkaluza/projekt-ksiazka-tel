#pragma once
#include <allegro5/allegro_font.h>

// Font file path constants (more readable names)
#define FONT_DISPLAY        "fonts/Inter-Regular.ttf"
#define FONT_TEXT           "fonts/Inter-Italic.ttf"
#define FONT_BOLD           "fonts/Inter-Bold.ttf"
#define FONT_THIN           "fonts/Inter-Thin.ttf"
#define FONT_BOLD_ITALIC    "fonts/Inter-BoldItalic.ttf"

// Enum for font types
typedef enum {
    FONT_TYPE_DISPLAY,
    FONT_TYPE_TEXT,
    FONT_TYPE_BOLD,
    FONT_TYPE_THIN,
    FONT_TYPE_BOLD_ITALIC,
    FONT_TYPE_COUNT
} FontType;

// Initialize all fonts (call once at startup)
void font_constants_init(int font_size);

// Free all loaded fonts (call at shutdown)
void font_constants_cleanup(void);

// Get font pointer for a given FontType
ALLEGRO_FONT* font_constants_get(FontType type);