#include <stdio.h>                                                                        //Nagłówki
#include <stdlib.h>
#include <string.h>

#define MAX_LEN 100

                                                                                        //id: unikalny identyfikator kontaktu,
                                                                                        //nazwisko, imie, adres, telefon: dane kontaktowe,
                                                                                        //next: wskaźnik do kolejnego kontaktu (wskazuje na następny element w liście)
// Struktura kontaktu
typedef struct Kontakt {
    int id;
    char nazwisko[MAX_LEN];
    char imie[MAX_LEN];
    char adres[MAX_LEN];
    char telefon[MAX_LEN];
    struct Kontakt *next;
} Kontakt;

// Funkcje do zarzadzania ksiazka telefoniczna
Kontakt* dodajKontakt(Kontakt* head, int id, const char* nazwisko, const char* imie, const char* adres, const char* telefon);
void usunKontakt(Kontakt** head, int id);
void edytujKontakt(Kontakt* head, int id);
void wyswietlKontakty(Kontakt* head);
Kontakt* szukajKontakt(Kontakt* head, int id);
void sortujKontakty(Kontakt** head, int (*porownaj)(Kontakt*, Kontakt*), int rosnaco);
int porownajPoID(Kontakt* a, Kontakt* b);
int porownajPoNazwisku(Kontakt* a, Kontakt* b);
int porownajPoImieniu(Kontakt* a, Kontakt* b);
int porownajPoTelefonie(Kontakt* a, Kontakt* b);
void zapiszDoPliku(Kontakt* head, const char* filename);
Kontakt* wczytajZPliku(const char* filename);

// Funkcje pomocnicze
void wczytajDane(char* buffer, int size);

int main() {
    Kontakt* lista = NULL;
    int opcja, id;
    char nazwisko[MAX_LEN], imie[MAX_LEN], adres[MAX_LEN], telefon[MAX_LEN];

    while (1) {4                                                                             //menu z opcjami
        printf("\nKsi¹¿ka telefoniczna\n");
        printf("1. Dodaj kontakt\n");
        printf("2. Usuñ kontakt\n");
        printf("3. Edytuj kontakt\n");
        printf("4. Wyœwietl kontakty\n");
        printf("5. Wyszukaj kontakt\n");
        printf("6. Sortuj kontakty\n");
        printf("7. Zapisz do pliku\n");
        printf("8. Wczytaj z pliku\n");
        printf("9. Wyjœcie\n");
        printf("Wybierz opcjê: ");
        scanf("%d", &opcja);
        getchar();  // Usuwamy znak nowej linii po scanf
                                                                                        //opcje od wyboru
        switch(opcja) {                                                                 //obsluguje wybor uzytkownika
            case 1:    //dodawanie kontaktow
                printf("Podaj ID kontaktu: ");
                scanf("%d", &id);
                getchar();                                                              //// Usuwamy znak nowej linii po scanf
                printf("Podaj nazwisko: ");
                wczytajDane(nazwisko, MAX_LEN);
                printf("Podaj imiê: ");
                wczytajDane(imie, MAX_LEN);
                printf("Podaj adres: ");
                wczytajDane(adres, MAX_LEN);
                printf("Podaj telefon: ");
                wczytajDane(telefon, MAX_LEN);
                lista = dodajKontakt(lista, id, nazwisko, imie, adres, telefon);
                break;
            case 2:     //usuwanie kontaktu
                printf("Podaj ID kontaktu do usuniêcia: ");
                scanf("%d", &id);
                usunKontakt(&lista, id);
                break;
            case 3:        //edycja
                printf("Podaj ID kontaktu do edytowania: ");
                scanf("%d", &id);
                edytujKontakt(lista, id);
                break;
            case 4:           //wyswietlanie
                wyswietlKontakty(lista);
                break;
            case 5:                 //wyszukiwanie
                printf("Podaj ID kontaktu do wyszukania: ");
                scanf("%d", &id);
                Kontakt* kontakt = szukajKontakt(lista, id);
                if (kontakt) {
                    printf("Kontakt znaleziony: %d %s %s %s %s\n", kontakt->id, kontakt->nazwisko, kontakt->imie, kontakt->adres, kontakt->telefon);
                } else {
                    printf("Kontakt o tym ID nie zosta³ znaleziony.\n");
                }
                break;
            case 6:                     //sortowanie
                printf("Sortowanie po (1) ID, (2) Nazwisku, (3) Imieniu, (4) Telefonie: ");
                int sortOp;
                scanf("%d", &sortOp);
                printf("Sortowanie rosnaco (1) czy malejaco (2): ");
                int sortOrder;
                scanf("%d", &sortOrder);
                if (sortOp == 1) {
                    sortujKontakty(&lista, porownajPoID, sortOrder == 1);
                } else if (sortOp == 2) {
                    sortujKontakty(&lista, porownajPoNazwisku, sortOrder == 1);
                } else if (sortOp == 3) {
                    sortujKontakty(&lista, porownajPoImieniu, sortOrder == 1);
                } else if (sortOp == 4) {
                    sortujKontakty(&lista, porownajPoTelefonie, sortOrder == 1);
                }
                break;
            case 7: //zapis
                zapiszDoPliku(lista, "kontakty.txt");
                break;
            case 8: //wczytanie
                lista = wczytajZPliku("kontakty.txt");
                break;
            case 9: //koniec
                printf("Koniec programu.\n");
                return 0;
            default:
                printf("Niepoprawna opcja.\n");
        }
    }
}

// Funkcje do zarzadzania ksiazka telefoniczna

Kontakt* dodajKontakt(Kontakt* head, int id, const char* nazwisko, const char* imie, const char* adres, const char* telefon) {   //Funkcja tworzy nowy kontakt, przypisuje mu dane i dodaje go na początek listy
    nowy->id = id;
    strncpy(nowy->nazwisko, nazwisko, MAX_LEN);
    strncpy(nowy->imie, imie, MAX_LEN);
    strncpy(nowy->adres, adres, MAX_LEN);
    strncpy(nowy->telefon, telefon, MAX_LEN);
    nowy->next = head;
    return nowy;
}

void usunKontakt(Kontakt** head, int id) {                                         //Funkcja przechodzi przez listę kontaktów i, jeśli znajdzie kontakt o podanym id, usuwa go z listy.
    Kontakt *prev = NULL, *current = *head;
    while (current != NULL) {
        if (current->id == id) {
            if (prev == NULL) {
                *head = current->next;
            } else {
                prev->next = current->next;
            }
            free(current);                                                        //Pamięć zajmowaną przez kontakt zwalnia free()
            printf("Kontakt o ID %d zosta³ usuniêty.\n", id);
            return;
        }
        prev = current;
        current = current->next;
    }
    printf("Kontakt o ID %d nie zosta³ znaleziony.\n", id);
}

void edytujKontakt(Kontakt* head, int id) {                 //funkcja edycji kontaktu
    Kontakt* kontakt = szukajKontakt(head, id);
    if (kontakt) {
        printf("Edytowanie kontaktu o ID %d\n", id);
        printf("Podaj nowe nazwisko: ");
        wczytajDane(kontakt->nazwisko, MAX_LEN);
        printf("Podaj nowe imiê: ");
        wczytajDane(kontakt->imie, MAX_LEN);
        printf("Podaj nowy adres: ");
        wczytajDane(kontakt->adres, MAX_LEN);
        printf("Podaj nowy telefon: ");
        wczytajDane(kontakt->telefon, MAX_LEN);
    } else {
        printf("Kontakt o ID %d nie zosta³ znaleziony.\n", id);
    }
}

void wyswietlKontakty(Kontakt* head) {
    if (!head) {
        printf("Brak kontaktów w ksi¹¿ce.\n");
        return;
    }
    Kontakt* current = head;
    while (current != NULL) {
        printf("ID: %d, Nazwisko: %s, Imiê: %s, Adres: %s, Telefon: %s\n",
            current->id, current->nazwisko, current->imie, current->adres, current->telefon);
        current = current->next;
    }
}

Kontakt* szukajKontakt(Kontakt* head, int id) {
    Kontakt* current = head;
    while (current != NULL) {
        if (current->id == id) {
            return current;
        }
        current = current->next;
    }
    return NULL;                          //Funkcja szuka kontaktu po id. Jeśli go znajdzie, zwraca wskaźnik na niego, w przeciwnym razie zwraca NULL.
}

void sortujKontakty(Kontakt** head, int (*porownaj)(Kontakt*, Kontakt*), int rosnaco) {
    if (!head || !*head) return;
    Kontakt *i, *j;
    for (i = *head; i != NULL; i = i->next) {
        for (j = i->next; j != NULL; j = j->next) {
            if ((rosnaco && porownaj(i, j) > 0) || (!rosnaco && porownaj(i, j) < 0)) {
                int tempId = i->id;
                char tempNazwisko[MAX_LEN], tempImie[MAX_LEN], tempAdres[MAX_LEN], tempTelefon[MAX_LEN];

                // Zamiana danych
                i->id = j->id;
                strncpy(i->nazwisko, j->nazwisko, MAX_LEN);                             //strncpy(), by skopiować tekst z jednej tablicy do drugiej.
                strncpy(i->imie, j->imie, MAX_LEN);
                strncpy(i->adres, j->adres, MAX_LEN);
                strncpy(i->telefon, j->telefon, MAX_LEN);

                j->id = tempId;
                strncpy(j->nazwisko, tempNazwisko, MAX_LEN);
                strncpy(j->imie, tempImie, MAX_LEN);
                strncpy(j->adres, tempAdres, MAX_LEN);
                strncpy(j->telefon, tempTelefon, MAX_LEN);
            }
        }
    }
}

int porownajPoID(Kontakt* a, Kontakt* b) {              //strcmp() porównuje dwa łańcuchy znaków
    return a->id - b->id;
}

int porownajPoNazwisku(Kontakt* a, Kontakt* b) {
    return strcmp(a->nazwisko, b->nazwisko);
}

int porownajPoImieniu(Kontakt* a, Kontakt* b) {
    return strcmp(a->imie, b->imie);
}

int porownajPoTelefonie(Kontakt* a, Kontakt* b) {
    return strcmp(a->telefon, b->telefon);
}

// Funkcja do zapisu kontaktów do pliku
void zapiszDoPliku(Kontakt* head, const char* filename) {
    FILE* file = fopen(filename, "w");
    if (file == NULL) {
        printf("Nie mozna otworzyc pliku.\n");
        return;
    }
    Kontakt* current = head;
    while (current != NULL) {
        fprintf(file, "%d;%s;%s;%s;%s\n", current->id, current->nazwisko, current->imie, current->adres, current->telefon);
        current = current->next;
    }
    fclose(file);
}

// Funkcja do wczytywania kontaktów z pliku
Kontakt* wczytajZPliku(const char* filename) {
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        printf("Nie mozna otworzyc pliku.\n");
        return NULL;
    }
    Kontakt* head = NULL;
    while (!feof(file)) {
        Kontakt* nowy = (Kontakt*)malloc(sizeof(Kontakt));
        if (fscanf(file, "%d;%99[^;];%99[^;];%99[^;];%99[^\n]\n",
                    &nowy->id, nowy->nazwisko, nowy->imie, nowy->adres, nowy->telefon) == 5) {
            nowy->next = head;
            head = nowy;
        } else {
            free(nowy);
            break;
        }
    }
    fclose(file);
    return head;
}

// Funkcja do wczytywania danych z klawiatury
void wczytajDane(char* buffer, int size) {
    fgets(buffer, size, stdin);
    buffer[strcspn(buffer, "\n")] = '\0'; // Usuwanie nowej linii
}
