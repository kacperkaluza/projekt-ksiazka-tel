# Dokumentacja ContactFormView.c

## Przegląd
Plik `ContactFormView.c` implementuje formularz do dodawania i edycji kontaktów w aplikacji książki telefonicznej. Zawiera funkcje odpowiedzialne za tworzenie interfejsu formularza, obsługę pól wprowadzania danych, walidację wprowadzonych informacji oraz zapisywanie i anulowanie operacji.

## Główne funkcje
1. Tworzenie i wyświetlanie formularza kontaktu
2. Obsługa wprowadzania danych przez użytkownika
3. Walidacja danych formularza
4. Przekazywanie danych do głównego widoku aplikacji
5. Zamykanie formularza po zapisaniu lub anulowaniu

## Szczegóły implementacji

### Globalne zmienne
- `s_submit_callback` - Przechowuje wskaźnik na funkcję zwrotną wywoływaną po zatwierdzeniu formularza
- `s_user_data` - Przechowuje dane użytkownika przekazywane do funkcji zwrotnej

### Struktura formularza
Formularz kontaktu jest reprezentowany przez strukturę `ContactForm`, która zawiera:
- Wskaźniki na okna (główne i rodzica)
- Przyciski (zapisz i anuluj)
- Pola wprowadzania danych dla wszystkich informacji kontaktu
- Indeks aktualnie aktywnego pola
- Wskaźnik na edytowany kontakt (lub NULL dla nowego kontaktu)
- Tablicę wszystkich pól formularza dla łatwej iteracji

### Funkcje główne

#### `void contact_form_view_create(Window* parent_window, Contact* contact_to_edit)`
Tworzy i wyświetla formularz kontaktu.
- **Parametry**:
  - `parent_window` - Wskaźnik na okno rodzica
  - `contact_to_edit` - Wskaźnik na kontakt do edycji (NULL dla nowego kontaktu)
- **Opis działania**:
  - Tworzy nowe okno dla formularza
  - Inicjalizuje wszystkie pola wprowadzania danych
  - Wypełnia pola danymi jeśli edytowany jest istniejący kontakt
  - Tworzy przyciski "Zapisz" i "Anuluj"
  - Uruchamia pętlę zdarzeń formularza
  - Zwalnia zasoby po zamknięciu formularza

#### `void contact_form_set_submit_callback(ContactFormSubmitCallback callback, void* user_data)`
Ustawia funkcję zwrotną wywoływaną po zatwierdzeniu formularza.
- **Parametry**:
  - `callback` - Wskaźnik na funkcję zwrotną
  - `user_data` - Dane użytkownika przekazywane do funkcji zwrotnej

### Funkcje pomocnicze

#### `static void save_button_clicked(void* user_data)`
Obsługuje kliknięcie przycisku "Zapisz".
- **Parametry**:
  - `user_data` - Dane użytkownika (struktura zawierająca formularz i flagę zamknięcia)
- **Opis działania**:
  - Waliduje wszystkie pola formularza
  - Jeśli dane są poprawne:
    - Tworzy nową strukturę kontaktu
    - Kopiuje dane z formularza do struktury kontaktu
    - Wywołuje funkcję zwrotną z nowymi danymi
    - Zamyka formularz
  - W przypadku błędu walidacji ustawia fokus na pierwszym nieprawidłowym polu

#### `static void cancel_button_clicked(void* user_data)`
Obsługuje kliknięcie przycisku "Anuluj".
- **Parametry**:
  - `user_data` - Dane użytkownika (struktura zawierająca formularz i flagę zamknięcia)
- **Opis działania**:
  - Zamyka formularz bez zapisywania zmian

## Pola formularza
Formularz zawiera następujące pola wprowadzania danych:
- **Dane podstawowe**:
  - Imię - z walidacją na dozwolone tylko litery
  - Nazwisko - z walidacją na dozwolone tylko litery
  - Telefon - z walidacją formatu numeru telefonu
- **Dane adresowe**:
  - Ulica
  - Numer budynku/mieszkania
  - Kod pocztowy
  - Miasto - z walidacją na dozwolone tylko litery
  - Kraj - z walidacją na dozwolone tylko litery

## Interakcje użytkownika
- **Nawigacja po polach** - Obsługa klawisza Tab do przełączania między polami
- **Walidacja danych** - Sprawdzanie poprawności danych podczas zapisywania
- **Operacje formularza** - Zapisanie lub anulowanie edycji kontaktu
- **Wprowadzanie tekstu** - Obsługa wprowadzania tekstu do pól formularza

## Zarządzanie zasobami
- Tworzenie i niszczenie okna formularza
- Tworzenie i niszczenie pól wprowadzania danych
- Tworzenie i niszczenie przycisków
- Zwalnianie pamięci po zamknięciu formularza