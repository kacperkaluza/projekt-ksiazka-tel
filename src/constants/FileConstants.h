/**
 * @file FileConstants.h
 * @brief Deklaracje sta³ych nazw plików u¿ywanych w aplikacji
 */

	#pragma once

#ifndef FILECONSTANTS_H
#define FILECONSTANTS_H

/**
 * @brief Nazwa pliku binarnego przechowuj¹cego kontakty
 * 
 * Plik zawiera dane kontaktów zapisane w formacie binarnym,
 * co zapewnia szybki odczyt i zapis danych.
 */
extern const char* contacts_filename_bin;

/**
 * @brief Nazwa pliku tekstowego przechowuj¹cego kontakty
 * 
 * Plik zawiera dane kontaktów w formacie tekstowym (CSV),
 * s³u¿y jako kopia zapasowa i umo¿liwia ³atwe przegl¹danie danych.
 */
extern const char* contacts_filename_txt;

/**
 * @brief Nazwa pliku binarnego przechowuj¹cego ostatnie u¿yte ID
 * 
 * Plik przechowuje informacjê o ostatnim przydzielonym ID kontaktu,
 * co zapewnia unikalnoœæ identyfikatorów miêdzy uruchomieniami programu.
 */
extern const char* contacts_id_filename_bin;

#endif