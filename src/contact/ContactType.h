#pragma once

#define CONTACT_FIRSTNAME_MAX_LEN 30
#define CONTACT_LASTNAME_MAX_LEN 30
#define CONTACT_PHONE_MAX_LEN 15 

#define ADDRESS_STREET_MAX_LEN 50
#define ADDRESS_NUMBER_MAX_LEN 5
#define ADDRESS_POSTAL_MAX_LEN 6
#define ADDRESS_CITY_MAX_LEN 30
#define ADDRESS_COUNTRY_MAX_LEN 30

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