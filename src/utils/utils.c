/**
 * @file utils.c
 * @brief Plik zawierający funkcje pomocnicze do obsługi książki kontaktów
 * 
 * Ten plik zawiera implementację funkcji pomocniczych używanych w aplikacji książki kontaktów,
 * w tym funkcje do odczytu danych, zarządzania ID, oraz operacji na plikach.
 */

#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../contact/ContactType.h"
#include "../constants/FileConstants.h"

// Funkcja do wczytywania danych z klawiatury
void readCharLine(char* buffer, int size) {
    fgets(buffer, size, stdin);
    buffer[strcspn(buffer, "\n")] = '\0'; // Usuwanie nowej linii
}

// zwraca unikalne id zapisane w pliku i zapisuje nowe id zwiększone o 1 do pliku
int getIDfromFile(const char* filename) {
    FILE* file_id = fopen(contacts_id_filename_bin, "rb");
    int id_value;

    if (file_id == NULL) {
        // jeżeli plik nie istnieje utwórz go i zapisz 1 jako id (zwróci 0)
        file_id = fopen(contacts_id_filename_bin, "wb");
        id_value = 1;
        fwrite(&id_value, sizeof(int), 1, file_id);
        fclose(file_id);
    }
    else {
        fread(&id_value, sizeof(int), 1, file_id);
        fclose(file_id);

        id_value++;
        file_id = fopen(contacts_id_filename_bin, "wb");
        fwrite(&id_value, sizeof(int), 1, file_id);
        fclose(file_id);
    }
    return id_value - 1; // -1 bo wartość id została zwiększona o 1 by być zapisana do pliku
}

/*
funkcje do zapisu można teoretycznie połączyć w jedną kosztem czytelności kodu
dodając parametr określający rozszerzenie pliku (np. true binarny, false tekstowo)
*/

// zapisz wszystkie elementy listy do pliku binarnego
void saveFileBin(Contact* head, const char* filename) {
    FILE* file = fopen(filename, "wb");
    if (file == NULL) {
        printf("Nie można otworzyć pliku.\n");
        return;
    }
    Contact* current = head;
    while (current != NULL) {
        fwrite(current, sizeof(Contact) - sizeof(Contact*), 1, file); // sizeof(Contact)-sizeof(Contact*) sprawia że nie jest zapisywany wskaźnik
        current = current->next;
    }
    fclose(file);
    puts("Zapisano kontakty do pliku binarnego");
}

// zapisz wszystkie elementy listy do pliku tekstowego
void saveFileTxt(Contact* head, const char* filename) {
    FILE* file = fopen(filename, "w");
    if (file == NULL) {
        printf("Nie można otworzyć pliku.\n");
        return;
    }
    Contact* current = head;
    while (current != NULL) {
        fprintf(file, "%d;%s;%s;%s;%s;%s;%s;%s;%s\n", current->id, current->firstname, current->lastname, current->phone, current->address.street, current->address.number, current->address.postal, current->address.city, current->address.country);
        current = current->next;
    }
    fclose(file);
    puts("Zapisano kontakty do pliku tekstowego");
}

// odczytaj wszystkie kontakty z pliku i zapisz na liście
void readFile(Contact** head) {
    // Try to open binary file first as it's more reliable for structured data
    FILE* file = fopen(contacts_filename_bin, "rb");
    if (file) {
        // Clear any existing contacts to avoid duplicates
        Contact* current = *head;
        while (current != NULL) {
            Contact* temp = current;
            current = current->next;
            free(temp);
        }
        *head = NULL;

        Contact temp;         // buffer
        Contact* tail = NULL; // last element

        // Read binary data
        while (fread(&temp, sizeof(Contact) - sizeof(Contact*), 1, file) == 1) {
            Contact* new_contact = (Contact*)malloc(sizeof(Contact));
            if (new_contact == NULL) {
                printf("Failed to allocate memory for contact\n");
                fclose(file);
                return;
            }

            // Copy data from temp and set next to NULL
            memcpy(new_contact, &temp, sizeof(Contact) - sizeof(Contact*));
            new_contact->next = NULL;

            if (tail != NULL) {
                tail->next = new_contact;
            }
            else {
                *head = new_contact;
            }

            tail = new_contact;
        }
        fclose(file);
        printf("Successfully read contacts from binary file\n");
        return;
    }

    // If binary file not found, try text file as fallback
    file = fopen(contacts_filename_txt, "r");
    if (file == NULL) {
        printf("No contact files found. Starting with empty contact list.\n");
        return;
    }

    // Clear any existing contacts to avoid duplicates
    Contact* current = *head;
    while (current != NULL) {
        Contact* temp = current;
        current = current->next;
        free(temp);
    }
    *head = NULL;

    Contact* tail = NULL;
    char line[1024];

    // Read text file format: id;firstname;lastname;phone;street;number;postal;city;country
    while (fgets(line, sizeof(line), file)) {
        // Remove newline character
        line[strcspn(line, "\n")] = '\0';

        Contact* new_contact = (Contact*)malloc(sizeof(Contact));
        if (!new_contact) {
            printf("Failed to allocate memory for contact\n");
            continue;
        }

        // Initialize next pointer
        new_contact->next = NULL;

        // Parse line using strtok
        char* token = strtok(line, ";");
        int field = 0;

        while (token != NULL && field < 9) {
            switch (field) {
            case 0:
                new_contact->id = atoi(token);
                break;
            case 1:
                strncpy(new_contact->firstname, token, CONTACT_FIRSTNAME_MAX_LEN - 1);
                new_contact->firstname[CONTACT_FIRSTNAME_MAX_LEN - 1] = '\0';
                break;
            case 2:
                strncpy(new_contact->lastname, token, CONTACT_LASTNAME_MAX_LEN - 1);
                new_contact->lastname[CONTACT_LASTNAME_MAX_LEN - 1] = '\0';
                break;
            case 3:
                strncpy(new_contact->phone, token, CONTACT_PHONE_MAX_LEN - 1);
                new_contact->phone[CONTACT_PHONE_MAX_LEN - 1] = '\0';
                break;
            case 4:
                strncpy(new_contact->address.street, token, ADDRESS_STREET_MAX_LEN - 1);
                new_contact->address.street[ADDRESS_STREET_MAX_LEN - 1] = '\0';
                break;
            case 5:
                strncpy(new_contact->address.number, token, ADDRESS_NUMBER_MAX_LEN - 1);
                new_contact->address.number[ADDRESS_NUMBER_MAX_LEN - 1] = '\0';
                break;
            case 6:
                strncpy(new_contact->address.postal, token, ADDRESS_POSTAL_MAX_LEN - 1);
                new_contact->address.postal[ADDRESS_POSTAL_MAX_LEN - 1] = '\0';
                break;
            case 7:
                strncpy(new_contact->address.city, token, ADDRESS_CITY_MAX_LEN - 1);
                new_contact->address.city[ADDRESS_CITY_MAX_LEN - 1] = '\0';
                break;
            case 8:
                strncpy(new_contact->address.country, token, ADDRESS_COUNTRY_MAX_LEN - 1);
                new_contact->address.country[ADDRESS_COUNTRY_MAX_LEN - 1] = '\0';
                break;
            }

            token = strtok(NULL, ";");
            field++;
        }

        // Add contact to the list if we read all fields
        if (field == 9) {
            if (tail != NULL) {
                tail->next = new_contact;
            }
            else {
                *head = new_contact;
            }
            tail = new_contact;
        }
        else {
            printf("Warning: Skipped incomplete contact record\n");
            free(new_contact);
        }
    }

    fclose(file);
    printf("Successfully read contacts from text file\n");
}


// zbieranie danych od użytkownika
void getContactDataFromUser(char* firstname, char* lastname, char* phone, Address* address) {
    printf("Podaj imię: ");
    readCharLine(firstname, MAX_LEN);

    printf("Podaj nazwisko: ");
    readCharLine(lastname, MAX_LEN);

    printf("Podaj numer telefonu: ");
    readCharLine(phone, MAX_LEN);

    printf("Podaj ulicę: ");
    readCharLine(address->street, MAX_LEN);

    printf("Podaj numer domu: ");
    readCharLine(address->number, MAX_LEN);

    printf("Podaj kod pocztowy: ");
    readCharLine(address->postal, MAX_LEN);

    printf("Podaj miasto: ");
    readCharLine(address->city, MAX_LEN);

    printf("Podaj kraj: ");
    readCharLine(address->country, MAX_LEN);
}