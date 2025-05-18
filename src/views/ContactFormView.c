#define _CRT_SECURE_NO_WARNINGS

#include "ContactFormView.h"
#include "../ui/Label.h"
#include "../ui/Button.h"
#include "../ui/FontConstants.h"
#include "../ui/Colors.h"
#include "../ui/IconConstants.h" // Add IconConstants header
#include "../utils/contact/contact.h"
#include <stdio.h>
#include <stdlib.h>
#include <allegro5/allegro.h>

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
    
    form->window = form_window;
    form->contact = contact_to_edit;
    form->parent_window = parent_window;  // Store parent window reference
    
    // Create buttons with icons
    form->save_button = button_create(
        form_width - 200, form_height - 50,
        80, 30,
        COLOR_BUTTON_GREEN,
        COLOR_BUTTON_TEXT,
        "Zapisz", FONT_TYPE_BOLD
    );
    
    form->cancel_button = button_create(
        form_width - 100, form_height - 50,
        80, 30,
        COLOR_BUTTON_RED,
        COLOR_BUTTON_TEXT,
        "Anuluj", FONT_TYPE_BOLD
    );
    
    // Create a variable to track if the form should close
    bool should_close = false;
    
    // Pass the should_close variable in the user_data for the button handlers
    struct {
        ContactForm* form;
        bool* should_close;
    } button_data = { form, &should_close };
    
    // Set button handlers with the combined data
    button_set_click_handler(form->save_button, save_button_clicked, &button_data);
    button_set_click_handler(form->cancel_button, cancel_button_clicked, &button_data);
    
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
            }
            
            if (button_handle_event(form->cancel_button, &ev)) {
                // Button already handled in handler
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
            draw_label(20, 20, "Dodaj nowy kontakt", COLOR_TEXT, title_font);
            
            // Draw buttons
            button_draw(form->save_button);
            button_draw(form->cancel_button);
            
            al_flip_display();
            need_redraw = false;
        }
    }
    
    // Clean up
    button_destroy(form->save_button);
    button_destroy(form->cancel_button);
    free(form);
    window_destroy(form_window);
}

// Update the button callbacks to set the should_close flag
static void save_button_clicked(void* user_data) {
    struct {
        ContactForm* form;
        bool* should_close;
    }* data = (void*)user_data;
    
    printf("Save button clicked\n");
    
    // Call submit callback if set
    if (s_submit_callback) {
        // Create dummy contact
        Address dummy_address = { "New Street", "1", "00-000", "New City", "New Country" };
        Contact dummy_contact = { 0, "New", "Contact", "0000000000", dummy_address, NULL };
        
        s_submit_callback(&dummy_contact, s_user_data);
    }
    
    // Signal the form to close
    *data->should_close = true;
}

static void cancel_button_clicked(void* user_data) {
    struct {
        ContactForm* form;
        bool* should_close;
    }* data = (void*)user_data;
    
    printf("Cancel button clicked\n");
    
    // Signal the form to close
    *data->should_close = true;
}

void contact_form_set_submit_callback(ContactFormSubmitCallback callback, void* user_data) {
    s_submit_callback = callback;
    s_user_data = user_data;
}