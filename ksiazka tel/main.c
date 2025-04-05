#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LEN 30

const char contacts_filename_bin[] = "contacts.bin";
const char contacts_filename_txt[] = "contacts.txt";
const char contacts_id_filename[] = "contacts_id.bin";

typedef struct Address{
    char street[MAX_LEN];
    char number[MAX_LEN];
    char postal[MAX_LEN];
    char city[MAX_LEN];
} Address;


typedef struct Contact {
    int id;
    char firstname[MAX_LEN];
    char lastname[MAX_LEN];
    char phone[MAX_LEN];
    struct Address address;
    struct Contact *next;
} Contact;


// -----Funkcje pomocnicze-----

// Funkcja do wczytywania danych z klawiatury
void readCharLine(char* buffer, int size) {
    fgets(buffer, size, stdin);
    buffer[strcspn(buffer, "\n")] = '\0'; // Usuwanie nowej linii
}


// znajdywanie kontaktu po id
Contact* searchContact(Contact* head, int id) {
    Contact* current = head;
    while (current != NULL) {
        if (current->id == id) {
            return current;
        }
        current = current->next;
    }
    return NULL;
}


// zbieranie danych od użytkownika
void getContactDataFromUser(char* firstname, char* lastname, char* phone, Address *address){
    printf("Podaj imię: ");
    readCharLine(firstname, MAX_LEN);

    printf("Podaj nazwisko: ");
    readCharLine(lastname, MAX_LEN);

    printf("Podaj numer telefonu: ");
    readCharLine(phone, MAX_LEN);

    printf("Podaj ulicę: ");
    readCharLine(address->street, MAX_LEN);

    printf("Podaj numer domu: ");
    readCharLine(address->number, MAX_LEN);

    printf("Podaj kod pocztowy: ");
    readCharLine(address->postal, MAX_LEN);

    printf("Podaj miasto: ");
    readCharLine(address->street, MAX_LEN);
}


// zwraca unikalne id zapisane w pliku i zapisuje nowe id zwiększone o 1 do pliku
int getIDfromFile(const char* filename){
    FILE* file_id = fopen(contacts_id_filename, "rb");
    int id_value;

    if(file_id == NULL){
        // jeżeli plik nie istnieje utwórz go i zapisz 1 jako id (zwróci 0)
        file_id = fopen(contacts_id_filename, "wb");
        id_value = 1;
        fwrite(&id_value, sizeof(int), 1, file_id);
        fclose(file_id);
    }else{
        fread(&id_value, sizeof(int), 1, file_id);
        fclose(file_id);

        id_value++;
        file_id = fopen(contacts_id_filename, "wb");
        fwrite(&id_value, sizeof(int), 1, file_id);
        fclose(file_id);
    }
    return id_value-1; // -1 bo wartość id została zwiększona o 1 by być zapisana do pliku
}


// -----Funkcje do zarządzania książką telefoniczną-----


// dodaj nowy element do listy
Contact* addContact(Contact* head, int id, char* firstname, char* lastname, char* phone, Address address) {
    Contact* newContact = (Contact*)malloc(sizeof(Contact));

    newContact->id = id;

    strncpy(newContact->firstname, firstname, MAX_LEN);
    strncpy(newContact->lastname, lastname, MAX_LEN);
    strncpy(newContact->phone, phone, MAX_LEN);

    strncpy(newContact->address.street, address.street, MAX_LEN);
    strncpy(newContact->address.number, address.number, MAX_LEN);
    strncpy(newContact->address.postal, address.postal, MAX_LEN);
    strncpy(newContact->address.city, address.city, MAX_LEN);

    newContact->next = head;
    return newContact;
}


// usuń element z listy o określonym id
void deleteContact(Contact** head, int id) {
    Contact *prev = NULL;
    Contact *current = *head;

    while (current != NULL) {
        if (current->id == id) {
            if (prev == NULL) {
                *head = current->next; // jeżeli nie ma poprzedniego to pierwszym elementem staje się następny
            } else {
                prev->next = current->next;
            }
            free(current);
            printf("Kontakt o ID %d został usunięty.\n", id);
            return;
        }
        prev = current; // poprzednim elementem staje sie obecny
        current = current->next; // obecnym elementem staje sie nastepny
    }
    printf("Kontakt o ID %d nie zostal znaleziony.\n", id);
}


// edytuj element o określonym id
void editContact(Contact* head, int id, char* firstname, char* lastname, char* phone, Address address) {
    Contact* contact = searchContact(head, id);
    if (contact) {

        strncpy(contact->firstname, firstname, MAX_LEN);
        strncpy(contact->lastname, lastname, MAX_LEN);
        strncpy(contact->phone, phone, MAX_LEN);

        strncpy(contact->address.street, address.street, MAX_LEN);
        strncpy(contact->address.number, address.number, MAX_LEN);
        strncpy(contact->address.postal, address.postal, MAX_LEN);
        strncpy(contact->address.city, address.city, MAX_LEN);

    } else {
        printf("Kontakt o ID %d nie został znaleziony.\n", id);
    }
}


// pokaż wszystkie elementy na liście
void showContacts(Contact* head) {
    if (!head) {
        printf("Brak kontaktow w ksiazce.\n");
        return;
    }

    Contact* current = head;
    while (current != NULL) {
        // id: {id}
        // {imie} {nazwisko}
        // {numer telefonu}
        // ul. {ulica} {numer domu}
        // {kod pocztowy} {miasto}

        printf("\nid: %d\n %s %s\n %s\n ul. %s %s\n %s %s\n",
            current->id,
            current->firstname,
            current->lastname,
            current->phone,
            current->address.street,
            current->address.number,
            current->address.postal,
            current->address.city
        );

        current = current->next; // zmiana kontaktu na następny w liście
    }
}


/*
funkcje do zapisu można teoretycznie połączyć w jedną kosztem czytelności kodu
dodając parametr określający rozszerzenie pliku (np. true binarny, false tekstowo)
*/

// zapisz wszystkie elementy listy do pliku binarnego
void saveFileBin(Contact* head, const char* filename) {
    FILE* file = fopen(filename, "wb");
    if (file == NULL) {
        printf("Nie można otworzyć pliku.\n");
        return;
    }
    Contact* current = head;
    while (current != NULL) {
        fwrite(current, sizeof(Contact)-sizeof(Contact*), 1, file); // sizeof(Contact)-sizeof(Contact*) sprawia że nie jest zapisywany wskaźnik
        current = current->next;
    }
    fclose(file);
    puts("Zapisano kontakty do pliku binarnego");
}


// zapisz wszystkie elementy listy do pliku tekstowego
void saveFileTxt(Contact* head, const char* filename) {
    FILE* file = fopen(filename, "w");
    if (file == NULL) {
        printf("Nie można otworzyć pliku.\n");
        return;
    }
    Contact* current = head;
    while (current != NULL) {
        fprintf(file, "%d;%s;%s;%s;%s;%s;%s;%s\n", current->id, current->firstname, current->lastname, current->phone, current->address.street, current->address.number, current->address.postal, current->address.city);
        current = current->next;
    }
    fclose(file);
    puts("Zapisano kontakty do pliku tekstowego");
}


// odczytaj wszystkie kontakty z pliku i zapisz na liście
void readFile(Contact** head, char* filename) {
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        printf("Nie można otworzyć pliku.\n");
        return;
    }

    Contact temp;         // bufor
    Contact* tail = NULL; // ostatni element

    while (fread(&temp, sizeof(Contact)-sizeof(Contact*), 1, file) == 1) {
        Contact* new_contact = malloc(sizeof(Contact));
        if (new_contact == NULL) {
            printf("Nie można przypisać pamięci");
            fclose(file);
            return;
        }

        // skopiuj dane z temp i ustaw next na NULL
        memcpy(new_contact, &temp, sizeof(Contact) - sizeof(Contact*));
        new_contact->next = NULL;

        // jeżeli lista jest pusta przypisz nowy kontakt
        if (*head == NULL) {
            *head = new_contact;
        } else {
            // jeżeli lista nie jest pusta dodaj nowy element na koniec
            tail->next = new_contact;
        }

        // zaktualizuj wskaźnik ostatniego elementu 
        tail = new_contact;
    }
    fclose(file);
    puts("Odczytano wszystkie kontakty z pliku binarnego");
}

/*
void sortContacts(Contact** head, int (*porownaj)(Contact*, Contact*), int rosnaco) {
    if (!head || !*head) return;
    Contact *i, *j;
    for (i = *head; i != NULL; i = i->next) {
        for (j = i->next; j != NULL; j = j->next) {
            if ((rosnaco && porownaj(i, j) > 0) || (!rosnaco && porownaj(i, j) < 0)) {
                int tempId = i->id;
                char tempNazwisko[MAX_LEN], tempImie[MAX_LEN], tempAdres[MAX_LEN], tempTelefon[MAX_LEN];

                // Zamiana danych
                i->id = j->id;
                strncpy(i->lastname, j->lastname, MAX_LEN);
                strncpy(i->firstname, j->firstname, MAX_LEN);
                strncpy(i->adres, j->adres, MAX_LEN);
                strncpy(i->telefon, j->telefon, MAX_LEN);

                j->id = tempId;
                strncpy(j->lastname, tempNazwisko, MAX_LEN);
                strncpy(j->firstname, tempImie, MAX_LEN);
                strncpy(j->adres, tempAdres, MAX_LEN);
                strncpy(j->telefon, tempTelefon, MAX_LEN);
            }
        }
    }
}
*/


int main() {
    Contact* list = NULL;
    int choice;

    // bufory
    // -----
    int input_id;
    char input_firstname[MAX_LEN];
    char input_lastname[MAX_LEN];
    char input_phone[MAX_LEN];
    struct Address input_address;
    // -----

    while (1) {
        printf("\nKsiazka telefoniczna\n");
        printf("1. Dodaj kontakt\n");
        printf("2. Usun kontakt\n");
        printf("3. Edytuj kontakt\n");
        printf("4. Wyswietl kontakty\n");
        printf("todo: 5. Wyszukaj kontakt\n");
        printf("todo: 6. Sortuj kontakty\n");
        printf("7. Zapisz do pliku binarnego\n");
        printf("8. Zapisz do pliku tekstowego\n");
        printf("9. Wczytaj z pliku\n");
        printf("0. Wyjscie\n");
        printf("Wybierz opcje: ");
        scanf("%d", &choice);
        getchar();  // usunięcie znaku nowej linii po scanf

        switch(choice) {
            case 1:
                getContactDataFromUser(input_firstname, input_lastname, input_phone, &input_address);
                list = addContact(list, getIDfromFile(contacts_id_filename), input_firstname, input_lastname, input_phone, input_address);
                break;
            case 2:
                printf("Podaj ID kontaktu do usuniecia: ");
                scanf("%d", &input_id);
                getchar(); // usunięcie znaku nowej linii po scanf
                deleteContact(&list, input_id);
                break;
            case 3:
                printf("Podaj ID kontaktu do edytowania: ");
                scanf("%d", &input_id);
                getchar(); // usunięcie znaku nowej linii po scanf
                getContactDataFromUser(input_firstname, input_lastname, input_phone, &input_address);
                editContact(list, input_id, input_firstname, input_lastname, input_phone, input_address);
                break;
            case 4:
                showContacts(list);
                break;
                /*
            case 5:
                printf("Podaj ID kontaktu do wyszukania: ");
                scanf("%d", &id);
                Contact* kontakt = searchContact(lista, id);
                if (kontakt) {
                    printf("Kontakt znaleziony: %d %s %s %s %s\n", kontakt->id, kontakt->lastname, kontakt->firstname, kontakt->adres, kontakt->telefon);
                } else {
                    printf("Kontakt o tym ID nie zosta� znaleziony.\n");
                }
                break;
            case 6:
                printf("Sortowa� po (1) ID, (2) Nazwisku, (3) Imieniu, (4) Telefonie: ");
                int sortOp;
                scanf("%d", &sortOp);
                printf("Sortowa� rosn�co (1) czy malej�co (2): ");
                int sortOrder;
                scanf("%d", &sortOrder);
                if (sortOp == 1) {
                    sortContacts(&lista, compareID, sortOrder == 1);
                } else if (sortOp == 2) {
                    sortContacts(&lista, compareLastname, sortOrder == 1);
                } else if (sortOp == 3) {
                    sortContacts(&lista, compareFirstname, sortOrder == 1);
                } else if (sortOp == 4) {
                    sortContacts(&lista, comparePhone, sortOrder == 1);
                }
                break;
                */
            case 7:
                saveFileBin(list, contacts_filename_bin);
                break;
            case 8:
                saveFileTxt(list, contacts_filename_txt);
                break;
            case 9:
                readFile(&list, contacts_filename_bin);
                break;
            case 0:
                printf("Koniec programu.\n");
                return 0;
            default:
                printf("Niepoprawna opcja.\n");
        }
    }
}

