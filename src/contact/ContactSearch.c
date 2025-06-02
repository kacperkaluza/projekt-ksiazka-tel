#include "ContactSearch.h"
#include "ContactManager.h" 
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <ctype.h>
#include <stdio.h>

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
            sprintf_s(addressBuffer, sizeof(addressBuffer), "%s %s", current->address.street, current->address.number);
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
            }
            else {
                resultsTail->next = newContact;
                resultsTail = newContact;
            }
        }

        current = current->next;
    }

    return results;
}