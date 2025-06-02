#include "Button.h"
#include "Colors.h" // Dodaj nagłówek Colors
#include <stdlib.h>
#include <string.h>

/**
 * @brief Tworzy nowy przycisk bez ikony.
 *
 * @param x Pozycja X przycisku.
 * @param y Pozycja Y przycisku.
 * @param width Szerokość przycisku.
 * @param height Wysokość przycisku.
 * @param bg_color Kolor tła przycisku.
 * @param text_color Kolor tekstu.
 * @param label Etykieta przycisku (może być NULL).
 * @param font_type Typ czcionki.
 * @return Wskaźnik na utworzony przycisk lub NULL w przypadku błędu.
 */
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

    // Ustaw domyślne kolory hover i pressed
    // Sprawdź, czy używamy predefiniowanych kolorów przycisków
    unsigned char r, g, b, a;
    unsigned char gr, gg, gb, ga;
    unsigned char rr, rg, rb, ra;

    // Pobierz wartości RGB z podanego koloru i predefiniowanych kolorów
    al_unmap_rgba(bg_color, &r, &g, &b, &a);
    al_unmap_rgba(COLOR_BUTTON_GREEN, &gr, &gg, &gb, &ga);
    al_unmap_rgba(COLOR_BUTTON_RED, &rr, &rg, &rb, &ra);

    // Porównaj wartości RGB, aby określić, który to kolor
    if (r == gr && g == gg && b == gb) { // Zielony
        button->hover_color = COLOR_BUTTON_GREEN_HOVER;
        button->pressed_color = COLOR_BUTTON_GREEN_PRESSED;
    }
    else if (r == rr && g == rg && b == rb) { // Czerwony
        button->hover_color = COLOR_BUTTON_RED_HOVER;
        button->pressed_color = COLOR_BUTTON_RED_PRESSED;
    }
    else {
        // Użyj funkcji pomocniczych dla innych kolorów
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

/**
 * @brief Tworzy nowy przycisk z opcjonalną ikoną.
 *
 * @param x Pozycja X przycisku.
 * @param y Pozycja Y przycisku.
 * @param width Szerokość przycisku.
 * @param height Wysokość przycisku.
 * @param bg_color Kolor tła przycisku.
 * @param text_color Kolor tekstu.
 * @param label Etykieta przycisku (może być NULL).
 * @param font_type Typ czcionki.
 * @param icon Wskaźnik na bitmapę ikony (może być NULL).
 * @return Wskaźnik na utworzony przycisk lub NULL w przypadku błędu.
 */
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

/**
 * @brief Zwalnia pamięć przycisku.
 *
 * @param button Wskaźnik na przycisk do zniszczenia.
 */
void button_destroy(Button* button) {
    if (button) {
        if (button->label) {
            free(button->label);
        }
        // Uwaga: Nie niszczymy bitmapy ikony, bo może być używana gdzie indziej
        free(button);
    }
}

/**
 * @brief Rysuje przycisk na ekranie.
 *
 * @param button Wskaźnik na przycisk do narysowania.
 */
void button_draw(Button* button) {
    if (!button) return;

    // Wybierz kolor w zależności od stanu przycisku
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

    // Promień zaokrąglonych rogów
    float radius = 8.0f;

    // Rysuj tło przycisku z zaokrąglonymi rogami
    al_draw_filled_rounded_rectangle(
        button->x, button->y,
        button->x + button->width, button->y + button->height,
        radius, radius,
        bg_color
    );

    // Pobierz czcionkę do pomiaru tekstu
    ALLEGRO_FONT* font = font_constants_get(button->font_type);

    // Oblicz szerokość tekstu jeśli mamy etykietę i czcionkę
    int text_width = 0;
    int font_height = 0;
    if (button->label && font) {
        text_width = al_get_text_width(font, button->label);
        font_height = al_get_font_line_height(font);
    }

    // Oblicz wymiary ikony jeśli jest
    int icon_width = 0;
    int icon_height = 0;
    if (button->icon) {
        icon_width = al_get_bitmap_width(button->icon);
        icon_height = al_get_bitmap_height(button->icon);
    }

    // Oblicz całkowitą szerokość zawartości (ikona + odstęp + tekst)
    int padding = 10; // Odstęp między ikoną a tekstem
    int total_width = 0;

    if (button->icon && button->label) {
        total_width = icon_width + padding + text_width;
    }
    else if (button->icon) {
        total_width = icon_width;
    }
    else if (button->label) {
        total_width = text_width;
    }

    // Oblicz pozycję startową do wyśrodkowania zawartości
    float start_x = button->x + (button->width - total_width) / 2;
    float center_y = button->y + button->height / 2;

    // Rysuj ikonę jeśli jest
    if (button->icon) {
        float icon_y = center_y - (float)icon_height / 2.0f;
        al_draw_bitmap(button->icon, start_x, icon_y, 0);

        // Jeśli mamy etykietę, przesuwamy pozycję startową tekstu
        if (button->label && font) {
            start_x += icon_width + padding;
        }
    }

    // Rysuj tekst etykiety jeśli jest
    if (button->label && font) {
        float text_y = center_y - (float)font_height / 2.0f;
        al_draw_text(font, button->text_color, start_x, text_y, 0, button->label);
    }
}

/**
 * @brief Obsługuje zdarzenia myszy dla przycisku.
 *
 * @param button Wskaźnik na przycisk.
 * @param ev Wskaźnik na zdarzenie Allegro.
 * @return 1 jeśli przycisk został kliknięty, 0 w przeciwnym razie.
 */
int button_handle_event(Button* button, ALLEGRO_EVENT* ev) {
    if (!button || !ev) return 0;

    if (ev->type == ALLEGRO_EVENT_MOUSE_AXES) {
        // Sprawdź czy kursor jest nad przyciskiem
        if (ev->mouse.x >= button->x && ev->mouse.x <= button->x + button->width &&
            ev->mouse.y >= button->y && ev->mouse.y <= button->y + button->height) {
            // Nie używaj al_mouse_button_down, tylko sprawdź stan przycisku myszy
            ALLEGRO_MOUSE_STATE state;
            al_get_mouse_state(&state);

            if (al_mouse_button_down(&state, 1)) { // 1 = lewy przycisk myszy
                button->state = BUTTON_STATE_PRESSED;
            }
            else {
                button->state = BUTTON_STATE_HOVER;
            }
        }
        else {
            button->state = BUTTON_STATE_NORMAL;
        }
    }
    else if (ev->type == ALLEGRO_EVENT_MOUSE_BUTTON_DOWN) {
        if (ev->mouse.button == 1) { // Lewy przycisk myszy
            // Sprawdź czy kursor jest nad przyciskiem
            if (ev->mouse.x >= button->x && ev->mouse.x <= button->x + button->width &&
                ev->mouse.y >= button->y && ev->mouse.y <= button->y + button->height) {
                button->state = BUTTON_STATE_PRESSED;
            }
        }
    }
    else if (ev->type == ALLEGRO_EVENT_MOUSE_BUTTON_UP) {
        if (ev->mouse.button == 1) { // Lewy przycisk myszy
            // Sprawdź czy kursor jest nad przyciskiem i czy był wcześniej wciśnięty
            if (button->state == BUTTON_STATE_PRESSED &&
                ev->mouse.x >= button->x && ev->mouse.x <= button->x + button->width &&
                ev->mouse.y >= button->y && ev->mouse.y <= button->y + button->height) {

                // Przycisk został kliknięty
                button->state = BUTTON_STATE_HOVER;

                // Wywołaj handler kliknięcia jeśli jest ustawiony
                if (button->on_click) {
                    button->on_click(button->user_data);
                }

                return 1;
            }

            // Resetuj stan przycisku
            if (ev->mouse.x >= button->x && ev->mouse.x <= button->x + button->width &&
                ev->mouse.y >= button->y && ev->mouse.y <= button->y + button->height) {
                button->state = BUTTON_STATE_HOVER;
            }
            else {
                button->state = BUTTON_STATE_NORMAL;
            }
        }
    }

    return 0;
}

/**
 * @brief Ustawia funkcję obsługującą kliknięcie przycisku.
 *
 * @param button Wskaźnik na przycisk.
 * @param handler Funkcja callback wywoływana po kliknięciu.
 * @param user_data Dodatkowe dane użytkownika przekazywane do callbacka.
 */
void button_set_click_handler(Button* button, ButtonClickHandler handler, void* user_data) {
    if (button) {
        button->on_click = handler;
        button->user_data = user_data;
    }
}

/**
 * @brief Ustawia kolory przycisku dla różnych stanów.
 *
 * @param button Wskaźnik na przycisk.
 * @param bg_color Kolor tła (normalny).
 * @param hover_color Kolor tła po najechaniu.
 * @param pressed_color Kolor tła po wciśnięciu.
 */
void button_set_colors(Button* button, ALLEGRO_COLOR bg_color, ALLEGRO_COLOR hover_color,
    ALLEGRO_COLOR pressed_color) {
    if (button) {
        button->bg_color = bg_color;
        button->hover_color = hover_color;
        button->pressed_color = pressed_color;
    }
}