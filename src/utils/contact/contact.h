#pragma once
#include "../../types/contactType.h" // Ensure the correct relative path to contactType.h

Contact* searchContact(Contact* head, int id);
Contact* addContact(Contact* head, int id, char* firstname, char* lastname, char* phone, Address address);
void deleteContact(Contact** head, int id);
void editContact(Contact* head, int id, char* firstname, char* lastname, char* phone, Address address);
void showContacts(Contact* head);
Contact* searchContact(Contact* head, int id);