#include "ContactType.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include <ctype.h>

// -----Funkcje do zarządzania książką telefoniczną-----
// dodaj nowy element do listy

Contact* addContact(Contact* head, int id, char* firstname, char* lastname, char* phone, Address address) {
    Contact* newContact = (Contact*)malloc(sizeof(Contact));

    if (!newContact) {
        fprintf(stderr, "Error: Memory allocation failed for new contact.\n");
        return head;
    }

    newContact->id = id;

    strncpy_s(newContact->firstname, CONTACT_FIRSTNAME_MAX_LEN, firstname, CONTACT_FIRSTNAME_MAX_LEN - 1);
    newContact->firstname[CONTACT_FIRSTNAME_MAX_LEN - 1] = '\0';
    
    strncpy_s(newContact->lastname, CONTACT_LASTNAME_MAX_LEN, lastname, CONTACT_LASTNAME_MAX_LEN - 1);
    newContact->lastname[CONTACT_LASTNAME_MAX_LEN - 1] = '\0';
    
    strncpy_s(newContact->phone, CONTACT_PHONE_MAX_LEN, phone, CONTACT_PHONE_MAX_LEN - 1);
    newContact->phone[CONTACT_PHONE_MAX_LEN - 1] = '\0';

    strncpy_s(newContact->address.street, ADDRESS_STREET_MAX_LEN, address.street, ADDRESS_STREET_MAX_LEN - 1);
    newContact->address.street[ADDRESS_STREET_MAX_LEN - 1] = '\0';
    
    strncpy_s(newContact->address.number, ADDRESS_NUMBER_MAX_LEN, address.number, ADDRESS_NUMBER_MAX_LEN - 1);
    newContact->address.number[ADDRESS_NUMBER_MAX_LEN - 1] = '\0';
    
    strncpy_s(newContact->address.postal, ADDRESS_POSTAL_MAX_LEN, address.postal, ADDRESS_POSTAL_MAX_LEN - 1);
    newContact->address.postal[ADDRESS_POSTAL_MAX_LEN - 1] = '\0';
    
    strncpy_s(newContact->address.city, ADDRESS_CITY_MAX_LEN, address.city, ADDRESS_CITY_MAX_LEN - 1);
    newContact->address.city[ADDRESS_CITY_MAX_LEN - 1] = '\0';
    
    strncpy_s(newContact->address.country, ADDRESS_COUNTRY_MAX_LEN, address.country, ADDRESS_COUNTRY_MAX_LEN - 1);
    newContact->address.country[ADDRESS_COUNTRY_MAX_LEN - 1] = '\0';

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

// edytuj element o określonym id
void editContact(Contact* head, int id, char* firstname, char* lastname, char* phone, Address address) {
    Contact* contact = searchContact(head, id);
    if (contact) {
        strncpy_s(contact->firstname, CONTACT_FIRSTNAME_MAX_LEN, firstname, CONTACT_FIRSTNAME_MAX_LEN - 1);
        contact->firstname[CONTACT_FIRSTNAME_MAX_LEN - 1] = '\0';
        
        strncpy_s(contact->lastname, CONTACT_LASTNAME_MAX_LEN, lastname, CONTACT_LASTNAME_MAX_LEN - 1);
        contact->lastname[CONTACT_LASTNAME_MAX_LEN - 1] = '\0';
        
        strncpy_s(contact->phone, CONTACT_PHONE_MAX_LEN, phone, CONTACT_PHONE_MAX_LEN - 1);
        contact->phone[CONTACT_PHONE_MAX_LEN - 1] = '\0';

        strncpy_s(contact->address.street, ADDRESS_STREET_MAX_LEN, address.street, ADDRESS_STREET_MAX_LEN - 1);
        contact->address.street[ADDRESS_STREET_MAX_LEN - 1] = '\0';
        
        strncpy_s(contact->address.number, ADDRESS_NUMBER_MAX_LEN, address.number, ADDRESS_NUMBER_MAX_LEN - 1);
        contact->address.number[ADDRESS_NUMBER_MAX_LEN - 1] = '\0';
        
        strncpy_s(contact->address.postal, ADDRESS_POSTAL_MAX_LEN, address.postal, ADDRESS_POSTAL_MAX_LEN - 1);
        contact->address.postal[ADDRESS_POSTAL_MAX_LEN - 1] = '\0';
        
        strncpy_s(contact->address.city, ADDRESS_CITY_MAX_LEN, address.city, ADDRESS_CITY_MAX_LEN - 1);
        contact->address.city[ADDRESS_CITY_MAX_LEN - 1] = '\0';
        
        strncpy_s(contact->address.country, ADDRESS_COUNTRY_MAX_LEN, address.country, ADDRESS_COUNTRY_MAX_LEN - 1);
        contact->address.country[ADDRESS_COUNTRY_MAX_LEN - 1] = '\0';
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
            current->address.country
        );

        current = current->next; // zmiana kontaktu na następny w liście
    }
}

// Function to count contacts in the list
int countContacts(Contact* head) {
    int count = 0;
    Contact* current = head;
    while (current != NULL) {
        count++;
        current = current->next;
    }
    return count;
}

// Function to free a contact list
void freeContactList(Contact* head) {
    Contact* current = head;
    Contact* next;
    
    while (current) {
        next = current->next;
        free(current);
        current = next;
    }
}

Contact* cloneContact(Contact* contact) {
    if (!contact) return NULL;
    
    Contact* clone = (Contact*)malloc(sizeof(Contact));
    if (!clone) return NULL;
    
    // Copy all fields
    clone->id = contact->id;
    strncpy_s(clone->firstname, CONTACT_FIRSTNAME_MAX_LEN, contact->firstname, CONTACT_FIRSTNAME_MAX_LEN - 1);
    clone->firstname[CONTACT_FIRSTNAME_MAX_LEN - 1] = '\0';
    strncpy_s(clone->lastname, CONTACT_LASTNAME_MAX_LEN, contact->lastname, CONTACT_LASTNAME_MAX_LEN - 1);
    clone->lastname[CONTACT_LASTNAME_MAX_LEN - 1] = '\0';
    strncpy_s(clone->phone, CONTACT_PHONE_MAX_LEN, contact->phone, CONTACT_PHONE_MAX_LEN - 1);
    clone->phone[CONTACT_PHONE_MAX_LEN - 1] = '\0';
    strncpy_s(clone->address.street, ADDRESS_STREET_MAX_LEN, contact->address.street, ADDRESS_STREET_MAX_LEN - 1);
    clone->address.street[ADDRESS_STREET_MAX_LEN - 1] = '\0';
    strncpy_s(clone->address.number, ADDRESS_NUMBER_MAX_LEN, contact->address.number, ADDRESS_NUMBER_MAX_LEN - 1);
    clone->address.number[ADDRESS_NUMBER_MAX_LEN - 1] = '\0';
    strncpy_s(clone->address.postal, ADDRESS_POSTAL_MAX_LEN, contact->address.postal, ADDRESS_POSTAL_MAX_LEN - 1);
    clone->address.postal[ADDRESS_POSTAL_MAX_LEN - 1] = '\0';
    strncpy_s(clone->address.city, ADDRESS_CITY_MAX_LEN, contact->address.city, ADDRESS_CITY_MAX_LEN - 1);
    clone->address.city[ADDRESS_CITY_MAX_LEN - 1] = '\0';
    strncpy_s(clone->address.country, ADDRESS_COUNTRY_MAX_LEN, contact->address.country, ADDRESS_COUNTRY_MAX_LEN - 1);
    clone->address.country[ADDRESS_COUNTRY_MAX_LEN - 1] = '\0';
    
    // Set next pointer to NULL initially
    clone->next = NULL;
    
    return clone;
}

// Function to deep copy an entire contact list
Contact* cloneContactList(Contact* head) {
    if (!head) return NULL;
    
    Contact* newHead = NULL;
    Contact* tail = NULL;
    Contact* current = head;
    
    while (current) {
        Contact* newContact = cloneContact(current);
        
        if (!newHead) {
            newHead = newContact;
            tail = newContact;
        } else {
            tail->next = newContact;
            tail = newContact;
        }
        
        current = current->next;
    }
    
    return newHead;
}



