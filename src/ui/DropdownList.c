#define _CRT_SECURE_NO_WARNINGS

#include "DropdownList.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include <allegro5/allegro_primitives.h>

// Stałe wewnętrzne
#define DROPDOWN_ARROW_SIZE 10
#define DROPDOWN_PADDING_X 8
#define DROPDOWN_PADDING_Y 4
#define DROPDOWN_SCROLL_AMOUNT 3

/**
 * @brief Funkcja pomocnicza rysująca strzałkę rozwijaną.
 */
static void draw_dropdown_arrow(float x, float y, ALLEGRO_COLOR color);
/**
 * @brief Funkcja pomocnicza sprawdzająca, czy punkt znajduje się w prostokącie.
 */
static bool is_point_in_rect(float x, float y, float rx, float ry, float rw, float rh);
/**
 * @brief Funkcja pomocnicza ograniczająca offset przewijania do dozwolonego zakresu.
 */
static void clamp_scroll_offset(DropdownList* dropdown);

/**
 * @brief Tworzy nową listę rozwijaną.
 *
 * @param x Pozycja X listy.
 * @param y Pozycja Y listy.
 * @param width Szerokość listy.
 * @param height Wysokość listy (pojedynczy wiersz).
 * @param label Etykieta wyświetlana nad listą.
 * @param placeholder Tekst zastępczy, gdy nic nie wybrano.
 * @param font_type Typ czcionki.
 * @return Wskaźnik na utworzoną listę rozwijaną lub NULL w przypadku błędu.
 */
DropdownList* dropdown_list_create(
    float x, float y,
    float width, float height,
    const char* label,
    const char* placeholder,
    FontType font_type
) {
    DropdownList* dropdown = (DropdownList*)malloc(sizeof(DropdownList));
    if (!dropdown) return NULL;

    // Inicjalizacja właściwości listy rozwijanej
    dropdown->x = x;
    dropdown->y = y;
    dropdown->width = width;
    dropdown->height = height;
    dropdown->list_height = height * 5;  // Domyślna wysokość listy to 5x wysokość zamkniętej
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
    dropdown->max_visible_items = 5;  // Domyślna liczba widocznych pozycji
    dropdown->on_item_selected = NULL;
    dropdown->user_data = NULL;

    // Skopiuj etykietę i placeholder
    strncpy(dropdown->label, label ? label : "", sizeof(dropdown->label) - 1);
    dropdown->label[sizeof(dropdown->label) - 1] = '\0';

    strncpy(dropdown->placeholder, placeholder ? placeholder : "", sizeof(dropdown->placeholder) - 1);
    dropdown->placeholder[sizeof(dropdown->placeholder) - 1] = '\0';

    return dropdown;
}

/**
 * @brief Zwalnia pamięć listy rozwijanej.
 *
 * @param dropdown Wskaźnik na listę do zniszczenia.
 */
void dropdown_list_destroy(DropdownList* dropdown) {
    if (dropdown) {
        free(dropdown);
    }
}

/**
 * @brief Rysuje listę rozwijaną na ekranie.
 *
 * @param dropdown Wskaźnik na listę do narysowania.
 */
void dropdown_list_draw(DropdownList* dropdown) {
    if (!dropdown) return;

    ALLEGRO_FONT* font = font_constants_get(dropdown->font_type);
    if (!font) return;

    // Rysuj etykietę jeśli jest
    if (dropdown->label && dropdown->label[0] != '\0') {
        al_draw_text(font, dropdown->text_color,
            dropdown->x, dropdown->y - al_get_font_line_height(font) - 4,
            ALLEGRO_ALIGN_LEFT, dropdown->label);
    }

    // Rysuj główny prostokąt listy rozwijanej
    ALLEGRO_COLOR border = dropdown->has_focus ? dropdown->focus_color : dropdown->border_color;

    // Tło
    al_draw_filled_rectangle(
        dropdown->x, dropdown->y,
        dropdown->x + dropdown->width, dropdown->y + dropdown->height,
        dropdown->bg_color
    );

    // Obramowanie
    al_draw_rectangle(
        dropdown->x, dropdown->y,
        dropdown->x + dropdown->width, dropdown->y + dropdown->height,
        border, 1.0f
    );

    // Wyświetl wybrany tekst lub placeholder
    const char* display_text;
    if (dropdown->selected_index >= 0 && dropdown->selected_index < dropdown->item_count) {
        display_text = dropdown->items[dropdown->selected_index];
    }
    else {
        display_text = dropdown->placeholder;
    }

    al_draw_text(font, dropdown->text_color,
        dropdown->x + DROPDOWN_PADDING_X,
        dropdown->y + (dropdown->height - al_get_font_line_height(font)) / 2,
        ALLEGRO_ALIGN_LEFT, display_text);

    // Rysuj strzałkę rozwijaną
    draw_dropdown_arrow(
        dropdown->x + dropdown->width - DROPDOWN_ARROW_SIZE - DROPDOWN_PADDING_X,
        dropdown->y + (dropdown->height / 2),
        dropdown->text_color
    );

    // Jeśli lista jest rozwinięta, rysuj pozycje
    if (dropdown->is_open) {
        float list_y = dropdown->y + dropdown->height;
        float item_height = dropdown->height;  // Każda pozycja ma wysokość jak zamknięta lista
        int max_visible = dropdown->max_visible_items;
        int visible_items = dropdown->item_count > max_visible ?
            max_visible : dropdown->item_count;
        float actual_list_height = item_height * visible_items;

        // Rysuj półprzezroczyste tło pod listą dla lepszej widoczności
        al_draw_filled_rectangle(
            dropdown->x - 5, list_y - 5,
            dropdown->x + dropdown->width + 5, list_y + actual_list_height + 5,
            al_map_rgba(245, 245, 245, 240)
        );

        // Tło listy z mocniejszą ramką
        al_draw_filled_rectangle(
            dropdown->x, list_y,
            dropdown->x + dropdown->width, list_y + actual_list_height,
            dropdown->bg_color
        );

        // Obramowanie listy
        al_draw_rectangle(
            dropdown->x, list_y,
            dropdown->x + dropdown->width, list_y + actual_list_height,
            border, 2.0f
        );

        // Rysuj pozycje listy
        for (int i = 0; i < visible_items && i + dropdown->scroll_offset < dropdown->item_count; i++) {
            int item_index = i + dropdown->scroll_offset;
            float item_y = list_y + (i * item_height);

            // Podświetlenie pozycji jeśli najechana lub wybrana
            if (item_index == dropdown->hover_index || item_index == dropdown->selected_index) {
                al_draw_filled_rectangle(
                    dropdown->x, item_y,
                    dropdown->x + dropdown->width, item_y + item_height,
                    dropdown->hover_color
                );
            }

            // Ensure item_index is within bounds before accessing dropdown->items
            if (item_index >= 0 && item_index < dropdown->item_count) {
                al_draw_text(font, dropdown->text_color,
                    dropdown->x + DROPDOWN_PADDING_X,
                    item_y + (item_height - al_get_font_line_height(font)) / 2,
                    ALLEGRO_ALIGN_LEFT, dropdown->items[item_index]);
            }

            // Linia oddzielająca pozycje (oprócz ostatniej)
            if (i < visible_items - 1) {
                al_draw_line(
                    dropdown->x, item_y + item_height,
                    dropdown->x + dropdown->width, item_y + item_height,
                    dropdown->border_color, 1.0f
                );
            }
        }

        // Rysuj wskaźniki przewijania jeśli potrzeba
        if (dropdown->scroll_offset > 0) {
            // Strzałka w górę na górze listy
            draw_dropdown_arrow(
                dropdown->x + dropdown->width - DROPDOWN_ARROW_SIZE - DROPDOWN_PADDING_X,
                list_y + 10,
                dropdown->text_color
            );
        }

        if (dropdown->scroll_offset + visible_items < dropdown->item_count) {
            // Strzałka w dół na dole listy
            draw_dropdown_arrow(
                dropdown->x + dropdown->width - DROPDOWN_ARROW_SIZE - DROPDOWN_PADDING_X,
                list_y + actual_list_height - 10,
                dropdown->text_color
            );
        }
    }
}

/**
 * @brief Obsługuje zdarzenia dla listy rozwijanej (mysz, klawiatura).
 *
 * @param dropdown Wskaźnik na listę.
 * @param ev Wskaźnik na zdarzenie Allegro.
 * @return true jeśli lista obsłużyła zdarzenie, false w przeciwnym razie.
 */
bool dropdown_list_handle_event(DropdownList* dropdown, ALLEGRO_EVENT* ev) {
    if (!dropdown || !ev) return false;

    float list_y = dropdown->y + dropdown->height;
    float item_height = dropdown->height;
    int visible_items = dropdown->item_count > dropdown->max_visible_items ?
        dropdown->max_visible_items : dropdown->item_count;
    float list_height = item_height * visible_items;

    // Obsługa zdarzeń myszy
    if (ev->type == ALLEGRO_EVENT_MOUSE_BUTTON_DOWN) {
        float mx = ev->mouse.x;
        float my = ev->mouse.y;

        // Kliknięcie w główny prostokąt listy
        if (is_point_in_rect(mx, my, dropdown->x, dropdown->y,
            dropdown->width, dropdown->height)) {
            // Przełącz rozwinięcie/zamknięcie
            dropdown->is_open = !dropdown->is_open;
            dropdown->has_focus = true;
            return true;
        }
        // Kliknięcie w rozwiniętą listę
        else if (dropdown->is_open &&
            is_point_in_rect(mx, my, dropdown->x, list_y,
                dropdown->width, list_height)) {
            // Oblicz indeks klikniętej pozycji
            int item_idx = (int)((my - list_y) / item_height) + dropdown->scroll_offset;
            if (item_idx >= 0 && item_idx < dropdown->item_count) {
                dropdown->selected_index = item_idx;
                dropdown->is_open = false;

                // Wywołaj callback jeśli ustawiony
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
        // Kliknięcie poza listą - zamknij i usuń fokus
        else if (dropdown->is_open) {
            dropdown->is_open = false;
            dropdown->has_focus = false;
            return true;
        }
    }
    // Obsługa ruchu myszy dla efektu hover
    else if (ev->type == ALLEGRO_EVENT_MOUSE_AXES) {
        float mx = ev->mouse.x;
        float my = ev->mouse.y;

        // Sprawdź czy kursor jest nad rozwiniętą listą
        if (dropdown->is_open &&
            is_point_in_rect(mx, my, dropdown->x, list_y,
                dropdown->width, list_height)) {
            // Oblicz indeks pozycji pod kursorem
            int item_idx = (int)((my - list_y) / item_height) + dropdown->scroll_offset;
            if (item_idx >= 0 && item_idx < dropdown->item_count) {
                if (dropdown->hover_index != item_idx) {
                    dropdown->hover_index = item_idx;
                    return true;  // Wymuś odświeżenie
                }
            }

            // Obsługa przewijania kółkiem myszy
            if (ev->mouse.dz != 0) {
                if (ev->mouse.dz < 0) {  // Przewiń w dół
                    dropdown->scroll_offset += DROPDOWN_SCROLL_AMOUNT;
                }
                else {  // Przewiń w górę
                    dropdown->scroll_offset -= DROPDOWN_SCROLL_AMOUNT;
                }
                clamp_scroll_offset(dropdown);
                return true;
            }
        }
        // Jeśli kursor opuścił listę, resetuj hover
        else if (dropdown->hover_index != -1) {
            dropdown->hover_index = -1;
            return true;
        }
    }
    // Obsługa klawiatury gdy lista ma fokus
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

                // Wywołaj callback jeśli ustawiony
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

                    // Jeśli pozycja poza widocznym obszarem, przewiń w dół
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

                    // Jeśli pozycja poza widocznym obszarem, przewiń w górę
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

/**
 * @brief Dodaje pozycję do listy rozwijanej.
 *
 * @param dropdown Wskaźnik na listę.
 * @param item_text Tekst pozycji.
 * @return Indeks dodanej pozycji lub -1 w przypadku błędu.
 */
int dropdown_list_add_item(DropdownList* dropdown, const char* item_text) {
    if (!dropdown || !item_text || dropdown->item_count >= DROPDOWN_MAX_ITEMS) {
        return -1;
    }

    strncpy(dropdown->items[dropdown->item_count], item_text, DROPDOWN_ITEM_MAX_LENGTH - 1);
    dropdown->items[dropdown->item_count][DROPDOWN_ITEM_MAX_LENGTH - 1] = '\0';

    return dropdown->item_count++;
}

/**
 * @brief Czyści wszystkie pozycje z listy rozwijanej.
 *
 * @param dropdown Wskaźnik na listę.
 */
void dropdown_list_clear(DropdownList* dropdown) {
    if (dropdown) {
        dropdown->item_count = 0;
        dropdown->selected_index = -1;
        dropdown->hover_index = -1;
        dropdown->scroll_offset = 0;
    }
}

/**
 * @brief Wybiera pozycję o podanym indeksie.
 *
 * @param dropdown Wskaźnik na listę.
 * @param index Indeks pozycji do wybrania.
 * @return true jeśli wybrano poprawnie, false w przeciwnym razie.
 */
bool dropdown_list_select_item(DropdownList* dropdown, int index) {
    if (!dropdown || index < -1 || index >= dropdown->item_count) {
        return false;
    }

    dropdown->selected_index = index;

    // Wywołaj callback jeśli ustawiony i indeks poprawny
    if (index >= 0 && dropdown->on_item_selected) {
        dropdown->on_item_selected(
            dropdown->selected_index,
            dropdown->items[dropdown->selected_index],
            dropdown->user_data
        );
    }

    return true;
}

/**
 * @brief Zwraca tekst wybranej pozycji.
 *
 * @param dropdown Wskaźnik na listę.
 * @return Tekst wybranej pozycji lub NULL jeśli brak wyboru.
 */
const char* dropdown_list_get_selected_text(DropdownList* dropdown) {
    if (!dropdown || dropdown->selected_index < 0 ||
        dropdown->selected_index >= dropdown->item_count) {
        return NULL;
    }

    return dropdown->items[dropdown->selected_index];
}

/**
 * @brief Zwraca indeks wybranej pozycji.
 *
 * @param dropdown Wskaźnik na listę.
 * @return Indeks wybranej pozycji lub -1 jeśli brak wyboru.
 */
int dropdown_list_get_selected_index(DropdownList* dropdown) {
    if (!dropdown) {
        return -1;
    }

    return dropdown->selected_index;
}

/**
 * @brief Ustawia fokus na liście rozwijanej.
 *
 * @param dropdown Wskaźnik na listę.
 * @param has_focus true jeśli lista ma mieć fokus.
 */
void dropdown_list_set_focus(DropdownList* dropdown, bool has_focus) {
    if (dropdown) {
        dropdown->has_focus = has_focus;

        // Zamknij listę przy utracie fokusu
        if (!has_focus) {
            dropdown->is_open = false;
        }
    }
}

/**
 * @brief Ustawia callback wywoływany po wybraniu pozycji.
 *
 * @param dropdown Wskaźnik na listę.
 * @param callback Funkcja callback.
 * @param user_data Dodatkowe dane użytkownika.
 */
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

/**
 * @brief Funkcja pomocnicza rysująca strzałkę rozwijaną.
 *
 * @param x Pozycja X środka strzałki.
 * @param y Pozycja Y środka strzałki.
 * @param color Kolor strzałki.
 */
static void draw_dropdown_arrow(float x, float y, ALLEGRO_COLOR color) {
    float size = DROPDOWN_ARROW_SIZE;
    float half_size = size / 2;

    // Rysuj trójkąt skierowany w dół
    al_draw_filled_triangle(
        x - half_size, y - half_size,  // Lewy górny
        x + half_size, y - half_size,  // Prawy górny
        x, y + half_size,             // Dolny środek
        color
    );
}

/**
 * @brief Funkcja pomocnicza sprawdzająca, czy punkt znajduje się w prostokącie.
 *
 * @param x Pozycja X punktu.
 * @param y Pozycja Y punktu.
 * @param rx Pozycja X prostokąta.
 * @param ry Pozycja Y prostokąta.
 * @param rw Szerokość prostokąta.
 * @param rh Wysokość prostokąta.
 * @return true jeśli punkt jest w prostokącie, false w przeciwnym razie.
 */
static bool is_point_in_rect(float x, float y, float rx, float ry, float rw, float rh) {
    return (x >= rx && x <= rx + rw && y >= ry && y <= ry + rh);
}

/**
 * @brief Funkcja pomocnicza ograniczająca offset przewijania do dozwolonego zakresu.
 *
 * @param dropdown Wskaźnik na listę.
 */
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