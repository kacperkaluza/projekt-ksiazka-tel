#include "contactType.h"
#include <stdbool.h>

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

Contact* searchContactsByField(Contact* head, const char* query, SearchField field);
static bool stringContains(const char* str, const char* substr);