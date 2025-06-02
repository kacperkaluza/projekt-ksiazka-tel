#define _CRT_SECURE_NO_WARNINGS

#include "ContactFormView.h"
#include "../ui/Label.h"
#include "../ui/Button.h"
#include "../ui/InputField.h"
#include "../constants/FontConstants.h"
#include "../ui/Colors.h"
#include "../constants/IconConstants.h"
#include "../contact/ContactManager.h"
#include "../contact/ContactType.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <allegro5/allegro.h>

#define MAX_FORM_FIELDS 8

/**
 * @brief Statyczny wskaźnik na callback obsługujący zatwierdzenie formularza kontaktu.
 */
static ContactFormSubmitCallback s_submit_callback = NULL;

/**
 * @brief Statyczny wskaźnik na dane użytkownika przekazywane do callbacka.
 */
static void* s_user_data = NULL;

// Deklaracje funkcji obsługujących kliknięcia przycisków
static void save_button_clicked(void* user_data);
static void cancel_button_clicked(void* user_data);

/**
 * @brief Struktura przechowująca dane formularza kontaktu.
 */
typedef struct {
    Window* window;        ///< Okno dialogowe formularza
    Window* parent_window; ///< Okno nadrzędne
    Button* save_button;   ///< Przycisk zapisu
    Button* cancel_button; ///< Przycisk anulowania
    Contact* contact;      ///< Edytowany kontakt lub NULL dla nowego

    // Pola wejściowe
    InputField* firstname_field;
    InputField* lastname_field;
    InputField* phone_field;
    InputField* street_field;
    InputField* number_field;
    InputField* postal_code_field;
    InputField* city_field;
    InputField* country_field;

    // Tablica dla łatwej iteracji po polach
    InputField* fields[MAX_FORM_FIELDS];
    int field_count;

    // Indeks aktualnie aktywnego pola
    int focused_field_index;
} ContactForm;

/**
 * @brief Tworzy i wyświetla formularz kontaktu (dodawanie/edycja).
 *
 * @param parent_window Okno nadrzędne, do którego należy formularz.
 * @param contact_to_edit Kontakt do edycji lub NULL dla nowego kontaktu.
 */
void contact_form_view_create(Window* parent_window, Contact* contact_to_edit) {
    // Utwórz nowe okno dla formularza
    int form_width = 400;
    int form_height = 500;

    // Wyśrodkuj formularz względem okna nadrzędnego
    int parent_width = parent_window ? parent_window->width : 800;
    int parent_height = parent_window ? parent_window->height : 600;

    int form_x = (parent_width - form_width) / 2;
    int form_y = (parent_height - form_height) / 2;

    Window* form_window = window_create(form_width, form_height, "Formularz Kontaktu");
    if (!form_window) return;

    // Utwórz strukturę formularza
    ContactForm* form = (ContactForm*)malloc(sizeof(ContactForm));
    if (!form) {
        window_destroy(form_window);
        return;
    }

    // Inicjalizuj strukturę formularza
    memset(form, 0, sizeof(ContactForm));
    form->window = form_window;
    form->contact = contact_to_edit;
    form->parent_window = parent_window;
    form->field_count = 0;
    form->focused_field_index = -1;

    // Utwórz pola wejściowe
    int field_width = 350;
    int field_height = 30;
    int field_x = (form_width - field_width) / 2;
    int field_y = 70;
    int field_spacing = field_height + 35;
    FontType field_font = FONT_TYPE_DISPLAY;

    // Pole: Imię
    form->firstname_field = input_field_create(
        field_x, field_y,
        field_width, field_height,
        "Imię", "Wprowadź imię",
        field_font, false,
        INPUT_VALIDATE_ALPHA_REQUIRED, CONTACT_FIRSTNAME_MAX_LEN
    );
    form->fields[form->field_count++] = form->firstname_field;

    // Pole: Nazwisko
    field_y += field_spacing;
    form->lastname_field = input_field_create(
        field_x, field_y,
        field_width, field_height,
        "Nazwisko", "Wprowadź nazwisko",
        field_font, false,
		INPUT_VALIDATE_ALPHA, CONTACT_LASTNAME_MAX_LEN
    );
    form->fields[form->field_count++] = form->lastname_field;

    // Pole: Telefon
    field_y += field_spacing;
    form->phone_field = input_field_create(
        field_x, field_y,
        field_width, field_height,
        "Telefon", "Wprowadź numer telefonu",
        field_font, false,
        INPUT_VALIDATE_PHONE, CONTACT_PHONE_MAX_LEN
    );
    form->fields[form->field_count++] = form->phone_field;

    // Pole: Ulica
    field_y += field_spacing;
    form->street_field = input_field_create(
        field_x, field_y,
        field_width * 0.7, field_height,
        "Adres - Ulica", "Nazwa ulicy",
        field_font, false,
		INPUT_VALIDATE_NONE, ADDRESS_STREET_MAX_LEN
    );
    form->fields[form->field_count++] = form->street_field;

    // Pole: Numer (obok ulicy)
    form->number_field = input_field_create(
        field_x + field_width * 0.75, field_y,
        field_width * 0.25, field_height,
        "Nr", "Numer",
        field_font, false,
        INPUT_VALIDATE_NONE, ADDRESS_NUMBER_MAX_LEN
    );
    form->fields[form->field_count++] = form->number_field;

    // Pole: Kod pocztowy
    field_y += field_spacing;
    form->postal_code_field = input_field_create(
        field_x, field_y,
        field_width * 0.3, field_height,
        "Kod pocztowy", "00-000",
        field_font, false,
        INPUT_VALIDATE_NONE, ADDRESS_POSTAL_MAX_LEN
    );
    form->fields[form->field_count++] = form->postal_code_field;

    // Pole: Miasto (obok kodu pocztowego)
    form->city_field = input_field_create(
        field_x + field_width * 0.35, field_y,
        field_width * 0.65, field_height,
        "Miasto", "Wprowadź nazwę miasta",
        field_font, false,
        INPUT_VALIDATE_ALPHA, ADDRESS_CITY_MAX_LEN
    );
    form->fields[form->field_count++] = form->city_field;

    // Pole: Kraj
    field_y += field_spacing;
    form->country_field = input_field_create(
        field_x, field_y,
        field_width, field_height,
        "Kraj", "Wprowadź nazwę kraju",
        field_font, false,
        INPUT_VALIDATE_ALPHA, ADDRESS_COUNTRY_MAX_LEN
    );
    form->fields[form->field_count++] = form->country_field;

    // Jeśli edytujemy kontakt, wypełnij pola danymi kontaktu
    if (contact_to_edit) {
        input_field_set_text(form->firstname_field, contact_to_edit->firstname);
        input_field_set_text(form->lastname_field, contact_to_edit->lastname);
        input_field_set_text(form->phone_field, contact_to_edit->phone);
        input_field_set_text(form->street_field, contact_to_edit->address.street);
        input_field_set_text(form->number_field, contact_to_edit->address.number);
        input_field_set_text(form->postal_code_field, contact_to_edit->address.postal);
        input_field_set_text(form->city_field, contact_to_edit->address.city);
        input_field_set_text(form->country_field, contact_to_edit->address.country);
    }

    // Ustaw fokus na pierwsze pole
    if (form->field_count > 0) {
        form->focused_field_index = 0;
        input_field_set_focus(form->fields[0], true);
    }

    // Utwórz przyciski z ikonami
    form->save_button = button_create_with_icon(
        form_width - 200, form_height - 50,
        80, 30,
        COLOR_BUTTON_GREEN,
        COLOR_BUTTON_TEXT,
        "Zapisz", FONT_TYPE_BOLD,
        icon_constants_get(ICON_ADD)
    );

    form->cancel_button = button_create_with_icon(
        form_width - 100, form_height - 50,
        80, 30,
        COLOR_BUTTON_RED,
        COLOR_BUTTON_TEXT,
        "Anuluj", FONT_TYPE_BOLD,
        icon_constants_get(ICON_DELETE)
    );

    // Zmienna śledząca czy formularz powinien się zamknąć
    bool should_close = false;

    // Struktura do przekazania danych do handlerów przycisków
    struct ButtonUserData {
        ContactForm* form;
        bool* should_close;
    };

    struct ButtonUserData* save_data = (struct ButtonUserData*)malloc(sizeof(struct ButtonUserData));
    save_data->form = form;
    save_data->should_close = &should_close;

    struct ButtonUserData* cancel_data = (struct ButtonUserData*)malloc(sizeof(struct ButtonUserData));
    cancel_data->form = form;
    cancel_data->should_close = &should_close;

    // Ustaw obsługę kliknięć przycisków
    button_set_click_handler(form->save_button, save_button_clicked, save_data);
    button_set_click_handler(form->cancel_button, cancel_button_clicked, cancel_data);

    // Utwórz bitmapę dla statycznego tła
    ALLEGRO_BITMAP* prev_target = al_get_target_bitmap();
    ALLEGRO_BITMAP* static_bg = al_create_bitmap(form_width, form_height);
    if (static_bg) {
        al_set_target_bitmap(static_bg);
        al_clear_to_color(COLOR_FORM_BACKGROUND);
        FontType title_font = FONT_TYPE_BOLD;
        if (form->contact) {
            draw_label(20, 20, "Edytuj kontakt", COLOR_TEXT, title_font);
        } else {
            draw_label(20, 20, "Dodaj nowy kontakt", COLOR_TEXT, title_font);
        }
        al_set_target_bitmap(prev_target);
    }

    // Główna pętla obsługi formularza
    bool running = true;
    bool need_redraw = true;
    int active_field_idx = form->focused_field_index; // Track which field needs redrawing

    // Create buffer for partial updates
    ALLEGRO_BITMAP* field_buffer = NULL;

    while (running) {
        // Check if form should close
        if (should_close) {
            running = false;
        }

        bool has_event = false;
        ALLEGRO_EVENT ev;

        // Process all available events without waiting
        while (al_get_next_event(form_window->queue, &ev)) {
            has_event = true;

            if (ev.type == ALLEGRO_EVENT_DISPLAY_CLOSE) {
                running = false;
            }

            // Handle button events
            if (button_handle_event(form->save_button, &ev)) {
                need_redraw = true;
            }
            else if (button_handle_event(form->cancel_button, &ev)) {
                need_redraw = true;
            }
            // Fast path for keyboard events in the focused field
            else if (ev.type == ALLEGRO_EVENT_KEY_CHAR && form->focused_field_index >= 0) {
                if (input_field_handle_event(form->fields[form->focused_field_index], &ev)) {
                    // Only redraw the active field
                    active_field_idx = form->focused_field_index;
                    need_redraw = true;
                }
            }
            // Regular event handling for other events
            else {
                bool handled = false;

                if (form->focused_field_index >= 0) {
                    handled = input_field_handle_event(form->fields[form->focused_field_index], &ev);
                    if (handled) {
                        active_field_idx = form->focused_field_index;
                        need_redraw = true;
                    }
                }

                // Check other fields if not handled
                if (!handled) {
                    for (int i = 0; i < form->field_count; i++) {
                        if (input_field_handle_event(form->fields[i], &ev)) {
                            if (i != form->focused_field_index) {
                                if (form->focused_field_index >= 0) {
                                    input_field_set_focus(form->fields[form->focused_field_index], false);
                                }
                                form->focused_field_index = i;
                            }
                            active_field_idx = i;
                            handled = true;
                            need_redraw = true;
                            break;
                        }
                    }
                }

                // Tab navigation
                if (ev.type == ALLEGRO_EVENT_KEY_DOWN && ev.keyboard.keycode == ALLEGRO_KEY_TAB) {
                    if (form->focused_field_index >= 0) {
                        input_field_set_focus(form->fields[form->focused_field_index], false);

                        if (ev.keyboard.modifiers & ALLEGRO_KEYMOD_SHIFT) {
                            form->focused_field_index--;
                            if (form->focused_field_index < 0) {
                                form->focused_field_index = form->field_count - 1;
                            }
                        } else {
                            form->focused_field_index++;
                            if (form->focused_field_index >= form->field_count) {
                                form->focused_field_index = 0;
                            }
                        }

                        input_field_set_focus(form->fields[form->focused_field_index], true);
                        active_field_idx = form->focused_field_index;
                        need_redraw = true;
                    }
                }
            }
        }

        // Very short sleep only if no events to process
        if (!has_event) {
            al_rest(0.001); // Much shorter sleep (1ms instead of 10ms)
        }

        // Redraw only when necessary
        if (need_redraw) {
            // Draw static background first
            if (static_bg) {
                al_draw_bitmap(static_bg, 0, 0, 0);
            } else {
                al_clear_to_color(COLOR_FORM_BACKGROUND);
            }

            // Draw all input fields 
            for (int i = 0; i < form->field_count; i++) {
                input_field_draw(form->fields[i]);
            }

            // Draw buttons
            button_draw(form->save_button);
            button_draw(form->cancel_button);

            al_flip_display();
            need_redraw = false;
        }
    }

    // Zwolnij zasoby
    for (int i = 0; i < form->field_count; i++) {
        input_field_destroy(form->fields[i]);
    }

    button_destroy(form->save_button);
    button_destroy(form->cancel_button);
    free(save_data);
    free(cancel_data);
    free(form);
    window_destroy(form_window);

    // Zniszcz bitmapę statycznego tła
    if (static_bg) {
        al_destroy_bitmap(static_bg);
    }
}

/**
 * @brief Handler kliknięcia przycisku "Zapisz".
 *
 * Waliduje pola formularza, tworzy strukturę Contact i wywołuje callback.
 *
 * @param user_data Wskaźnik na strukturę ButtonUserData.
 */
static void save_button_clicked(void* user_data) {
    struct ButtonUserData {
        ContactForm* form;
        bool* should_close;
    };

    struct ButtonUserData* data = (struct ButtonUserData*)user_data;
    ContactForm* form = data->form;

    printf("Save button clicked\n");

    // Walidacja wszystkich pól
    bool all_valid = true;
    for (int i = 0; i < form->field_count; i++) {
        if (!input_field_is_valid(form->fields[i])) {
            all_valid = false;
            input_field_set_focus(form->fields[i], true);
            if (form->focused_field_index >= 0 && form->focused_field_index != i) {
                input_field_set_focus(form->fields[form->focused_field_index], false);
            }
            form->focused_field_index = i;
            break;
        }
    }

    if (all_valid) {
        // Utwórz strukturę kontaktu na podstawie danych z formularza
        Contact new_contact;
        memset(&new_contact, 0, sizeof(Contact));

        // Skopiuj ID jeśli edytujemy istniejący kontakt
        if (form->contact) {
            new_contact.id = form->contact->id;
        }

        // Skopiuj dane z pól do kontaktu
        strncpy(new_contact.firstname, input_field_get_text(form->firstname_field), CONTACT_FIRSTNAME_MAX_LEN - 1);
        strncpy(new_contact.lastname, input_field_get_text(form->lastname_field), CONTACT_LASTNAME_MAX_LEN - 1);
        strncpy(new_contact.phone, input_field_get_text(form->phone_field), CONTACT_PHONE_MAX_LEN - 1);

        // Pola adresowe
        strncpy(new_contact.address.street, input_field_get_text(form->street_field), ADDRESS_STREET_MAX_LEN - 1);
        strncpy(new_contact.address.number, input_field_get_text(form->number_field), ADDRESS_NUMBER_MAX_LEN - 1);
        strncpy(new_contact.address.postal, input_field_get_text(form->postal_code_field), ADDRESS_POSTAL_MAX_LEN - 1);
        strncpy(new_contact.address.city, input_field_get_text(form->city_field), ADDRESS_CITY_MAX_LEN - 1);
        strncpy(new_contact.address.country, input_field_get_text(form->country_field), ADDRESS_COUNTRY_MAX_LEN - 1);

        // Zapewnij zakończenie zerem
        new_contact.firstname[CONTACT_FIRSTNAME_MAX_LEN - 1] = '\0';
        new_contact.lastname[CONTACT_LASTNAME_MAX_LEN - 1] = '\0';
        new_contact.phone[CONTACT_PHONE_MAX_LEN - 1] = '\0';
        new_contact.address.street[ADDRESS_STREET_MAX_LEN - 1] = '\0';
        new_contact.address.number[ADDRESS_NUMBER_MAX_LEN - 1] = '\0';
        new_contact.address.postal[ADDRESS_POSTAL_MAX_LEN - 1] = '\0';
        new_contact.address.city[ADDRESS_CITY_MAX_LEN - 1] = '\0';
        new_contact.address.country[ADDRESS_COUNTRY_MAX_LEN - 1] = '\0';

        // Wywołaj callback jeśli ustawiony
        if (s_submit_callback) {
            s_submit_callback(&new_contact, s_user_data);
        }

        // Zamknij formularz
        *data->should_close = true;
    }
}

/**
 * @brief Handler kliknięcia przycisku "Anuluj".
 *
 * Ustawia flagę zamknięcia formularza.
 *
 * @param user_data Wskaźnik na strukturę ButtonUserData.
 */
static void cancel_button_clicked(void* user_data) {
    struct ButtonUserData {
        ContactForm* form;
        bool* should_close;
    };

    struct ButtonUserData* data = (struct ButtonUserData*)user_data;

    printf("Cancel button clicked\n");

    // Ustaw flagę zamknięcia formularza
    *data->should_close = true;
}

/**
 * @brief Ustawia callback wywoływany po zatwierdzeniu formularza kontaktu.
 *
 * @param callback Funkcja callback.
 * @param user_data Dodatkowe dane użytkownika przekazywane do callbacka.
 */
void contact_form_set_submit_callback(ContactFormSubmitCallback callback, void* user_data) {
    s_submit_callback = callback;
    s_user_data = user_data;
}