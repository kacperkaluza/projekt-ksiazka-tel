#define _CRT_SECURE_NO_WARNINGS
#include "../../types/contactType.h"
#include <stdlib.h>
#include <string.h>

// -----Funkcje do zarządzania książką telefoniczną-----

// znajdywanie kontaktu po id
Contact* searchContact(Contact* head, int id) {
    Contact* current = head;
    while (current != NULL) {
        if (current->id == id) {
            return current;
        }
        current = current->next;
    }
    return NULL;
}

// dodaj nowy element do listy
Contact* addContact(Contact* head, int id, char* firstname, char* lastname, char* phone, Address address) {
    Contact* newContact = (Contact*)malloc(sizeof(Contact));

    newContact->id = id;

    strncpy(newContact->firstname, firstname, MAX_LEN);
    strncpy(newContact->lastname, lastname, MAX_LEN);
    strncpy(newContact->phone, phone, MAX_LEN);

    strncpy(newContact->address.street, address.street, MAX_LEN);
    strncpy(newContact->address.number, address.number, MAX_LEN);
    strncpy(newContact->address.postal, address.postal, MAX_LEN);
    strncpy(newContact->address.city, address.city, MAX_LEN);
    strncpy(newContact->address.country, address.country, MAX_LEN); // Add country

    newContact->next = head;
    return newContact;
}

// usuń element z listy o określonym id
void deleteContact(Contact** head, int id) {
    Contact* prev = NULL;
    Contact* current = *head;

    while (current != NULL) {
        if (current->id == id) {
            if (prev == NULL) {
                *head = current->next; // jeżeli nie ma poprzedniego to pierwszym elementem staje się następny
            }
            else {
                prev->next = current->next;
            }
            free(current);
            printf("Kontakt o ID %d został usunięty.\n", id);
            return;
        }
        prev = current; // poprzednim elementem staje sie obecny
        current = current->next; // obecnym elementem staje sie nastepny
    }
    printf("Kontakt o ID %d nie zostal znaleziony.\n", id);
}

// edytuj element o określonym id
void editContact(Contact* head, int id, char* firstname, char* lastname, char* phone, Address address) {
    Contact* contact = searchContact(head, id);
    if (contact) {

        strncpy(contact->firstname, firstname, MAX_LEN);
        strncpy(contact->lastname, lastname, MAX_LEN);
        strncpy(contact->phone, phone, MAX_LEN);

        strncpy(contact->address.street, address.street, MAX_LEN);
        strncpy(contact->address.number, address.number, MAX_LEN);
        strncpy(contact->address.postal, address.postal, MAX_LEN);
        strncpy(contact->address.city, address.city, MAX_LEN);
        strncpy(contact->address.country, address.country, MAX_LEN); // Add country

    }
    else {
        printf("Kontakt o ID %d nie został znaleziony.\n", id);
    }
}

// pokaż wszystkie elementy na liście
void showContacts(Contact* head) {
    if (!head) {
        printf("Brak kontaktow w ksiazce.\n");
        return;
    }

    Contact* current = head;
    while (current != NULL) {
        // id: {id}
        // {imie} {nazwisko}
        // {numer telefonu}
        // ul. {ulica} {numer domu}
        // {kod pocztowy} {miasto}
        // {kraj}

        printf("\nid: %d\n %s %s\n %s\n ul. %s %s\n %s %s\n %s\n",
            current->id,
            current->firstname,
            current->lastname,
            current->phone,
            current->address.street,
            current->address.number,
            current->address.postal,
            current->address.city,
            current->address.country // Show country
        );

        current = current->next; // zmiana kontaktu na następny w liście
    }
}
