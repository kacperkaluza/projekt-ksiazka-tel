#include "ContactSort.h"
#include "ContactManager.h"
#include <stdlib.h>
#include <string.h>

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

Contact** linkedListToArray(Contact* head, int count) {
    Contact** arr = (Contact**)malloc(count * sizeof(Contact*));
    
    // Check if memory allocation was successful
    if (arr == NULL) {
        // Handle memory allocation failure (e.g., return NULL or log an error)
        return NULL;
    }

    Contact* current = head;
    int i = 0;

    while (current != NULL && i < count) {
        arr[i++] = current;
        current = current->next;
    }

    return arr;
}

// Generic function to sort contacts by selected field and direction
Contact* sortContacts(Contact* head, SortField field, SortDirection direction) {
    if (!head || !head->next) return head; // List is empty or has only one element

    int count = countContacts(head);
    Contact** arr = linkedListToArray(head, count);

    // Check if linkedListToArray returned NULL
    if (arr == NULL) {
        // Handle the error (e.g., return the original list or log an error)
        return head;
    }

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