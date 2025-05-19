#pragma once

// Add this before any includes
#define _CRT_SECURE_NO_WARNINGS

#include "../../types/contactType.h" // Ensure the correct relative path to contactType.h

// Enum for sort field
typedef enum {
    SORT_BY_ID,
    SORT_BY_FIRSTNAME,
    SORT_BY_LASTNAME,
    SORT_BY_PHONE,
    SORT_BY_ADDRESS,
    SORT_BY_CITY,
    SORT_BY_COUNTRY
} SortField;

// Add enum for sort direction
typedef enum {
    SORT_ASCENDING,
    SORT_DESCENDING
} SortDirection;

// Add enum for search field
typedef enum {
    SEARCH_ALL_FIELDS,
    SEARCH_BY_ID,
    SEARCH_BY_FIRSTNAME,
    SEARCH_BY_LASTNAME,
    SEARCH_BY_PHONE,
    SEARCH_BY_ADDRESS,
    SEARCH_BY_CITY,
    SEARCH_BY_COUNTRY
} SearchField;

Contact* searchContact(Contact* head, int id);
Contact* addContact(Contact* head, int id, char* firstname, char* lastname, char* phone, Address address);
void deleteContact(Contact** head, int id);
void editContact(Contact* head, int id, char* firstname, char* lastname, char* phone, Address address);
void showContacts(Contact* head);
Contact* sortContacts(Contact* head, SortField field, SortDirection direction);

// New functions for searching
Contact* searchContactsByField(Contact* head, const char* query, SearchField field);
void freeContactList(Contact* head);
Contact* cloneContactList(Contact* head);