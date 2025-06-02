/**
 * @file main.c
 * @brief Główny plik programu książki telefonicznej
 * 
 * Program umożliwia zarządzanie kontaktami, w tym ich dodawanie, edycję, 
 * usuwanie oraz wyszukiwanie. Wykorzystuje bibliotekę Allegro 5 do
 * stworzenia graficznego interfejsu użytkownika.
 */

#define _CRT_SECURE_NO_WARNINGS

#include <allegro5/allegro.h>
#include <allegro5/allegro_primitives.h>
#include <allegro5/allegro_font.h>
#include <allegro5/allegro_ttf.h>
#include <allegro5/allegro_image.h>
#include <stdio.h>
#include "views/MainView.h"
#include "utils/utils.h"
#include "constants/FileConstants.h"
#include "contact/ContactType.h"
#include "contact/ContactManager.h"

/** @brief Globalna lista kontaktów */
Contact* contact_head = NULL;

/**
 * @brief Tworzy przykładowe kontakty testowe
 * 
 * Funkcja tworzy 10 przykładowych kontaktów z różnymi danymi,
 * które mogą być wykorzystane do testowania aplikacji.
 */
void create_placeholder_contacts() {
    // Create addresses for placeholder contacts
    Address address1 = { "Main St", "1", "00-001", "Warsaw", "Poland" };
    Address address2 = { "Second St", "2", "00-002", "Berlin", "Germany" };
    Address address3 = { "Third St", "3", "00-003", "Paris", "France" };
    Address address4 = { "Fourth Ave", "4", "00-004", "Rome", "Italy" };
    Address address5 = { "Fifth Blvd", "5", "00-005", "Madrid", "Spain" };
    Address address6 = { "Sixth Rd", "6", "00-006", "Lisbon", "Portugal" };
    Address address7 = { "Seventh Ln", "7", "00-007", "Amsterdam", "Netherlands" };
    Address address8 = { "Eighth Pl", "8", "00-008", "Brussels", "Belgium" };
    Address address9 = { "Ninth Dr", "9", "00-009", "Stockholm", "Sweden" };
    Address address10 = { "Tenth Ct", "10", "00-010", "Oslo", "Norway" };

    // Clear any existing contacts
    while (contact_head) {
        Contact* temp = contact_head;
        contact_head = contact_head->next;
        free(temp);
    }

    // Add placeholder contacts to the list
    contact_head = addContact(contact_head, 1, "Jan", "Kowalski", "+48 123 456 789", address1);
    contact_head = addContact(contact_head, 2, "Anna", "Nowak", "+48 987 654 321", address2);
    contact_head = addContact(contact_head, 3, "Piotr", "Wisniewski", "+48 111 222 333", address3);
    contact_head = addContact(contact_head, 4, "Maria", "Wojcik", "+48 444 555 666", address4);
    contact_head = addContact(contact_head, 5, "Andrzej", "Kowalczyk", "+48 777 888 999", address5);
    contact_head = addContact(contact_head, 6, "Katarzyna", "Lewandowska", "+48 555 444 333", address6);
    contact_head = addContact(contact_head, 7, "Tomasz", "Zielinski", "+48 222 111 000", address7);
    contact_head = addContact(contact_head, 8, "Małgorzata", "Szymanska", "+48 333 444 555", address8);
    contact_head = addContact(contact_head, 9, "Michał", "Wozniak", "+48 666 777 888", address9);
    contact_head = addContact(contact_head, 10, "Barbara", "Dabrowska", "+48 999 888 777", address10);

    printf("Created %d placeholder contacts\n", 10);
}

/**
 * @brief Zapisuje kontakty do plików
 * 
 * Zapisuje wszystkie kontakty zarówno w formacie binarnym,
 * jak i tekstowym dla celów kopii zapasowej.
 */
void save_contacts_to_files() {
    if (contact_head) {
        printf("Saving placeholder contacts to files...\n");

        // Save to binary file
        saveFileBin(contact_head, contacts_filename_bin);

        // Save to text file
        saveFileTxt(contact_head, contacts_filename_txt);

        printf("Contacts saved successfully.\n");
    }
    else {
        printf("No contacts to save.\n");
    }
}

/**
 * @brief Główna funkcja programu
 * 
 * Inicjalizuje bibliotekę Allegro i jej komponenty,
 * obsługuje tworzenie przykładowych danych (jeśli użytkownik tego chce),
 * oraz uruchamia główne okno aplikacji.
 * 
 * @return int Kod zakończenia programu (0 - sukces, -1 - błąd)
 */
int main() {
    // Check if we want to generate and save placeholder data
    printf("Do you want to create and save placeholder contacts? (y/n): ");
    char response;
    if (scanf(" %c", &response) != 1) {
        fprintf(stderr, "Error reading input. Exiting...\n");
        return -1;
    }

    if (response == 'y' || response == 'Y') {
        // Create placeholder contacts and save to files
        create_placeholder_contacts();
        save_contacts_to_files();

        // Exit if that's all we needed to do
        printf("Placeholder contacts created and saved. Press Enter to continue to the application...");
        int ch = getchar(); // Consume the newline from previous input
        if (ch == EOF) {
            fprintf(stderr, "Error reading input. Exiting...\n");
            return -1;
        }
        (void)ch; // Explicitly indicate that the return value is intentionally ignored
        //getchar(); // Wait for Enter
    }

    if (!al_init()) {
        fprintf(stderr, "Failed to initialize Allegro!\n");
        return -1;
    }

    if (!al_init_primitives_addon()) {
        fprintf(stderr, "Failed to initialize primitives addon!\n");
        return -1;
    }

    if (!al_init_font_addon()) {
        fprintf(stderr, "Failed to initialize font addon!\n");
        return -1;
    }

    if (!al_init_ttf_addon()) {
        fprintf(stderr, "Failed to initialize TTF addon!\n");
        return -1;
    }

    if (!al_install_keyboard()) {
        fprintf(stderr, "Failed to initialize keyboard!\n");
        return -1;
    }

    if (!al_install_mouse()) {
        fprintf(stderr, "Failed to initialize mouse!\n");
        return -1;
    }

    if (!al_init_image_addon()) {
        fprintf(stderr, "Failed to initialize image addon!\n");
        return -1;
    }

    // Clear any previous contacts before starting the application
    Contact* current = contact_head;
    while (current) {
        Contact* temp = current;
        current = current->next;
        free(temp);
    }
    contact_head = NULL;

    // Now the app will load contacts from file in main_view_create
    main_view_create(1200, 800, "Książka Telefoniczna");
    return 0;
}