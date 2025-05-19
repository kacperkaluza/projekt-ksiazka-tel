# Dokumentacja MainView.c

## Przegląd
Plik `MainView.c` implementuje główny widok aplikacji książki telefonicznej. Zawiera funkcje odpowiedzialne za tworzenie interfejsu użytkownika, wyświetlanie listy kontaktów, obsługę filtrowania, sortowania oraz operacji na kontaktach (dodawanie, edycja, usuwanie).

## Główne funkcje
1. Tworzenie i inicjalizacja głównego widoku
2. Obsługa pętli głównego widoku z interakcją użytkownika
3. Filtrowanie kontaktów według wprowadzonego tekstu
4. Sortowanie kontaktów według wybranego pola
5. Obsługa akcji związanych z kontaktami (dodawanie, edycja, usuwanie)

## Szczegóły implementacji

### Globalne zmienne
- `current_sort_field` - Przechowuje aktualnie wybrane pole sortowania (domyślnie ID)
- `current_sort_direction` - Przechowuje aktualny kierunek sortowania (rosnąco/malejąco)
- `current_search_text` - Przechowuje aktualny tekst wyszukiwania
- `contact_head` - Zewnętrzna zmienna przechowująca wskaźnik na listę kontaktów

### Funkcje główne

#### `void main_view_create(int width, int height, const char* title)`
Tworzy i inicjalizuje główny widok aplikacji.
- **Parametry**:
  - `width` - Szerokość okna w pikselach
  - `height` - Wysokość okna w pikselach
  - `title` - Tytuł okna aplikacji
- **Opis działania**:
  - Inicjalizuje czcionki i ikony
  - Wczytuje kontakty z pliku
  - Sortuje kontakty według domyślnych ustawień
  - Tworzy okno aplikacji
  - Rejestruje callback dla formularza kontaktu
  - Uruchamia główną pętlę widoku
  - Po zamknięciu zapisuje kontakty do plików i zwalnia zasoby

#### `void main_view_loop(Window* window)`
Główna pętla aplikacji obsługująca interakcje użytkownika i wyświetlanie interfejsu.
- **Parametry**:
  - `window` - Wskaźnik na strukturę okna
- **Opis działania**:
  - Tworzy i konfiguruje elementy interfejsu użytkownika (przyciski, lista rozwijana, pole wyszukiwania)
  - Obsługuje zdarzenia klawiatury i myszy
  - Obsługuje przewijanie listy kontaktów
  - Wyświetla kontakty w formie tabeli
  - Zarządza filtrowaniem i sortowaniem kontaktów
  - Zwalnia zasoby po zakończeniu działania

### Funkcje pomocnicze

#### `static bool contact_matches_search(Contact* contact, const char* search_text)`
Sprawdza, czy kontakt pasuje do wprowadzonego tekstu wyszukiwania.
- **Parametry**:
  - `contact` - Wskaźnik na strukturę kontaktu
  - `search_text` - Tekst wyszukiwania
- **Zwraca**: `true` jeśli kontakt zawiera szukany tekst, w przeciwnym wypadku `false`

#### `static void update_search_filter(TextInput* search_input)`
Aktualizuje filtr wyszukiwania na podstawie tekstu wprowadzonego przez użytkownika.
- **Parametry**:
  - `search_input` - Wskaźnik na pole wprowadzania tekstu

#### `static void dropdown_item_selected(int index, const char* value, void* user_data)`
Obsługuje wybór pola sortowania z listy rozwijanej.
- **Parametry**:
  - `index` - Indeks wybranego elementu
  - `value` - Tekst wybranego elementu
  - `user_data` - Dane użytkownika (wskaźnik na okno)

#### `static void sort_direction_button_click(void* user_data)`
Obsługuje zmianę kierunku sortowania po kliknięciu przycisku.
- **Parametry**:
  - `user_data` - Dane użytkownika (wskaźnik na przycisk sortowania)

### Obsługa akcji na kontaktach

#### `static void add_contact_button_click(void* user_data)`
Obsługuje dodawanie nowego kontaktu.
- **Parametry**:
  - `user_data` - Dane użytkownika (wskaźnik na okno)

#### `static void edit_contact_button_click(Contact* contact, void* user_data)`
Obsługuje edycję istniejącego kontaktu.
- **Parametry**:
  - `contact` - Wskaźnik na edytowany kontakt
  - `user_data` - Dane użytkownika (wskaźnik na okno)

#### `static void delete_contact_button_click(Contact* contact, void* user_data)`
Obsługuje usuwanie kontaktu.
- **Parametry**:
  - `contact` - Wskaźnik na usuwany kontakt
  - `user_data` - Dane użytkownika (wskaźnik na okno)

#### `static void handle_contact_submit(Contact* contact, void* user_data)`
Obsługuje zatwierdzenie formularza kontaktu (dodanie/edycja).
- **Parametry**:
  - `contact` - Wskaźnik na strukturę kontaktu z danymi z formularza
  - `user_data` - Dane użytkownika (wskaźnik na okno)

## Interakcje użytkownika
- **Wyszukiwanie kontaktów** - Filtrowanie listy w czasie rzeczywistym podczas wprowadzania tekstu
- **Sortowanie** - Możliwość sortowania według ID, imienia, nazwiska, telefonu, adresu, miasta lub kraju
- **Nawigacja** - Obsługa klawiszy strzałek, Page Up, Page Down, Home, End oraz kółka myszy
- **Operacje na kontaktach** - Dodawanie nowych kontaktów, edycja i usuwanie istniejących

## Zarządzanie zasobami
- Inicjalizacja i zwalnianie czcionek oraz ikon
- Wczytywanie listy kontaktów podczas uruchamiania
- Zapisywanie kontaktów do plików binarnych i tekstowych podczas zamykania
- Zarządzanie pamięcią dla filtrowanej listy kontaktów