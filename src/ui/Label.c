#include <allegro5/allegro_font.h>
#include <allegro5/allegro_ttf.h>
#include <allegro5/allegro.h>
#include <stdio.h>

static ALLEGRO_FONT* get_label_font() {
    static ALLEGRO_FONT* font = NULL;
    if (!font) {
        font = al_load_ttf_font("fonts/Inter.ttf", 24, 0);
        if (!font) {
            fprintf(stderr, "Failed to load font: fonts/Inter.ttf\n");
        }
    }
    return font;
}

void draw_label(float x, float y, const char* text, ALLEGRO_COLOR color) {
    ALLEGRO_FONT* font = get_label_font();
    if (font) {
        al_draw_text(font, color, x, y, 0, text);
    }
}