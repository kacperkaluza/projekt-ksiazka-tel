/**
 * @file Label.c
 * @brief Implementacja prostej etykiety tekstowej
 * 
 * Modu³ zawiera funkcjê do rysowania tekstu w interfejsie u¿ytkownika
 * z wykorzystaniem biblioteki Allegro 5.
 */

#include <allegro5/allegro_font.h>
#include <allegro5/allegro_ttf.h>
#include <allegro5/allegro.h>
#include <stdio.h>
#include "../constants/FontConstants.h"

/**
 * @brief Rysuje etykietê tekstow¹ w okreœlonym miejscu
 * 
 * @param x Pozycja X etykiety w pikselach
 * @param y Pozycja Y etykiety w pikselach
 * @param text Tekst do wyœwietlenia
 * @param color Kolor tekstu (struktura ALLEGRO_COLOR)
 * @param fontType Typ czcionki z predefiniowanych sta³ych
 */
void draw_label(float x, float y, const char* text, ALLEGRO_COLOR color, FontType fontType) {
    ALLEGRO_FONT* font = font_constants_get(fontType);
    if (font) {
        al_draw_text(font, color, x, y, 0, text);
    }
}