/**
 * @file ContactType.h
 * @brief Definicje typów i sta³ych dla kontaktów
 *
 * Plik zawiera definicje struktur Contact i Address oraz
 * sta³e okreœlaj¹ce maksymalne d³ugoœci pól tekstowych.
 */

#pragma once

 // Maksymalne d³ugoœci pól kontaktu
 /**
  * @brief Maksymalna d³ugoœæ imienia (49 znaków + null)
  */
#define CONTACT_FIRSTNAME_MAX_LEN 50

  /**
   * @brief Maksymalna d³ugoœæ nazwiska (49 znaków + null)
   */
#define CONTACT_LASTNAME_MAX_LEN 50

   /**
    * @brief Maksymalna d³ugoœæ numeru telefonu (19 znaków + null)
    */
#define CONTACT_PHONE_MAX_LEN 20

    // Maksymalne d³ugoœci pól adresu
    /**
     * @brief Maksymalna d³ugoœæ nazwy ulicy (99 znaków + null)
     */
#define ADDRESS_STREET_MAX_LEN 100

     /**
      * @brief Maksymalna d³ugoœæ numeru budynku (9 znaków + null)
      */
#define ADDRESS_NUMBER_MAX_LEN 10

      /**
       * @brief Maksymalna d³ugoœæ kodu pocztowego (9 znaków + null)
       */
#define ADDRESS_POSTAL_MAX_LEN 10 

       /**
        * @brief Maksymalna d³ugoœæ nazwy miasta (49 znaków + null)
        */
#define ADDRESS_CITY_MAX_LEN 50

        /**
         * @brief Maksymalna d³ugoœæ nazwy kraju (49 znaków + null)
         */
#define ADDRESS_COUNTRY_MAX_LEN 50

         /**
          * @brief Sta³a dla kompatybilnoœci wstecznej
          */
#define MAX_LEN 128

          /**
           * @brief Struktura przechowuj¹ca dane adresowe
           */
typedef struct Address {
    char street[ADDRESS_STREET_MAX_LEN];    ///< Nazwa ulicy
    char number[ADDRESS_NUMBER_MAX_LEN];    ///< Numer budynku
    char postal[ADDRESS_POSTAL_MAX_LEN];    ///< Kod pocztowy
    char city[ADDRESS_CITY_MAX_LEN];        ///< Nazwa miasta
    char country[ADDRESS_COUNTRY_MAX_LEN];   ///< Nazwa kraju
} Address;

/**
 * @brief Struktura przechowuj¹ca dane kontaktu
 */
typedef struct Contact {
    int id;                                 ///< Unikalny identyfikator kontaktu
    char firstname[CONTACT_FIRSTNAME_MAX_LEN]; ///< Imiê
    char lastname[CONTACT_LASTNAME_MAX_LEN];   ///< Nazwisko
    char phone[CONTACT_PHONE_MAX_LEN];        ///< Numer telefonu
    struct Address address;                    ///< Dane adresowe
    struct Contact* next;                      ///< WskaŸnik na nastêpny element listy
} Contact;