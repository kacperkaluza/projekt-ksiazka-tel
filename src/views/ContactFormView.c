#define _CRT_SECURE_NO_WARNINGS

#include "ContactFormView.h"
#include "../ui/Label.h"
#include "../ui/Button.h"
#include "../ui/InputField.h"
#include "../ui/FontConstants.h"
#include "../ui/Colors.h"
#include "../ui/IconConstants.h"
#include "../utils/contact/contact.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <allegro5/allegro.h>

#define MAX_FORM_FIELDS 8

// Static variables
static ContactFormSubmitCallback s_submit_callback = NULL;
static void* s_user_data = NULL;

// Forward declarations for button handlers
static void save_button_clicked(void* user_data);
static void cancel_button_clicked(void* user_data);

// Form data structure
typedef struct {
    Window* window;        // Dialog window
    Window* parent_window; // Parent window
    Button* save_button;   // Save/Submit button
    Button* cancel_button; // Cancel button
    Contact* contact;      // Contact being edited or NULL for new contact

    // Input fields
    InputField* firstname_field;
    InputField* lastname_field;
    InputField* phone_field;
    InputField* street_field;
    InputField* number_field;
    InputField* postal_code_field;
    InputField* city_field;
    InputField* country_field;

    // Array for easy iteration through fields
    InputField* fields[MAX_FORM_FIELDS];
    int field_count;

    // Currently focused field
    int focused_field_index;
} ContactForm;

void contact_form_view_create(Window* parent_window, Contact* contact_to_edit) {
    // Create new window for the form
    int form_width = 400;
    int form_height = 500;

    // Calculate position to center the form on parent window
    int parent_width = parent_window ? parent_window->width : 800;
    int parent_height = parent_window ? parent_window->height : 600;

    int form_x = (parent_width - form_width) / 2;
    int form_y = (parent_height - form_height) / 2;

    Window* form_window = window_create(form_width, form_height, "Formularz Kontaktu");
    if (!form_window) return;

    // Create form structure
    ContactForm* form = (ContactForm*)malloc(sizeof(ContactForm));
    if (!form) {
        window_destroy(form_window);
        return;
    }

    // Initialize form
    memset(form, 0, sizeof(ContactForm));
    form->window = form_window;
    form->contact = contact_to_edit;
    form->parent_window = parent_window;
    form->field_count = 0;
    form->focused_field_index = -1;

    // Create input fields
    int field_width = 350;
    int field_height = 30;
    int field_x = (form_width - field_width) / 2;
    int field_y = 70;
    int field_spacing = field_height + 35;
    FontType field_font = FONT_TYPE_DISPLAY;

    // First Name field
    form->firstname_field = input_field_create(
        field_x, field_y,
        field_width, field_height,
        "Imię", "Wprowadź imię",
        field_font, false,
        INPUT_VALIDATE_ALPHA, 50
    );
    form->fields[form->field_count++] = form->firstname_field;

    // Last Name field
    field_y += field_spacing;
    form->lastname_field = input_field_create(
        field_x, field_y,
        field_width, field_height,
        "Nazwisko", "Wprowadź nazwisko",
        field_font, false,
        INPUT_VALIDATE_ALPHA, 50
    );
    form->fields[form->field_count++] = form->lastname_field;

    // Phone field
    field_y += field_spacing;
    form->phone_field = input_field_create(
        field_x, field_y,
        field_width, field_height,
        "Telefon", "Wprowadź numer telefonu",
        field_font, false,
        INPUT_VALIDATE_PHONE, 20
    );
    form->fields[form->field_count++] = form->phone_field;

    // Address Fields - Street
    field_y += field_spacing;
    form->street_field = input_field_create(
        field_x, field_y,
        field_width * 0.7, field_height,
        "Adres - Ulica", "Nazwa ulicy",
        field_font, false,
        INPUT_VALIDATE_NONE, 50
    );
    form->fields[form->field_count++] = form->street_field;

    // Address Fields - Number (positioned to the right of street)
    form->number_field = input_field_create(
        field_x + field_width * 0.75, field_y,
        field_width * 0.25, field_height,
        "Nr", "Numer",
        field_font, false,
        INPUT_VALIDATE_NONE, 10
    );
    form->fields[form->field_count++] = form->number_field;

    // Address Fields - Postal Code
    field_y += field_spacing;
    form->postal_code_field = input_field_create(
        field_x, field_y,
        field_width * 0.3, field_height,
        "Kod pocztowy", "00-000",
        field_font, false,
        INPUT_VALIDATE_NONE, 10
    );
    form->fields[form->field_count++] = form->postal_code_field;

    // Address Fields - City (positioned to the right of postal code)
    form->city_field = input_field_create(
        field_x + field_width * 0.35, field_y,
        field_width * 0.65, field_height,
        "Miasto", "Wprowadź nazwę miasta",
        field_font, false,
        INPUT_VALIDATE_ALPHA, 50
    );
    form->fields[form->field_count++] = form->city_field;

    // Address Fields - Country
    field_y += field_spacing;
    form->country_field = input_field_create(
        field_x, field_y,
        field_width, field_height,
        "Kraj", "Wprowadź nazwę kraju",
        field_font, false,
        INPUT_VALIDATE_ALPHA, 50
    );
    form->fields[form->field_count++] = form->country_field;

    // If we're editing a contact, populate fields
    if (contact_to_edit) {
        input_field_set_text(form->firstname_field, contact_to_edit->firstname);
        input_field_set_text(form->lastname_field, contact_to_edit->lastname);
        input_field_set_text(form->phone_field, contact_to_edit->phone);
        input_field_set_text(form->street_field, contact_to_edit->address.street);
        input_field_set_text(form->number_field, contact_to_edit->address.number);
        input_field_set_text(form->postal_code_field, contact_to_edit->address.postal);
        input_field_set_text(form->city_field, contact_to_edit->address.city);
        input_field_set_text(form->country_field, contact_to_edit->address.country);
    }

    // Set focus to first field
    if (form->field_count > 0) {
        form->focused_field_index = 0;
        input_field_set_focus(form->fields[0], true);
    }

    // Create buttons with icons
    form->save_button = button_create_with_icon(
        form_width - 200, form_height - 50,
        80, 30,
        COLOR_BUTTON_GREEN,
        COLOR_BUTTON_TEXT,
        "Zapisz", FONT_TYPE_BOLD,
        icon_constants_get(ICON_ADD)
    );

    form->cancel_button = button_create_with_icon(
        form_width - 100, form_height - 50,
        80, 30,
        COLOR_BUTTON_RED,
        COLOR_BUTTON_TEXT,
        "Anuluj", FONT_TYPE_BOLD,
        icon_constants_get(ICON_DELETE)
    );

    // Create a variable to track if the form should close
    bool should_close = false;

    // Pass the form data to button handlers
    struct ButtonUserData {
        ContactForm* form;
        bool* should_close;
    };

    struct ButtonUserData* save_data = (struct ButtonUserData*)malloc(sizeof(struct ButtonUserData));
    save_data->form = form;
    save_data->should_close = &should_close;

    struct ButtonUserData* cancel_data = (struct ButtonUserData*)malloc(sizeof(struct ButtonUserData));
    cancel_data->form = form;
    cancel_data->should_close = &should_close;

    // Set button handlers
    button_set_click_handler(form->save_button, save_button_clicked, save_data);
    button_set_click_handler(form->cancel_button, cancel_button_clicked, cancel_data);

    // Run form event loop
    bool running = true;
    bool need_redraw = true;

    while (running) {
        // Check if we should close the form
        if (should_close) {
            running = false;
        }

        bool has_event = false;
        ALLEGRO_EVENT ev;

        // Use al_get_next_event instead of al_wait_for_event to avoid blocking
        if (al_get_next_event(form_window->queue, &ev)) {
            has_event = true;

            if (ev.type == ALLEGRO_EVENT_DISPLAY_CLOSE) {
                running = false;
            }

            // Handle button events
            if (button_handle_event(form->save_button, &ev)) {
                // Button already handled in handler
                need_redraw = true;
            }
            else if (button_handle_event(form->cancel_button, &ev)) {
                // Button already handled in handler
                need_redraw = true;
            }
            else {
                // Handle input field events
                bool handled = false;

                // First try the focused field
                if (form->focused_field_index >= 0 &&
                    form->focused_field_index < form->field_count) {
                    handled = input_field_handle_event(form->fields[form->focused_field_index], &ev);

                    // Trigger redraw when input field handles an event
                    if (handled) {
                        need_redraw = true;
                    }
                }

                // If not handled, try all fields
                if (!handled) {
                    for (int i = 0; i < form->field_count; i++) {
                        if (input_field_handle_event(form->fields[i], &ev)) {
                            // If a field handled the event, update focus
                            if (i != form->focused_field_index) {
                                if (form->focused_field_index >= 0) {
                                    input_field_set_focus(form->fields[form->focused_field_index], false);
                                }
                                form->focused_field_index = i;
                            }
                            handled = true;
                            need_redraw = true;
                            break;
                        }
                    }
                }

                // Handle Tab key for focus navigation
                if (ev.type == ALLEGRO_EVENT_KEY_DOWN && ev.keyboard.keycode == ALLEGRO_KEY_TAB) {
                    if (form->focused_field_index >= 0) {
                        input_field_set_focus(form->fields[form->focused_field_index], false);

                        // Move to next field or wrap around
                        if (ev.keyboard.modifiers & ALLEGRO_KEYMOD_SHIFT) {
                            // Shift+Tab goes backward
                            form->focused_field_index--;
                            if (form->focused_field_index < 0) {
                                form->focused_field_index = form->field_count - 1;
                            }
                        }
                        else {
                            // Tab goes forward
                            form->focused_field_index++;
                            if (form->focused_field_index >= form->field_count) {
                                form->focused_field_index = 0;
                            }
                        }

                        input_field_set_focus(form->fields[form->focused_field_index], true);
                        need_redraw = true;
                    }
                }
            }
        }

        // If no events, sleep a bit to avoid high CPU usage
        if (!has_event) {
            al_rest(0.01); // 10ms
        }

        // Draw only when needed
        if (need_redraw) {
            al_clear_to_color(COLOR_FORM_BACKGROUND);

            // Draw form title
            FontType title_font = FONT_TYPE_BOLD;
            if (form->contact) {
                draw_label(20, 20, "Edytuj kontakt", COLOR_TEXT, title_font);
            }
            else {
                draw_label(20, 20, "Dodaj nowy kontakt", COLOR_TEXT, title_font);
            }

            // Draw input fields
            for (int i = 0; i < form->field_count; i++) {
                input_field_draw(form->fields[i]);
            }

            // Draw buttons
            button_draw(form->save_button);
            button_draw(form->cancel_button);

            al_flip_display();
            need_redraw = false;
        }
    }

    // Clean up
    for (int i = 0; i < form->field_count; i++) {
        input_field_destroy(form->fields[i]);
    }

    button_destroy(form->save_button);
    button_destroy(form->cancel_button);
    free(save_data);
    free(cancel_data);
    free(form);
    window_destroy(form_window);
}

static void save_button_clicked(void* user_data) {
    struct ButtonUserData {
        ContactForm* form;
        bool* should_close;
    };

    struct ButtonUserData* data = (struct ButtonUserData*)user_data;
    ContactForm* form = data->form;

    printf("Save button clicked\n");

    // Validate all fields
    bool all_valid = true;
    for (int i = 0; i < form->field_count; i++) {
        if (!input_field_is_valid(form->fields[i])) {
            all_valid = false;
            input_field_set_focus(form->fields[i], true);
            if (form->focused_field_index >= 0 && form->focused_field_index != i) {
                input_field_set_focus(form->fields[form->focused_field_index], false);
            }
            form->focused_field_index = i;
            break;
        }
    }

    if (all_valid) {
        // Create contact from form data
        Contact new_contact;
        memset(&new_contact, 0, sizeof(Contact));

        // Copy ID if editing existing contact
        if (form->contact) {
            new_contact.id = form->contact->id;
        }

        // Copy field data to contact
        strncpy(new_contact.firstname, input_field_get_text(form->firstname_field), CONTACT_FIRSTNAME_MAX_LEN - 1);
        strncpy(new_contact.lastname, input_field_get_text(form->lastname_field), CONTACT_LASTNAME_MAX_LEN - 1);
        strncpy(new_contact.phone, input_field_get_text(form->phone_field), CONTACT_PHONE_MAX_LEN - 1);

        // Address fields
        strncpy(new_contact.address.street, input_field_get_text(form->street_field), ADDRESS_STREET_MAX_LEN - 1);
        strncpy(new_contact.address.number, input_field_get_text(form->number_field), ADDRESS_NUMBER_MAX_LEN - 1);
        strncpy(new_contact.address.postal, input_field_get_text(form->postal_code_field), ADDRESS_POSTAL_MAX_LEN - 1);
        strncpy(new_contact.address.city, input_field_get_text(form->city_field), ADDRESS_CITY_MAX_LEN - 1);
        strncpy(new_contact.address.country, input_field_get_text(form->country_field), ADDRESS_COUNTRY_MAX_LEN - 1);

        // Ensure null termination
        new_contact.firstname[CONTACT_FIRSTNAME_MAX_LEN - 1] = '\0';
        new_contact.lastname[CONTACT_LASTNAME_MAX_LEN - 1] = '\0';
        new_contact.phone[CONTACT_PHONE_MAX_LEN - 1] = '\0';
        new_contact.address.street[ADDRESS_STREET_MAX_LEN - 1] = '\0';
        new_contact.address.number[ADDRESS_NUMBER_MAX_LEN - 1] = '\0';
        new_contact.address.postal[ADDRESS_POSTAL_MAX_LEN - 1] = '\0';
        new_contact.address.city[ADDRESS_CITY_MAX_LEN - 1] = '\0';
        new_contact.address.country[ADDRESS_COUNTRY_MAX_LEN - 1] = '\0';

        // Call submit callback if set
        if (s_submit_callback) {
            s_submit_callback(&new_contact, s_user_data);
        }

        // Close the form
        *data->should_close = true;
    }
}

static void cancel_button_clicked(void* user_data) {
    struct ButtonUserData {
        ContactForm* form;
        bool* should_close;
    };

    struct ButtonUserData* data = (struct ButtonUserData*)user_data;

    printf("Cancel button clicked\n");

    // Signal the form to close
    *data->should_close = true;
}

void contact_form_set_submit_callback(ContactFormSubmitCallback callback, void* user_data) {
    s_submit_callback = callback;
    s_user_data = user_data;
}