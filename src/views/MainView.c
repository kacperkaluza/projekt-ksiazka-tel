/**
 * @file MainView.c
 * @brief Implementacja głównego widoku aplikacji książki adresowej
 *
 * Ten plik zawiera implementację głównego interfejsu użytkownika aplikacji,
 * w tym wyświetlanie listy kontaktów, obsługę sortowania, filtrowania
 * i podstawowych operacji na kontaktach (dodawanie, edycja, usuwanie).
 */

#include "MainView.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "../ui/Label.h"
#include "../ui/TableDisplay.h"
#include "../ui/Button.h"
#include "../ui/TextInput.h"
#include "../ui/Colors.h"
#include "../constants/IconConstants.h"
#include "../constants/FontConstants.h"
#include "../constants/FileConstants.h"
#include "../ui/DropdownList.h"
#include "../contact/ContactManager.h"
#include "../contact/ContactSort.h"
#include "../utils/utils.h"
#include "../contact/ContactType.h"
#include "ContactFormView.h"

// Zewnętrzna deklaracja, aby uzyskać dostęp do contact_head z main.c
extern Contact* contact_head;

/**
 * @brief Stan sortowania kontaktów
 */
static SortField current_sort_field = SORT_BY_ID;
static SortDirection current_sort_direction = SORT_ASCENDING;

/**
 * @brief Bufor tekstu do filtrowania kontaktów
 */
static char current_search_text[TEXT_INPUT_MAX_LENGTH] = "";

// Deklaracje funkcji obsługujących akcje na kontaktach
static void add_contact_button_click(void* user_data);
static void edit_contact_button_click(Contact* contact, void* user_data);
static void delete_contact_button_click(Contact* contact, void* user_data);
static void handle_contact_submit(Contact* contact, void* user_data);
static void dropdown_item_selected(int index, const char* value, void* user_data);
static void sort_direction_button_click(void* user_data);
static void update_search_filter(TextInput* search_input);

/**
 * @brief Sprawdza, czy dany kontakt pasuje do tekstu wyszukiwania.
 *
 * Przeszukuje wszystkie pola tekstowe kontaktu (ID, imię, nazwisko, telefon, adres, miasto, kraj)
 * ignorując wielkość liter. Jeśli tekst wyszukiwania jest pusty, zwraca true.
 *
 * @param contact Wskaźnik na kontakt do sprawdzenia.
 * @param search_text Tekst wyszukiwania.
 * @return true jeśli kontakt pasuje do wyszukiwania, false w przeciwnym razie.
 */
static bool contact_matches_search(Contact* contact, const char* search_text) {
    if (search_text == NULL || search_text[0] == '\0') {
        return true;  // Pusty tekst wyszukiwania pasuje do wszystkiego
    }
    
    // Zamiana tekstu wyszukiwania na małe litery (ignorowanie wielkości liter)
    char search_lower[TEXT_INPUT_MAX_LENGTH];
    strncpy_s(search_lower, TEXT_INPUT_MAX_LENGTH, search_text, TEXT_INPUT_MAX_LENGTH - 1);
    search_lower[TEXT_INPUT_MAX_LENGTH - 1] = '\0';
    
    for (int i = 0; search_lower[i]; i++) {
        search_lower[i] = tolower(search_lower[i]);
    }
    
    // Wyszukiwanie (ignorując wielkość liter) we wszystkich polach tekstowych
    char field_lower[TEXT_INPUT_MAX_LENGTH];
    
    // Sprawdź ID (najpierw konwertuj na string)
    char id_str[20];
    sprintf_s(id_str, sizeof(id_str), "%d", contact->id);
    if (strstr(id_str, search_lower) != NULL) {
        return true;
    }
    
    // Sprawdź imię
    strncpy_s(field_lower, TEXT_INPUT_MAX_LENGTH, contact->firstname, TEXT_INPUT_MAX_LENGTH - 1);
    field_lower[TEXT_INPUT_MAX_LENGTH - 1] = '\0';
    for (int i = 0; field_lower[i]; i++) {
        field_lower[i] = tolower(field_lower[i]);
    }
    if (strstr(field_lower, search_lower) != NULL) {
        return true;
    }
    
    // Sprawdź nazwisko
    strncpy_s(field_lower, TEXT_INPUT_MAX_LENGTH, contact->lastname, TEXT_INPUT_MAX_LENGTH - 1);
    field_lower[TEXT_INPUT_MAX_LENGTH - 1] = '\0';
    for (int i = 0; field_lower[i]; i++) {
        field_lower[i] = tolower(field_lower[i]);
    }
    if (strstr(field_lower, search_lower) != NULL) {
        return true;
    }
    
    // Sprawdź telefon
    strncpy_s(field_lower, TEXT_INPUT_MAX_LENGTH, contact->phone, TEXT_INPUT_MAX_LENGTH - 1);
    field_lower[TEXT_INPUT_MAX_LENGTH - 1] = '\0';
    for (int i = 0; field_lower[i]; i++) {
        field_lower[i] = tolower(field_lower[i]);
    }
    if (strstr(field_lower, search_lower) != NULL) {
        return true;
    }
    
    // Sprawdź pola adresowe
    // Ulica
    strncpy_s(field_lower, TEXT_INPUT_MAX_LENGTH, contact->address.street, TEXT_INPUT_MAX_LENGTH - 1);
    field_lower[TEXT_INPUT_MAX_LENGTH - 1] = '\0';
    for (int i = 0; field_lower[i]; i++) {
        field_lower[i] = tolower(field_lower[i]);
    }
    if (strstr(field_lower, search_lower) != NULL) {
        return true;
    }
    
    // Miasto
    strncpy_s(field_lower, TEXT_INPUT_MAX_LENGTH, contact->address.city, TEXT_INPUT_MAX_LENGTH - 1);
    field_lower[TEXT_INPUT_MAX_LENGTH - 1] = '\0';
    for (int i = 0; field_lower[i]; i++) {
        field_lower[i] = tolower(field_lower[i]);
    }
    if (strstr(field_lower, search_lower) != NULL) {
        return true;
    }
    
    // Kraj
    strncpy_s(field_lower, TEXT_INPUT_MAX_LENGTH, contact->address.country, TEXT_INPUT_MAX_LENGTH - 1);
    field_lower[TEXT_INPUT_MAX_LENGTH - 1] = '\0';
    for (int i = 0; field_lower[i]; i++) {
        field_lower[i] = tolower(field_lower[i]);
    }
    if (strstr(field_lower, search_lower) != NULL) {
        return true;
    }
    
    // Nie znaleziono dopasowania
    return false;
}

/**
 * @brief Aktualizuje globalny filtr wyszukiwania na podstawie tekstu z pola tekstowego.
 *
 * @param search_input Wskaźnik na pole tekstowe wyszukiwania.
 */
static void update_search_filter(TextInput* search_input) {
    const char* search_text = text_input_get_text(search_input);
    strncpy_s(current_search_text, TEXT_INPUT_MAX_LENGTH, search_text, TEXT_INPUT_MAX_LENGTH - 1);
    current_search_text[TEXT_INPUT_MAX_LENGTH - 1] = '\0';
    printf("Filtr wyszukiwania zaktualizowany na: %s\n", current_search_text);
}

/**
 * @brief Callback wywoływany po wybraniu elementu z listy rozwijanej sortowania.
 *
 * Ustawia pole sortowania i sortuje kontakty według wybranego kryterium.
 *
 * @param index Indeks wybranego elementu.
 * @param value Tekst wybranego elementu.
 * @param user_data Dodatkowe dane użytkownika (nieużywane).
 */
static void dropdown_item_selected(int index, const char* value, void* user_data) {
    printf("Wybrano element z listy: index=%d, wartość=%s\n", index, value);
    
    // Ustaw pole sortowania na podstawie wyboru z listy
    switch (index) {
        case 0: current_sort_field = SORT_BY_ID; break;
        case 1: current_sort_field = SORT_BY_FIRSTNAME; break;
        case 2: current_sort_field = SORT_BY_LASTNAME; break;
        case 3: current_sort_field = SORT_BY_PHONE; break;
        case 4: current_sort_field = SORT_BY_ADDRESS; break;
        case 5: current_sort_field = SORT_BY_CITY; break;
        case 6: current_sort_field = SORT_BY_COUNTRY; break;
        default: current_sort_field = SORT_BY_ID; break;
    }
    
    // Sortuj kontakty według wybranego pola i aktualnego kierunku
    contact_head = sortContacts(contact_head, current_sort_field, current_sort_direction);
}

/**
 * @brief Obsługuje kliknięcie przycisku zmiany kierunku sortowania.
 *
 * Przełącza kierunek sortowania i sortuje kontakty ponownie.
 *
 * @param user_data Wskaźnik na przycisk sortowania.
 */
static void sort_direction_button_click(void* user_data) {
    // Przełącz kierunek sortowania
    current_sort_direction = (current_sort_direction == SORT_ASCENDING) ? 
                            SORT_DESCENDING : SORT_ASCENDING;
    
    // Posortuj kontakty według nowego kierunku
    contact_head = sortContacts(contact_head, current_sort_field, current_sort_direction);
    
    // Zaktualizuj ikonę przycisku (odświeżenie w głównej pętli)
    Button* sort_button = (Button*)user_data;
    if (sort_button) {
        sort_button->icon = icon_constants_get(
            current_sort_direction == SORT_ASCENDING ? ICON_ARROW_UP : ICON_ARROW_DOWN
        );
    }
    
    printf("Zmieniono kierunek sortowania na: %s\n", 
           current_sort_direction == SORT_ASCENDING ? "Rosnąco" : "Malejąco");
}

/**
 * @brief Tworzy główne okno widoku kontaktów i inicjalizuje zasoby.
 *
 * Wczytuje kontakty z pliku, sortuje je, tworzy okno i uruchamia główną pętlę widoku.
 * Po zakończeniu zapisuje kontakty i zwalnia zasoby.
 *
 * @param width Szerokość okna.
 * @param height Wysokość okna.
 * @param title Tytuł okna.
 */
void main_view_create(int width, int height, const char* title) {
    // Inicjalizacja czcionek i ikon
    font_constants_init(18);
    icon_constants_init();
    
    // Wczytaj kontakty z pliku
    printf("Wczytywanie kontaktów z pliku...\n");
    readFile(&contact_head);
    
    // Jeśli kontakty zostały wczytane, posortuj je według domyślnych ustawień
    if (contact_head) {
        // Sortuj kontakty według domyślnych ustawień
        contact_head = sortContacts(contact_head, current_sort_field, current_sort_direction);
        printf("Kontakty wczytane i posortowane.\n");
    } else {
        printf("Nie wczytano kontaktów lub plik nie istnieje. Rozpoczynanie z pustą listą.\n");
    }

    Window* window = window_create(width, height, title);
    if (!window) return;
    
    // Zarejestruj callback do obsługi formularza kontaktu
    contact_form_set_submit_callback(handle_contact_submit, window);
    
    main_view_loop(window);
    window_destroy(window);
    
    // Zapisz kontakty do plików binarnych i tekstowych (backup)
    printf("Zapisywanie kontaktów do plików...\n");
    saveFileBin(contact_head, contacts_filename_bin);
    saveFileTxt(contact_head, contacts_filename_txt);
    printf("Kontakty zapisane pomyślnie.\n");

    // Zwolnij zasoby
    font_constants_cleanup();
    icon_constants_cleanup();
}

/**
 * @brief Główna pętla widoku kontaktów.
 *
 * Obsługuje zdarzenia użytkownika, rysuje interfejs, zarządza filtrowaniem, sortowaniem i przewijaniem listy kontaktów.
 *
 * @param window Wskaźnik na główne okno aplikacji.
 */
void main_view_loop(Window* window) {
    bool running = true;
    int scroll_row = 0;
    int max_visible_rows = 0;
    bool need_redraw = true;
    
    // Flaga śledząca czy lista jest filtrowana
    bool is_filtering = false;
    Contact* filtered_contacts = NULL;

    // Zmienna śledząca poprzedni stan rozwinięcia listy rozwijanej
    bool previous_dropdown_open = false;

    // Zwiększone marginesy i odstępy dla lepszego układu
    const int margin = 30; // Zwiększono z 20 dla większej przestrzeni
    
    // Pozycja etykiety - na górze z większym marginesem
    int header_x = margin;
    int header_y = margin * 2; // Większy odstęp pionowy
    
    // Pozycja pola wyszukiwania - po prawej od nagłówka
    int search_input_x = header_x + 200;
    int search_input_y = header_y;
    int search_input_width = 350;
    int search_input_height = 40;
    
    // Pozycja listy rozwijanej - poniżej nagłówka z większym odstępem
    int dropdown_x = header_x;
    int dropdown_y = header_y + 60; // Większy odstęp pionowy
    
    // Więcej miejsca na rozwinięcie listy - miejsce na 5 pozycji
    const int dropdown_expanded_height = 40 * 6; // 40px na pozycję + nagłówek, razem 5 pozycji
    
    // Parametry tabeli - przesunięta niżej, by zrobić miejsce na rozwiniętą listę
    int x = margin;
    int base_table_y = dropdown_y + 80; // Pozycja bazowa gdy lista zamknięta
    int y = base_table_y; // Aktualna pozycja tabeli, zmieniana w zależności od stanu listy
    int row_height = 40;  // Większa czytelność
    
    // Szerokości kolumn dla lepszych proporcji
    int col_widths[] = { 50, 120, 120, 130, 160, 100, 100 };
    
    // Nagłówki tabeli
    const char* headers[] = { "ID", "Imię", "Nazwisko", "Telefon", "Adres", "Miasto", "Kraj" };
    int header_count = 7;
    
    // Utwórz pole tekstowe do wyszukiwania
    TextInput* search_input = text_input_create(
        search_input_x, search_input_y,
        search_input_width, search_input_height,
        "Szukaj kontaktów...",
        FONT_TYPE_DISPLAY
    );
    
    // Utwórz przycisk "Dodaj Kontakt" - w prawym górnym rogu z marginesem
    Button* add_button = button_create_with_icon(
        window->width - 180 - margin, header_y,  // Stały margines z prawej
        160, 40,                                // Większy przycisk
        COLOR_BUTTON_GREEN,                     // Zielone tło
        COLOR_BUTTON_TEXT,                      // Kolor tekstu
        "Dodaj Kontakt", FONT_TYPE_BOLD,        // Etykieta i czcionka
        icon_constants_get(ICON_ADD)            // Ikona
    );
    
    // Ustaw obsługę kliknięcia przycisku
    button_set_click_handler(add_button, add_contact_button_click, window);

    // Utwórz kontener na przyciski w wierszach tabeli
    TableRowButtons* row_buttons = table_row_buttons_create();
    
    // Utwórz listę rozwijaną z większą szerokością i wysokością
    DropdownList* filter_dropdown = dropdown_list_create(
        dropdown_x, dropdown_y,      // Pozycja pod nagłówkiem
        350, 40,                     // Większa szerokość i wysokość
        "Sortuj według:", "Wybierz pole",
        FONT_TYPE_DISPLAY           // Typ czcionki
    );
    
    // Utwórz przycisk zmiany kierunku sortowania obok listy rozwijanej
    Button* sort_direction_button = button_create_with_icon(
        dropdown_x + 360, dropdown_y,   // Pozycja obok listy
        40, 40,                         // Kwadratowy przycisk
        COLOR_LIGHT_GRAY,               // Jasnoszare tło
        COLOR_TEXT,                     // Kolor tekstu
        NULL,                           // Bez etykiety
        FONT_TYPE_DISPLAY,              // Typ czcionki
        icon_constants_get(ICON_ARROW_UP) // Strzałka w górę (rosnąco)
    );
    
    // Ustaw obsługę kliknięcia przycisku kierunku sortowania
    button_set_click_handler(sort_direction_button, sort_direction_button_click, sort_direction_button);
    
    // Dodaj pozycje do listy rozwijanej
    dropdown_list_add_item(filter_dropdown, "ID");
    dropdown_list_add_item(filter_dropdown, "Imię");
    dropdown_list_add_item(filter_dropdown, "Nazwisko");
    dropdown_list_add_item(filter_dropdown, "Telefon");
    dropdown_list_add_item(filter_dropdown, "Adres");
    dropdown_list_add_item(filter_dropdown, "Miasto");
    dropdown_list_add_item(filter_dropdown, "Kraj");
    
    // Ustaw callback po wyborze pozycji
    dropdown_list_set_item_selected_callback(filter_dropdown, dropdown_item_selected, window);
    
    // Domyślnie wybierz "ID"
    dropdown_list_select_item(filter_dropdown, 0);

    // Wymuś początkowe odświeżenie
    need_redraw = true;

    while (running) {
        // Sprawdź czy stan listy rozwijanej się zmienił i dostosuj pozycję tabeli
        if (filter_dropdown->is_open) {
            // Przesuń tabelę w dół, by zrobić miejsce na rozwiniętą listę
            y = base_table_y + dropdown_expanded_height;
            previous_dropdown_open = true;
        } else if (previous_dropdown_open) {
            // Resetuj pozycję tylko gdy lista właśnie się zamknęła
            y = base_table_y;
            previous_dropdown_open = false;
            // Wymuś odświeżenie po zamknięciu listy
            need_redraw = true;
        }
        
        // Przelicz max_visible_rows w razie zmiany rozmiaru okna
        int window_height = window->height;
        
        // Poprawka: oblicz max_visible_rows poprawnie
        // Uwzględnij nagłówek tabeli, odstęp od góry i margines dolny
        int table_header_height = row_height;
        int table_start_y = y;
        int bottom_margin = margin; // Stały margines na dole
        
        // Dostępna wysokość na wiersze = wysokość okna - pozycja startowa tabeli - nagłówek - margines dolny
        int available_height = window_height - table_start_y - table_header_height - bottom_margin;
        
        // Oblicz ile pełnych wierszy mieści się w dostępnej wysokości
        max_visible_rows = available_height / row_height;
        if (max_visible_rows < 1) max_visible_rows = 1;

        ALLEGRO_EVENT ev;
        al_wait_for_event(window->queue, &ev);

        if (ev.type == ALLEGRO_EVENT_DISPLAY_CLOSE) {
            running = false;
        }
        
        // Obsługa zdarzeń pola tekstowego
        if (text_input_handle_event(search_input, &ev)) {
            // Aktualizuj filtr wyszukiwania po zmianie tekstu
            update_search_filter(search_input);
            
            // Zastosuj logikę filtrowania
            if (current_search_text[0] != '\0') {
                // Zwolnij poprzednią listę filtrowanych kontaktów
                if (filtered_contacts) {
                    Contact* temp;
                    Contact* current = filtered_contacts;
                    while (current) {
                        temp = current;
                        current = current->next;
                        free(temp);
                    }
                    filtered_contacts = NULL;
                }
                
                // Utwórz nową listę filtrowaną na podstawie tekstu wyszukiwania
                Contact* result = NULL;
                Contact* tail = NULL;
                
                for (Contact* c = contact_head; c != NULL; c = c->next) {
                    if (contact_matches_search(c, current_search_text)) {
                        // Utwórz nowy węzeł kontaktu
                        Contact* new_node = (Contact*)malloc(sizeof(Contact));
                        if (new_node) {
                            // Skopiuj dane kontaktu
                            *new_node = *c;
                            new_node->next = NULL;
                            
                            // Dodaj do listy filtrowanej
                            if (result == NULL) {
                                result = new_node;
                                tail = new_node;
                            } else {
                                tail->next = new_node;
                                tail = new_node;
                            }
                        }
                    }
                }
                
                filtered_contacts = result;
                is_filtering = true;
            } else {
                // Jeśli pole wyszukiwania jest puste, wyłącz filtrowanie
                is_filtering = false;
                
                // Zwolnij poprzednią listę filtrowanych kontaktów
                if (filtered_contacts) {
                    Contact* temp;
                    Contact* current = filtered_contacts;
                    while (current) {
                        temp = current;
                        current = current->next;
                        free(temp);
                    }
                    filtered_contacts = NULL;
                }
            }
            
            // Resetuj pozycję przewijania po zmianie filtra
            scroll_row = 0;
            need_redraw = true;
        }
        // Obsługa zdarzeń listy rozwijanej
        else if (dropdown_list_handle_event(filter_dropdown, &ev)) {
            need_redraw = true;
        }
        // Obsługa zdarzeń przycisków - dodaj, zmiana kierunku sortowania, przyciski w wierszach
        else if (button_handle_event(add_button, &ev) ||
                 button_handle_event(sort_direction_button, &ev) ||
                 table_row_buttons_handle_event(row_buttons, &ev)) {
            need_redraw = true;
        }
        
        // Ulepszona nawigacja klawiaturą
        if (ev.type == ALLEGRO_EVENT_KEY_DOWN) {
            if (ev.keyboard.keycode == ALLEGRO_KEY_DOWN) {
                ++scroll_row;
                need_redraw = true;
            } else if (ev.keyboard.keycode == ALLEGRO_KEY_UP) {
                if (scroll_row > 0) {
                    --scroll_row;
                    need_redraw = true;
                }
            } else if (ev.keyboard.keycode == ALLEGRO_KEY_PGDN) {
                scroll_row += max_visible_rows;
                need_redraw = true;
            } else if (ev.keyboard.keycode == ALLEGRO_KEY_PGUP) {
                scroll_row -= max_visible_rows;
                if (scroll_row < 0) scroll_row = 0;
                need_redraw = true;
            } else if (ev.keyboard.keycode == ALLEGRO_KEY_HOME) {
                scroll_row = 0;
                need_redraw = true;
            } else if (ev.keyboard.keycode == ALLEGRO_KEY_END) {
                // Pobierz liczbę wszystkich wierszy
                int total_rows = 0;
                Contact* display_contacts = is_filtering ? filtered_contacts : contact_head;
                for (Contact* c = display_contacts; c; c = c->next) ++total_rows;
                
                scroll_row = total_rows > max_visible_rows ? total_rows - max_visible_rows : 0;
                need_redraw = true;
            }
        }
        
        // Ulepszone przewijanie kółkiem myszy
        if (ev.type == ALLEGRO_EVENT_MOUSE_AXES) {
            // Sprawdź czy kółko myszy zostało przesunięte
            if (ev.mouse.dz != 0) {
                // Przewijaj o kilka wierszy dla lepszego efektu
                int scroll_amount = 2; // Zmniejszono z 3 dla płynniejszego przewijania
                if (ev.mouse.dz < 0) { // przewijanie w dół (od użytkownika)
                    scroll_row += scroll_amount;
                } else if (ev.mouse.dz > 0 && scroll_row > 0) { // przewijanie w górę (do użytkownika)
                    scroll_row -= scroll_amount;
                    if (scroll_row < 0) scroll_row = 0;
                }
                need_redraw = true;
            }
        }

        if (ev.type == ALLEGRO_EVENT_DISPLAY_LOST) {
            // Obsługa utraty wyświetlacza
            need_redraw = true;
        } else if (ev.type == ALLEGRO_EVENT_DISPLAY_FOUND) {
            // Obsługa odzyskania wyświetlacza - wymuś odświeżenie
            need_redraw = true;
        } else if (ev.type == ALLEGRO_EVENT_DISPLAY_RESIZE) {
            // Obsługa zmiany rozmiaru okna
            al_acknowledge_resize(window->display);
            need_redraw = true;
        }

        // Wybierz listę kontaktów do wyświetlenia
        Contact* display_contacts = is_filtering ? filtered_contacts : contact_head;
        
        // Pobierz liczbę wszystkich wierszy w bieżącej liście
        int total_rows = 0;
        for (Contact* c = display_contacts; c; c = c->next) ++total_rows;

        // Ogranicz scroll_row do dozwolonego zakresu
        if (scroll_row < 0) scroll_row = 0;
        int max_scroll_row = total_rows - max_visible_rows;
        if (max_scroll_row < 0) max_scroll_row = 0;
        if (scroll_row > max_scroll_row) scroll_row = max_scroll_row;

        // Rysuj tylko gdy potrzeba
        if (need_redraw) {
            // Ustaw bufor docelowy przed rysowaniem
            al_set_target_backbuffer(window->display);
            
            al_clear_to_color(COLOR_BACKGROUND);

            FontType fontType = FONT_TYPE_DISPLAY;
            FontType headerFont = FONT_TYPE_BOLD;

            // Rysuj główny nagłówek z poprawną wielkością liter
            draw_label(header_x, header_y, "Lista Kontaktów:", COLOR_TEXT, headerFont);
            
            // Rysuj pole wyszukiwania
            text_input_draw(search_input);
            
            // Rysuj przycisk dodawania kontaktu
            button_draw(add_button);
            
            // Rysuj przycisk zmiany kierunku sortowania
            button_draw(sort_direction_button);
            
            // Rysuj linię oddzielającą kontrolki od tabeli
            al_draw_line(margin, y - 20, window->width - margin, y - 20, COLOR_GRAY, 1.5f);

            // Oblicz szerokość tabeli dla lepszych proporcji
            int table_width = 0;
            for (int i = 0; i < header_count; i++) {
                table_width += col_widths[i];
            }
            table_width += 80; // Szerokość kolumny z przyciskami akcji

            // Rysuj tabelę z przewijaniem, używając odpowiedniej listy kontaktów
            table_display_draw(
                x, y,
                row_height,
                col_widths, header_count,
                headers,
                display_contacts,   // Użyj filtrowanych kontaktów jeśli filtr aktywny
                fontType,
                COLOR_TABLE_HEADER,   // Kolor nagłówka
                COLOR_TABLE_CELL,     // Kolor komórek
                COLOR_GRID_LINE,      // Kolor siatki
                scroll_row,
                max_visible_rows,
                edit_contact_button_click,    // Callback edycji
                delete_contact_button_click,  // Callback usuwania
                window,                       // Dane użytkownika (wskaźnik na okno)
                row_buttons                   // Kontener przycisków w wierszach
            );

            // Rysuj wskaźniki przewijania jeśli jest więcej wierszy niż można wyświetlić
            if (total_rows > max_visible_rows) {
                int scroll_indicator_width = 10; // Zwiększono z 8
                int scroll_track_height = row_height * max_visible_rows;
                int scroll_x = x + table_width + 15; // Większy odstęp od tabeli
                int scroll_y = y + row_height; // Początek pod nagłówkiem
                int scrollbar_height = (max_visible_rows * scroll_track_height) / total_rows;
                if (scrollbar_height < 20) scrollbar_height = 20; // Minimalny rozmiar
                
                float scroll_position = 0;
                if (total_rows - max_visible_rows > 0) {
                    scroll_position = scroll_row / (float)(total_rows - max_visible_rows);
                }
                int scroll_offset = (int)((scroll_track_height - scrollbar_height) * scroll_position);
                
                // Rysuj tło wskaźnika przewijania
                al_draw_filled_rectangle(
                    scroll_x, scroll_y,
                    scroll_x + scroll_indicator_width, scroll_y + scroll_track_height,
                    COLOR_LIGHT_GRAY
                );
                
                // Rysuj wskaźnik przewijania
                al_draw_filled_rectangle(
                    scroll_x, scroll_y + scroll_offset,
                    scroll_x + scroll_indicator_width, scroll_y + scroll_offset + scrollbar_height,
                    COLOR_GRAY
                );
            }
            
            // Rysuj listę rozwijaną NA KOŃCU, by była zawsze na wierzchu
            dropdown_list_draw(filter_dropdown);

            al_flip_display();
            need_redraw = false;
        }
    }
    
    // Zwolnij zasoby
    button_destroy(add_button);
    button_destroy(sort_direction_button); // Zniszcz przycisk zmiany kierunku sortowania
    table_row_buttons_destroy(row_buttons);
    dropdown_list_destroy(filter_dropdown);
    text_input_destroy(search_input); // Zwolnij pole tekstowe
    
    // Zwolnij pamięć po filtrowanych kontaktach
    if (filtered_contacts) {
        Contact* temp;
        Contact* current = filtered_contacts;
        while (current) {
            temp = current;
            current = current->next;
            free(temp);
        }
    }
}

/**
 * @brief Callback obsługujący kliknięcie przycisku "Dodaj Kontakt".
 *
 * Otwiera formularz dodawania nowego kontaktu.
 *
 * @param user_data Wskaźnik na okno aplikacji.
 */
static void add_contact_button_click(void* user_data) {
    Window* window = (Window*)user_data;
    
    printf("Kliknięto przycisk Dodaj Kontakt!\n");
    
    // Otwórz formularz kontaktu bez kontaktu do edycji (nowy kontakt)
    contact_form_view_create(window, NULL);
}

/**
 * @brief Callback obsługujący kliknięcie przycisku edycji kontaktu.
 *
 * Otwiera formularz edycji wybranego kontaktu.
 *
 * @param contact Wskaźnik na kontakt do edycji.
 * @param user_data Wskaźnik na okno aplikacji.
 */
static void edit_contact_button_click(Contact* contact, void* user_data) {
    Window* window = (Window*)user_data;
    
    printf("Kliknięto przycisk Edytuj Kontakt dla ID: %d\n", contact->id);
    
    // Otwórz formularz kontaktu z kontaktem do edycji
    contact_form_view_create(window, contact);
}

/**
 * @brief Callback obsługujący kliknięcie przycisku usuwania kontaktu.
 *
 * Usuwa wybrany kontakt z listy.
 *
 * @param contact Wskaźnik na kontakt do usunięcia.
 * @param user_data Wskaźnik na okno aplikacji.
 */
static void delete_contact_button_click(Contact* contact, void* user_data) {
    Window* window = (Window*)user_data;
    
    printf("Kliknięto przycisk Usuń Kontakt dla ID: %d\n", contact->id);
    
    // Usuń kontakt z listy
    deleteContact(&contact_head, contact->id);
}

/**
 * @brief Callback obsługujący zatwierdzenie formularza kontaktu.
 *
 * Dodaje nowy kontakt lub aktualizuje istniejący, a następnie sortuje listę kontaktów.
 *
 * @param contact Wskaźnik na kontakt z formularza.
 * @param user_data Wskaźnik na okno aplikacji.
 */
static void handle_contact_submit(Contact* contact, void* user_data) {
    Window* window = (Window*)user_data;
    
    if (contact) {
        printf("Formularz kontaktu zatwierdzony: %s %s\n", contact->firstname, contact->lastname);
        
        // Sprawdź czy to edycja istniejącego kontaktu (ID > 0)
        if (contact->id > 0) {
            // Edycja - zaktualizuj istniejący kontakt nowymi danymi
            printf("Aktualizacja istniejącego kontaktu ID: %d\n", contact->id);
            editContact(contact_head, contact->id, 
                contact->firstname, contact->lastname, contact->phone, contact->address);
        } else {
            // Nowy kontakt - wygeneruj nowe ID i dodaj do listy
            int new_id = 0;  // Znajdź kolejne dostępne ID
            Contact* current = contact_head;
            while (current) {
                if (current->id > new_id) {
                    new_id = current->id;
                }
                current = current->next;
            }
            new_id++; // Zwiększ o 1, by uzyskać nowe ID
            
            printf("Tworzenie nowego kontaktu z ID: %d\n", new_id);
            
            // Utwórz nowy kontakt i dodaj do listy
            Address addr = contact->address;
            contact_head = addContact(contact_head, new_id, 
                contact->firstname, contact->lastname, contact->phone, addr);
        }
        
        // Posortuj kontakty według aktualnych ustawień sortowania
        contact_head = sortContacts(contact_head, current_sort_field, current_sort_direction);
    }
}