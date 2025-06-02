#include <allegro5/allegro_font.h>
#include <allegro5/allegro_ttf.h>
#include <allegro5/allegro.h>
#include <stdio.h>
#include "../constants/FontConstants.h"

void draw_label(float x, float y, const char* text, ALLEGRO_COLOR color, FontType fontType) {
    ALLEGRO_FONT* font = font_constants_get(fontType);
    if (font) {
        al_draw_text(font, color, x, y, 0, text);
    }
}