#pragma once  
#include "../contact/ContactType.h"

void readCharLine(char* buffer, int size);  
int getIDfromFile(const char* filename);  
void saveFileBin(Contact* head, const char* filename);  
void saveFileTxt(Contact* head, const char* filename);  
void readFile(Contact** head);
void getContactDataFromUser(char* firstname, char* lastname, char* phone, Address* address);