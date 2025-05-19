#define _CRT_SECURE_NO_WARNINGS

#include <allegro5/allegro.h>
#include <allegro5/allegro_primitives.h>
#include <allegro5/allegro_font.h>
#include <allegro5/allegro_ttf.h>
#include <allegro5/allegro_image.h>
#include <stdio.h>
#include "views/MainView.h"
#include "utils/contact/contact.h"
#include "types/contactType.h"

Contact* contact_head = NULL;

int main() {
    if (!al_init()) {
        fprintf(stderr, "Failed to initialize Allegro!\n");
        return -1;
    }

    if (!al_init_primitives_addon()) {
        fprintf(stderr, "Failed to initialize primitives addon!\n");
        return -1;
    }

    if (!al_init_font_addon()) {
        fprintf(stderr, "Failed to initialize font addon!\n");
        return -1;
    }

    if (!al_init_ttf_addon()) {
        fprintf(stderr, "Failed to initialize TTF addon!\n");
        return -1;
    }

    if (!al_install_keyboard()) {
        fprintf(stderr, "Failed to initialize keyboard!\n");
        return -1;
    }

    if (!al_install_mouse()) {
        fprintf(stderr, "Failed to initialize mouse!\n");
        return -1;
    }

    if (!al_init_image_addon()) {
        fprintf(stderr, "Failed to initialize image addon!\n");
        return -1;
    }

    Address address1 = { "Main St", "1", "00-001", "CityA", "Poland" };
    Address address2 = { "Second St", "2", "00-002", "CityB", "Germany" };
    Address address3 = { "Third St", "3", "00-003", "CityC", "France" };
    Address address4 = { "Fourth Ave", "4", "00-004", "CityD", "Italy" };
    Address address5 = { "Fifth Blvd", "5", "00-005", "CityE", "Spain" };
    Address address6 = { "Sixth Rd", "6", "00-006", "CityF", "Portugal" };
    Address address7 = { "Seventh Ln", "7", "00-007", "CityG", "Netherlands" };
    Address address8 = { "Eighth Pl", "8", "00-008", "CityH", "Belgium" };
    Address address9 = { "Ninth Dr", "9", "00-009", "CityI", "Sweden" };
    Address address10 = { "Tenth Ct", "10", "00-010", "CityJ", "Norway" };
    Address address11 = { "Eleventh St", "11", "00-011", "CityK", "Denmark" };
    Address address12 = { "Twelfth Ave", "12", "00-012", "CityL", "Finland" };
    Address address13 = { "Thirteenth Blvd", "13", "00-013", "CityM", "Austria" };
    Address address14 = { "Fourteenth Rd", "14", "00-014", "CityN", "Switzerland" };
    Address address15 = { "Fifteenth Ln", "15", "00-015", "CityO", "Czechia" };
    Address address16 = { "Sixteenth Pl", "16", "00-016", "CityP", "Slovakia" };
    Address address17 = { "Seventeenth Dr", "17", "00-017", "CityQ", "Hungary" };
    Address address18 = { "Eighteenth Ct", "18", "00-018", "CityR", "Romania" };
    Address address19 = { "Nineteenth Ave", "19", "00-019", "CityS", "Greece" };
    Address address20 = { "Twentieth St", "20", "00-020", "CityT", "Bulgaria" };
    Address address21 = { "Pine St", "21", "00-021", "CityU", "Croatia" };
    Address address22 = { "Oak Ave", "22", "00-022", "CityV", "Serbia" };
    Address address23 = { "Maple Rd", "23", "00-023", "CityW", "Slovenia" };
    Address address24 = { "Cedar Ln", "24", "00-024", "CityX", "Estonia" };
    Address address25 = { "Birch Pl", "25", "00-025", "CityY", "Latvia" };
    Address address26 = { "Willow Dr", "26", "00-026", "CityZ", "Lithuania" };
    Address address27 = { "Spruce Ct", "27", "00-027", "CityAA", "Ukraine" };
    Address address28 = { "Elm St", "28", "00-028", "CityAB", "Moldova" };
    Address address29 = { "Aspen Ave", "29", "00-029", "CityAC", "Russia" };
    Address address30 = { "Redwood Rd", "30", "00-030", "CityAD", "Iceland" };

    contact_head = addContact(contact_head, 1, "John", "Doe", "1234567890", address1);
    contact_head = addContact(contact_head, 2, "Jane", "Smith", "9876543210", address2);
    contact_head = addContact(contact_head, 3, "Alice", "Brown", "5555555555", address3);
    contact_head = addContact(contact_head, 4, "Bob", "White", "1111111111", address4);
    contact_head = addContact(contact_head, 5, "Carol", "Black", "2222222222", address5);
    contact_head = addContact(contact_head, 6, "David", "Green", "3333333333", address6);
    contact_head = addContact(contact_head, 7, "Eve", "Blue", "4444444444", address7);
    contact_head = addContact(contact_head, 8, "Frank", "Red", "6666666666", address8);
    contact_head = addContact(contact_head, 9, "Grace", "Yellow", "7777777777", address9);
    contact_head = addContact(contact_head, 10, "Hank", "Purple", "8888888888", address10);
    contact_head = addContact(contact_head, 11, "Ivy", "Orange", "9999999999", address11);
    contact_head = addContact(contact_head, 12, "Jack", "Gray", "1010101010", address12);
    contact_head = addContact(contact_head, 13, "Kathy", "Pink", "1212121212", address13);
    contact_head = addContact(contact_head, 14, "Leo", "Cyan", "1313131313", address14);
    contact_head = addContact(contact_head, 15, "Mona", "Magenta", "1414141414", address15);
    contact_head = addContact(contact_head, 16, "Nina", "Lime", "1515151515", address16);
    contact_head = addContact(contact_head, 17, "Oscar", "Teal", "1616161616", address17);
    contact_head = addContact(contact_head, 18, "Paul", "Navy", "1717171717", address18);
    contact_head = addContact(contact_head, 19, "Quinn", "Silver", "1818181818", address19);
    contact_head = addContact(contact_head, 20, "Rachel", "Gold", "1919191919", address20);
    contact_head = addContact(contact_head, 21, "Steve", "Bronze", "2020202020", address21);
    contact_head = addContact(contact_head, 22, "Teresa", "Copper", "2121212121", address22);
    contact_head = addContact(contact_head, 23, "Ulysses", "Platinum", "2222222222", address23);
    contact_head = addContact(contact_head, 24, "Violet", "Diamond", "2323232323", address24);
    contact_head = addContact(contact_head, 25, "Walter", "Ruby", "2424242424", address25);
    contact_head = addContact(contact_head, 26, "Xena", "Emerald", "2525252525", address26);
    contact_head = addContact(contact_head, 27, "Yuri", "Sapphire", "2626262626", address27);
    contact_head = addContact(contact_head, 28, "Zoe", "Topaz", "2727272727", address28);
    contact_head = addContact(contact_head, 29, "Adam", "Onyx", "2828282828", address29);
    contact_head = addContact(contact_head, 30, "Bella", "Amber", "2929292929", address30);

    main_view_create(1200, 800, "Książka Telefoniczna");

    return 0;
}