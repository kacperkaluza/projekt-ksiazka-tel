#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include "contactType.h"
#include "filename.h"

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
        fprintf(file, "%d;%s;%s;%s;%s;%s;%s;%s\n", current->id, current->firstname, current->lastname, current->phone, current->address.street, current->address.number, current->address.postal, current->address.city);
        current = current->next;
    }
    fclose(file);
    puts("Zapisano kontakty do pliku tekstowego");
}

// odczytaj wszystkie kontakty z pliku i zapisz na liście
void readFile(Contact** head, char* filename) {
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        printf("Nie można otworzyć pliku.\n");
        return;
    }

    Contact temp;         // bufor
    Contact* tail = NULL; // ostatni element

    while (fread(&temp, sizeof(Contact) - sizeof(Contact*), 1, file) == 1) {
        Contact* new_contact = (Contact*)malloc(sizeof(Contact));
        if (new_contact == NULL) {
            printf("Nie można przypisać pamięci");
            fclose(file);
            return;
        }

        // skopiuj dane z temp i ustaw next na NULL
        memcpy(new_contact, &temp, sizeof(Contact) - sizeof(Contact*));
        new_contact->next = NULL;

        if (tail != NULL) {
            tail->next = new_contact;
        } else {
            *head = new_contact;
        }

        tail = new_contact;
    }
    fclose(file);
    puts("Odczytano wszystkie kontakty z pliku binarnego");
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
}