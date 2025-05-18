#include <allegro5/allegro.h>
#include <allegro5/allegro_primitives.h>
#include <allegro5/allegro_font.h>
#include <allegro5/allegro_ttf.h>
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

    

    Address address1 = { "Main St", "1", "00-001", "CityA" };
    Address address2 = { "Second St", "2", "00-002", "CityB" };
    Address address3 = { "Third St", "3", "00-003", "CityC" };

    contact_head = addContact(contact_head, 1, "John", "Doe", "1234567890", address1);
    contact_head = addContact(contact_head, 2, "Jane", "Smith", "9876543210", address2);
    contact_head = addContact(contact_head, 3, "Alice", "Brown", "5555555555", address3);



    al_init_primitives_addon();
    al_init_font_addon();
    al_init_ttf_addon();
    al_install_keyboard();
    al_install_mouse();

    main_view_create(800, 600, "Allegro Window");

    return 0;
}