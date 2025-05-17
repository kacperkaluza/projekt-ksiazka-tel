#pragma once  
#include "../types/contactType.h"

void readCharLine(char* buffer, int size);  
int getIDfromFile(const char* filename);  
void saveFileBin(Contact* head, const char* filename);  
void saveFileTxt(Contact* head, const char* filename);  
void readFile(Contact** head, const char* filename);
void getContactDataFromUser(char* firstname, char* lastname, char* phone, Address* address);