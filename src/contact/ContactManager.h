#pragma once

// Add this before any includes
#define _CRT_SECURE_NO_WARNINGS

#include "contactType.h"

Contact* addContact(Contact* head, int id, char* firstname, char* lastname, char* phone, Address address);
void deleteContact(Contact** head, int id);
void editContact(Contact* head, int id, char* firstname, char* lastname, char* phone, Address address);
Contact* searchContact(Contact* head, int id);
void showContacts(Contact* head);
int countContacts(Contact* head);

Contact* cloneContact(Contact* contact);
void freeContactList(Contact* head);
Contact* cloneContactList(Contact* head);