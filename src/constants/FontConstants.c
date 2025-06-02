#include "../constants/FontConstants.h"
#include <allegro5/allegro_ttf.h>
#include <stdio.h>

static ALLEGRO_FONT* font_cache[FONT_TYPE_COUNT] = {0};
static int cached_font_size = 0;

static const char* font_paths[FONT_TYPE_COUNT] = {
    FONT_DISPLAY,
    FONT_TEXT,
    FONT_BOLD,
    FONT_THIN,
    FONT_BOLD_ITALIC
};

void font_constants_init(int font_size) {
    // Enforce minimum font size for readability
    if (font_size < 14) font_size = 14;
    
    if (cached_font_size == font_size && font_cache[0]) return; // Already loaded
    
    font_constants_cleanup();
    cached_font_size = font_size;
    
    // Load fonts with improved error handling
    for (int i = 0; i < FONT_TYPE_COUNT; ++i) {
        font_cache[i] = al_load_ttf_font(font_paths[i], font_size, 0);
        if (!font_cache[i]) {
            fprintf(stderr, "Failed to load font: %s (size: %d)\n", font_paths[i], font_size);
            
            // Fallback to default system font if available
            font_cache[i] = al_create_builtin_font();
            if (!font_cache[i]) {
                fprintf(stderr, "Failed to load fallback font!\n");
            }
        }
    }
}

void font_constants_cleanup(void) {
    for (int i = 0; i < FONT_TYPE_COUNT; ++i) {
        if (font_cache[i]) {
            al_destroy_font(font_cache[i]);
            font_cache[i] = NULL;
        }
    }
    cached_font_size = 0;
}

ALLEGRO_FONT* font_constants_get(FontType type) {
    if (type < 0 || type >= FONT_TYPE_COUNT) {
        // Return the default display font as a fallback
        return font_cache[FONT_TYPE_DISPLAY];
    }
    return font_cache[type];
}