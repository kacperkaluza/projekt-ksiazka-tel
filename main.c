#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "utils/utils.h"
#include "utils/contactType.h"
#include "utils/filename.h"
#include "utils/contact.h"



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

        switch (choice) {
        case 1:
            getContactDataFromUser(input_firstname, input_lastname, input_phone, &input_address);
            list = addContact(list, getIDfromFile(contacts_id_filename_bin), input_firstname, input_lastname, input_phone, input_address);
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
