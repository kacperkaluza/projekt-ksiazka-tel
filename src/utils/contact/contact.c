#define _CRT_SECURE_NO_WARNINGS
#include "../../types/contactType.h"
#include "contact.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include <ctype.h>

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

    strncpy(newContact->firstname, firstname, CONTACT_FIRSTNAME_MAX_LEN - 1);
    newContact->firstname[CONTACT_FIRSTNAME_MAX_LEN - 1] = '\0';
    
    strncpy(newContact->lastname, lastname, CONTACT_LASTNAME_MAX_LEN - 1);
    newContact->lastname[CONTACT_LASTNAME_MAX_LEN - 1] = '\0';
    
    strncpy(newContact->phone, phone, CONTACT_PHONE_MAX_LEN - 1);
    newContact->phone[CONTACT_PHONE_MAX_LEN - 1] = '\0';

    strncpy(newContact->address.street, address.street, ADDRESS_STREET_MAX_LEN - 1);
    newContact->address.street[ADDRESS_STREET_MAX_LEN - 1] = '\0';
    
    strncpy(newContact->address.number, address.number, ADDRESS_NUMBER_MAX_LEN - 1);
    newContact->address.number[ADDRESS_NUMBER_MAX_LEN - 1] = '\0';
    
    strncpy(newContact->address.postal, address.postal, ADDRESS_POSTAL_MAX_LEN - 1);
    newContact->address.postal[ADDRESS_POSTAL_MAX_LEN - 1] = '\0';
    
    strncpy(newContact->address.city, address.city, ADDRESS_CITY_MAX_LEN - 1);
    newContact->address.city[ADDRESS_CITY_MAX_LEN - 1] = '\0';
    
    strncpy(newContact->address.country, address.country, ADDRESS_COUNTRY_MAX_LEN - 1);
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

// edytuj element o określonym id
void editContact(Contact* head, int id, char* firstname, char* lastname, char* phone, Address address) {
    Contact* contact = searchContact(head, id);
    if (contact) {
        strncpy(contact->firstname, firstname, CONTACT_FIRSTNAME_MAX_LEN - 1);
        contact->firstname[CONTACT_FIRSTNAME_MAX_LEN - 1] = '\0';
        
        strncpy(contact->lastname, lastname, CONTACT_LASTNAME_MAX_LEN - 1);
        contact->lastname[CONTACT_LASTNAME_MAX_LEN - 1] = '\0';
        
        strncpy(contact->phone, phone, CONTACT_PHONE_MAX_LEN - 1);
        contact->phone[CONTACT_PHONE_MAX_LEN - 1] = '\0';

        strncpy(contact->address.street, address.street, ADDRESS_STREET_MAX_LEN - 1);
        contact->address.street[ADDRESS_STREET_MAX_LEN - 1] = '\0';
        
        strncpy(contact->address.number, address.number, ADDRESS_NUMBER_MAX_LEN - 1);
        contact->address.number[ADDRESS_NUMBER_MAX_LEN - 1] = '\0';
        
        strncpy(contact->address.postal, address.postal, ADDRESS_POSTAL_MAX_LEN - 1);
        contact->address.postal[ADDRESS_POSTAL_MAX_LEN - 1] = '\0';
        
        strncpy(contact->address.city, address.city, ADDRESS_CITY_MAX_LEN - 1);
        contact->address.city[ADDRESS_CITY_MAX_LEN - 1] = '\0';
        
        strncpy(contact->address.country, address.country, ADDRESS_COUNTRY_MAX_LEN - 1);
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

// Function to convert linked list to array for easier sorting
Contact** linkedListToArray(Contact* head, int count) {
    Contact** arr = (Contact**)malloc(count * sizeof(Contact*));
    Contact* current = head;
    int i = 0;
    
    while (current != NULL && i < count) {
        arr[i++] = current;
        current = current->next;
    }
    
    return arr;
}

// Function to convert array back to linked list
Contact* arrayToLinkedList(Contact** arr, int count) {
    if (count == 0) return NULL;
    
    int i;
    for (i = 0; i < count - 1; i++) {
        arr[i]->next = arr[i + 1];
    }
    arr[count - 1]->next = NULL;
    
    return arr[0]; // Return head of the new list
}

// Comparison functions for different fields
int compareById(const void* a, const void* b) {
    Contact* contactA = *(Contact**)a;
    Contact* contactB = *(Contact**)b;
    return contactA->id - contactB->id;
}

int compareByFirstname(const void* a, const void* b) {
    Contact* contactA = *(Contact**)a;
    Contact* contactB = *(Contact**)b;
    return strcmp(contactA->firstname, contactB->firstname);
}

int compareByLastname(const void* a, const void* b) {
    Contact* contactA = *(Contact**)a;
    Contact* contactB = *(Contact**)b;
    return strcmp(contactA->lastname, contactB->lastname);
}

int compareByPhone(const void* a, const void* b) {
    Contact* contactA = *(Contact**)a;
    Contact* contactB = *(Contact**)b;
    return strcmp(contactA->phone, contactB->phone);
}

int compareByAddress(const void* a, const void* b) {
    Contact* contactA = *(Contact**)a;
    Contact* contactB = *(Contact**)b;
    // Compare by street
    int cmp = strcmp(contactA->address.street, contactB->address.street);
    if (cmp != 0) return cmp;
    // If streets are the same, compare by number
    return strcmp(contactA->address.number, contactB->address.number);
}

int compareByCity(const void* a, const void* b) {
    Contact* contactA = *(Contact**)a;
    Contact* contactB = *(Contact**)b;
    return strcmp(contactA->address.city, contactB->address.city);
}

int compareByCountry(const void* a, const void* b) {
    Contact* contactA = *(Contact**)a;
    Contact* contactB = *(Contact**)b;
    return strcmp(contactA->address.country, contactB->address.country);
}

// Generic function to sort contacts by selected field and direction
Contact* sortContacts(Contact* head, SortField field, SortDirection direction) {
    if (!head || !head->next) return head; // List is empty or has only one element
    
    int count = countContacts(head);
    Contact** arr = linkedListToArray(head, count);
    
    // Select comparison function based on the sort field
    int (*comparisonFunc)(const void*, const void*);
    
    switch (field) {
        case SORT_BY_ID:
            comparisonFunc = compareById;
            break;
        case SORT_BY_FIRSTNAME:
            comparisonFunc = compareByFirstname;
            break;
        case SORT_BY_LASTNAME:
            comparisonFunc = compareByLastname;
            break;
        case SORT_BY_PHONE:
            comparisonFunc = compareByPhone;
            break;
        case SORT_BY_ADDRESS:
            comparisonFunc = compareByAddress;
            break;
        case SORT_BY_CITY:
            comparisonFunc = compareByCity;
            break;
        case SORT_BY_COUNTRY:
            comparisonFunc = compareByCountry;
            break;
        default:
            comparisonFunc = compareById;
            break;
    }
    
    // Sort the array using qsort and the selected comparison function
    qsort(arr, count, sizeof(Contact*), comparisonFunc);
    
    // If descending order is requested, reverse the array
    if (direction == SORT_DESCENDING) {
        int i, j;
        for (i = 0, j = count - 1; i < j; i++, j--) {
            Contact* temp = arr[i];
            arr[i] = arr[j];
            arr[j] = temp;
        }
    }
    
    // Convert back to linked list
    Contact* sorted_head = arrayToLinkedList(arr, count);
    
    // Free the array (not the contacts)
    free(arr);
    
    return sorted_head;
}

// Function to check if a string contains a substring (case-insensitive)
static bool stringContains(const char* str, const char* substr) {
    if (!str || !substr) return false;
    
    char* lowerStr = _strdup(str);
    char* lowerSubstr = _strdup(substr);
    
    // Convert both strings to lowercase
    for (int i = 0; lowerStr[i]; i++) {
        lowerStr[i] = tolower(lowerStr[i]);
    }
    
    for (int i = 0; lowerSubstr[i]; i++) {
        lowerSubstr[i] = tolower(lowerSubstr[i]);
    }
    
    bool result = strstr(lowerStr, lowerSubstr) != NULL;
    
    free(lowerStr);
    free(lowerSubstr);
    
    return result;
}

// Function to make a deep copy of a contact
static Contact* cloneContact(Contact* contact) {
    if (!contact) return NULL;
    
    Contact* clone = (Contact*)malloc(sizeof(Contact));
    if (!clone) return NULL;
    
    // Copy all fields
    clone->id = contact->id;
    strcpy(clone->firstname, contact->firstname);
    strcpy(clone->lastname, contact->lastname);
    strcpy(clone->phone, contact->phone);
    strcpy(clone->address.street, contact->address.street);
    strcpy(clone->address.number, contact->address.number);
    strcpy(clone->address.postal, contact->address.postal);
    strcpy(clone->address.city, contact->address.city);
    strcpy(clone->address.country, contact->address.country);
    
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

// Search contacts by field and query
Contact* searchContactsByField(Contact* head, const char* query, SearchField field) {
    if (!head || !query || query[0] == '\0') {
        return cloneContactList(head); // Return copy of the whole list if query is empty
    }
    
    Contact* results = NULL;
    Contact* resultsTail = NULL;
    Contact* current = head;
    
    // Convert query to int for ID search
    int queryId = -1;
    if (field == SEARCH_BY_ID) {
        queryId = atoi(query);
    }
    
    char addressBuffer[256];
    
    while (current) {
        bool match = false;
        
        switch (field) {
            case SEARCH_ALL_FIELDS:
                // Check all fields
                if (queryId > 0 && current->id == queryId) {
                    match = true;
                }
                else if (stringContains(current->firstname, query) || 
                         stringContains(current->lastname, query) ||
                         stringContains(current->phone, query) ||
                         stringContains(current->address.street, query) ||
                         stringContains(current->address.number, query) ||
                         stringContains(current->address.city, query) ||
                         stringContains(current->address.country, query)) {
                    match = true;
                }
                break;
                
            case SEARCH_BY_ID:
                if (queryId > 0 && current->id == queryId) {
                    match = true;
                }
                break;
                
            case SEARCH_BY_FIRSTNAME:
                if (stringContains(current->firstname, query)) {
                    match = true;
                }
                break;
                
            case SEARCH_BY_LASTNAME:
                if (stringContains(current->lastname, query)) {
                    match = true;
                }
                break;
                
            case SEARCH_BY_PHONE:
                if (stringContains(current->phone, query)) {
                    match = true;
                }
                break;
                
            case SEARCH_BY_ADDRESS:
                // Combine street and number for address search
                sprintf(addressBuffer, "%s %s", current->address.street, current->address.number);
                if (stringContains(addressBuffer, query)) {
                    match = true;
                }
                break;
                
            case SEARCH_BY_CITY:
                if (stringContains(current->address.city, query)) {
                    match = true;
                }
                break;
                
            case SEARCH_BY_COUNTRY:
                if (stringContains(current->address.country, query)) {
                    match = true;
                }
                break;
        }
        
        if (match) {
            // Create a copy of the matching contact
            Contact* newContact = cloneContact(current);
            
            if (!results) {
                results = newContact;
                resultsTail = newContact;
            } else {
                resultsTail->next = newContact;
                resultsTail = newContact;
            }
        }
        
        current = current->next;
    }
    
    return results;
}
