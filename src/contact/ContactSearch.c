/**
 * @file ContactSearch.c
 * @brief Implementacja funkcji wyszukiwania kontaktów
 * 
 * Modu³ zawiera funkcje do wyszukiwania kontaktów wed³ug ró¿nych kryteriów,
 * z obs³ug¹ wielkoœci liter i wyszukiwaniem czêœciowym.
 */

#include "ContactSearch.h"
#include "ContactManager.h" 
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <ctype.h>
#include <stdio.h>

/**
 * @brief Sprawdza czy ³añcuch zawiera podci¹g (ignoruj¹c wielkoœæ liter)
 * 
 * @param str Przeszukiwany ³añcuch
 * @param substr Szukany podci¹g
 * @return true jeœli znaleziono podci¹g
 * @return false jeœli nie znaleziono lub któryœ z parametrów jest NULL
 */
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

/**
 * @brief Wyszukuje kontakty wed³ug wybranego pola i frazy
 * 
 * Funkcja tworzy now¹ listê kontaktów zawieraj¹c¹ kopie kontaktów
 * pasuj¹cych do kryteriów wyszukiwania. Wyszukiwanie ignoruje
 * wielkoœæ liter i obs³uguje czêœciowe dopasowania.
 * 
 * Dostêpne pola wyszukiwania:
 * - SEARCH_ALL_FIELDS: przeszukuje wszystkie pola
 * - SEARCH_BY_ID: tylko po ID
 * - SEARCH_BY_FIRSTNAME: tylko po imieniu
 * - SEARCH_BY_LASTNAME: tylko po nazwisku
 * - SEARCH_BY_PHONE: tylko po numerze telefonu
 * - SEARCH_BY_ADDRESS: po adresie (ulica + numer)
 * - SEARCH_BY_CITY: tylko po mieœcie
 * - SEARCH_BY_COUNTRY: tylko po kraju
 * 
 * @param head WskaŸnik na pocz¹tek listy kontaktów
 * @param query Fraza do wyszukania
 * @param field Pole, po którym ma byæ wykonane wyszukiwanie
 * @return Contact* Nowa lista zawieraj¹ca znalezione kontakty lub NULL
 */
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