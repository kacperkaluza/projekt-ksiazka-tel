#include "contactType.h"

typedef enum {
    SORT_BY_ID,
    SORT_BY_FIRSTNAME,
    SORT_BY_LASTNAME,
    SORT_BY_PHONE,
    SORT_BY_ADDRESS,
    SORT_BY_CITY,
    SORT_BY_COUNTRY
} SortField;

typedef enum {
    SORT_ASCENDING,
    SORT_DESCENDING
} SortDirection;

Contact* sortContacts(Contact* head, SortField field, SortDirection direction);


int compareById(const void* a, const void* b);
int compareByFirstname(const void* a, const void* b);
int compareByLastname(const void* a, const void* b);
int compareByPhone(const void* a, const void* b);
int compareByAddress(const void* a, const void* b);
int compareByCity(const void* a, const void* b);
int compareByCountry(const void* a, const void* b);

Contact** linkedListToArray(Contact* head, int count);
Contact* arrayToLinkedList(Contact** array, int count);