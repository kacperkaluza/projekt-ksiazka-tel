#pragma once

#define MAX_LEN 128

typedef struct Address {
    char street[MAX_LEN];
    char number[MAX_LEN];
    char postal[MAX_LEN];
    char city[MAX_LEN];
    char country[MAX_LEN]; // Added country field
} Address;

typedef struct Contact {
    int id;
    char firstname[MAX_LEN];
    char lastname[MAX_LEN];
    char phone[MAX_LEN];
    struct Address address;
    struct Contact* next;
} Contact;