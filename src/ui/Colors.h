#pragma once

#include <allegro5/allegro.h>

// Podstawowe kolory
#define COLOR_BLACK        al_map_rgb(0, 0, 0)                ///< Czarny
#define COLOR_WHITE        al_map_rgb(255, 255, 255)          ///< Biały
#define COLOR_RED          al_map_rgb(200, 50, 50)            ///< Czerwony
#define COLOR_GREEN        al_map_rgb(50, 200, 50)            ///< Zielony
#define COLOR_BLUE         al_map_rgb(50, 50, 200)            ///< Niebieski
#define COLOR_LIGHT_GRAY   al_map_rgb(240, 240, 240)          ///< Jasnoszary
#define COLOR_GRAY         al_map_rgb(128, 128, 128)          ///< Szary
#define COLOR_DARK_GRAY    al_map_rgb(80, 80, 80)             ///< Ciemnoszary

// Kolory elementów UI
#define COLOR_TEXT             COLOR_BLACK                    ///< Kolor tekstu
#define COLOR_BACKGROUND       al_map_rgb(252, 252, 252)      ///< Kolor tła aplikacji
#define COLOR_FORM_BACKGROUND  COLOR_LIGHT_GRAY               ///< Kolor tła formularza
#define COLOR_GRID_LINE        al_map_rgb(200, 200, 200)      ///< Kolor linii siatki
#define COLOR_TABLE_HEADER     COLOR_BLACK                    ///< Kolor nagłówka tabeli
#define COLOR_TABLE_CELL       COLOR_BLACK                    ///< Kolor tekstu komórek tabeli

// Kolory specyficzne dla tabeli
#define COLOR_HEADER_BACKGROUND al_map_rgb(230, 230, 230)     ///< Tło nagłówka tabeli
#define COLOR_ROW_EVEN         al_map_rgb(252, 252, 252)      ///< Tło parzystych wierszy
#define COLOR_ROW_ODD          al_map_rgb(245, 245, 245)      ///< Tło nieparzystych wierszy
#define COLOR_ROW_HOVER        al_map_rgb(235, 245, 255)      ///< Tło wiersza po najechaniu

// Kolory przycisków - poprawione dla lepszego kontrastu
#define COLOR_BUTTON_GREEN     al_map_rgb(40, 167, 69)        ///< Zielony przycisk (np. Zapisz)
#define COLOR_BUTTON_RED       al_map_rgb(220, 53, 69)        ///< Czerwony przycisk (np. Usuń)
#define COLOR_BUTTON_TEXT      al_map_rgb(255, 255, 255)      ///< Kolor tekstu na przyciskach
#define COLOR_BUTTON_BORDER    COLOR_BLACK                    ///< Kolor obramowania przycisku

// Zdefiniowane wersje hover i pressed dla przycisków
#define COLOR_BUTTON_GREEN_HOVER   al_map_rgb(33, 136, 56)    ///< Zielony przycisk po najechaniu
#define COLOR_BUTTON_GREEN_PRESSED al_map_rgb(28, 116, 48)    ///< Zielony przycisk po wciśnięciu
#define COLOR_BUTTON_RED_HOVER     al_map_rgb(189, 45, 59)    ///< Czerwony przycisk po najechaniu
#define COLOR_BUTTON_RED_PRESSED   al_map_rgb(164, 39, 51)    ///< Czerwony przycisk po wciśnięciu

/**
 * @brief Funkcja pomocnicza porównująca dwa kolory Allegro.
 *
 * @param a Pierwszy kolor.
 * @param b Drugi kolor.
 * @return 1 jeśli kolory są identyczne, 0 w przeciwnym razie.
 */
static inline int color_equal(ALLEGRO_COLOR a, ALLEGRO_COLOR b) {
    unsigned char r1, g1, b1, a1;
    unsigned char r2, g2, b2, a2;

    al_unmap_rgba(a, &r1, &g1, &b1, &a1);
    al_unmap_rgba(b, &r2, &g2, &b2, &a2);

    return (r1 == r2 && g1 == g2 && b1 == b2 && a1 == a2);
}


/**
 * @brief Funkcja pomocnicza generująca ciemniejszą wersję koloru.
 *
 * @param color Kolor bazowy.
 * @param factor Współczynnik przyciemnienia (0.0-1.0).
 * @return Ciemniejszy kolor.
 */
static inline ALLEGRO_COLOR color_darker(ALLEGRO_COLOR color, float factor) {
    unsigned char r, g, b, a;
    al_unmap_rgba(color, &r, &g, &b, &a);

    // Rzutowanie na int aby uniknąć podprzepływu
    int new_r = (int)(r * factor);
    int new_g = (int)(g * factor);
    int new_b = (int)(b * factor);

    // Upewnij się, że wartości są w zakresie
    if (new_r < 0) new_r = 0;
    if (new_g < 0) new_g = 0;
    if (new_b < 0) new_b = 0;

    return al_map_rgba((unsigned char)new_r, (unsigned char)new_g, (unsigned char)new_b, a);
}

/**
 * @brief Generuje kolor hover (lekko ciemniejszy od bazowego).
 *
 * @param color Kolor bazowy.
 * @return Kolor do użycia po najechaniu kursorem.
 */
static inline ALLEGRO_COLOR color_hover(ALLEGRO_COLOR color) {
    return color_darker(color, 0.9f);
}

/**
 * @brief Generuje kolor pressed (ciemniejszy od bazowego).
 *
 * @param color Kolor bazowy.
 * @return Kolor do użycia po wciśnięciu przycisku.
 */
static inline ALLEGRO_COLOR color_pressed(ALLEGRO_COLOR color) {
    return color_darker(color, 0.8f);
}