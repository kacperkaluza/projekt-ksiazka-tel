#pragma once

// Previous implementation used MAX_LEN = 128 for all fields
// Let's define more appropriate field lengths

// Contact fields
#define CONTACT_FIRSTNAME_MAX_LEN 50
#define CONTACT_LASTNAME_MAX_LEN 50
#define CONTACT_PHONE_MAX_LEN 20

// Address fields
#define ADDRESS_STREET_MAX_LEN 100
#define ADDRESS_NUMBER_MAX_LEN 10
#define ADDRESS_POSTAL_MAX_LEN 10 
#define ADDRESS_CITY_MAX_LEN 50
#define ADDRESS_COUNTRY_MAX_LEN 50

// Backward compatibility - keep MAX_LEN for any legacy code
#define MAX_LEN 128

typedef struct Address {
    char street[ADDRESS_STREET_MAX_LEN];
    char number[ADDRESS_NUMBER_MAX_LEN];
    char postal[ADDRESS_POSTAL_MAX_LEN];
    char city[ADDRESS_CITY_MAX_LEN];
    char country[ADDRESS_COUNTRY_MAX_LEN];
} Address;

typedef struct Contact {
    int id;
    char firstname[CONTACT_FIRSTNAME_MAX_LEN];
    char lastname[CONTACT_LASTNAME_MAX_LEN];
    char phone[CONTACT_PHONE_MAX_LEN];
    struct Address address;
    struct Contact* next;
} Contact;