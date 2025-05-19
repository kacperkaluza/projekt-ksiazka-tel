#define _CRT_SECURE_NO_WARNINGS

#include "MainView.h"
#include <stdlib.h>
#include <string.h>
#include "../ui/Label.h"
#include "../ui/TableDisplay.h"
#include "../ui/Button.h"
#include "../ui/TextInput.h"  // Add TextInput include
#include "../ui/Colors.h"
#include "../ui/IconConstants.h"
#include "../types/contactType.h"
#include "../utils/contact/contact.h"
#include "../utils/utils.h"
#include <stdio.h>
#include "../ui/FontConstants.h"
#include "ContactFormView.h"
#include "../ui/DropdownList.h"
#include "../utils/file/filename.h"

// Extern declaration to access contact_head from main.c
extern Contact* contact_head;

// Add global variables to track current sort field and direction
static SortField current_sort_field = SORT_BY_ID;
static SortDirection current_sort_direction = SORT_ASCENDING;

// Add global variable for contact filtering
static char current_search_text[TEXT_INPUT_MAX_LENGTH] = "";

// Forward declarations for contact actions
static void add_contact_button_click(void* user_data);
static void edit_contact_button_click(Contact* contact, void* user_data);
static void delete_contact_button_click(Contact* contact, void* user_data);
static void handle_contact_submit(Contact* contact, void* user_data);
static void dropdown_item_selected(int index, const char* value, void* user_data);
static void sort_direction_button_click(void* user_data);
static void update_search_filter(TextInput* search_input);

// Function to check if a contact matches the search text
static bool contact_matches_search(Contact* contact, const char* search_text) {
    if (search_text == NULL || search_text[0] == '\0') {
        return true;  // Empty search text matches everything
    }
    
    // Convert search text to lowercase for case-insensitive matching
    char search_lower[TEXT_INPUT_MAX_LENGTH];
    strncpy(search_lower, search_text, TEXT_INPUT_MAX_LENGTH - 1);
    search_lower[TEXT_INPUT_MAX_LENGTH - 1] = '\0';
    
    for (int i = 0; search_lower[i]; i++) {
        search_lower[i] = tolower(search_lower[i]);
    }
    
    // Case-insensitive search in all text fields
    char field_lower[TEXT_INPUT_MAX_LENGTH];
    
    // Check ID (convert to string first)
    char id_str[20];
    sprintf(id_str, "%d", contact->id);
    if (strstr(id_str, search_lower) != NULL) {
        return true;
    }
    
    // Check firstname
    strncpy(field_lower, contact->firstname, TEXT_INPUT_MAX_LENGTH - 1);
    field_lower[TEXT_INPUT_MAX_LENGTH - 1] = '\0';
    for (int i = 0; field_lower[i]; i++) {
        field_lower[i] = tolower(field_lower[i]);
    }
    if (strstr(field_lower, search_lower) != NULL) {
        return true;
    }
    
    // Check lastname
    strncpy(field_lower, contact->lastname, TEXT_INPUT_MAX_LENGTH - 1);
    field_lower[TEXT_INPUT_MAX_LENGTH - 1] = '\0';
    for (int i = 0; field_lower[i]; i++) {
        field_lower[i] = tolower(field_lower[i]);
    }
    if (strstr(field_lower, search_lower) != NULL) {
        return true;
    }
    
    // Check phone
    strncpy(field_lower, contact->phone, TEXT_INPUT_MAX_LENGTH - 1);
    field_lower[TEXT_INPUT_MAX_LENGTH - 1] = '\0';
    for (int i = 0; field_lower[i]; i++) {
        field_lower[i] = tolower(field_lower[i]);
    }
    if (strstr(field_lower, search_lower) != NULL) {
        return true;
    }
    
    // Check address fields
    // Street
    strncpy(field_lower, contact->address.street, TEXT_INPUT_MAX_LENGTH - 1);
    field_lower[TEXT_INPUT_MAX_LENGTH - 1] = '\0';
    for (int i = 0; field_lower[i]; i++) {
        field_lower[i] = tolower(field_lower[i]);
    }
    if (strstr(field_lower, search_lower) != NULL) {
        return true;
    }
    
    // City
    strncpy(field_lower, contact->address.city, TEXT_INPUT_MAX_LENGTH - 1);
    field_lower[TEXT_INPUT_MAX_LENGTH - 1] = '\0';
    for (int i = 0; field_lower[i]; i++) {
        field_lower[i] = tolower(field_lower[i]);
    }
    if (strstr(field_lower, search_lower) != NULL) {
        return true;
    }
    
    // Country
    strncpy(field_lower, contact->address.country, TEXT_INPUT_MAX_LENGTH - 1);
    field_lower[TEXT_INPUT_MAX_LENGTH - 1] = '\0';
    for (int i = 0; field_lower[i]; i++) {
        field_lower[i] = tolower(field_lower[i]);
    }
    if (strstr(field_lower, search_lower) != NULL) {
        return true;
    }
    
    // No matches found
    return false;
}

// Update search filter from text input
static void update_search_filter(TextInput* search_input) {
    const char* search_text = text_input_get_text(search_input);
    strncpy(current_search_text, search_text, TEXT_INPUT_MAX_LENGTH - 1);
    current_search_text[TEXT_INPUT_MAX_LENGTH - 1] = '\0';
    printf("Search filter updated to: %s\n", current_search_text);
}

// Dropdown item selection callback
static void dropdown_item_selected(int index, const char* value, void* user_data) {
    printf("Dropdown item selected: index=%d, value=%s\n", index, value);
    
    // Set sort field based on dropdown selection
    switch (index) {
        case 0: current_sort_field = SORT_BY_ID; break;
        case 1: current_sort_field = SORT_BY_FIRSTNAME; break;
        case 2: current_sort_field = SORT_BY_LASTNAME; break;
        case 3: current_sort_field = SORT_BY_PHONE; break;
        case 4: current_sort_field = SORT_BY_ADDRESS; break;
        case 5: current_sort_field = SORT_BY_CITY; break;
        case 6: current_sort_field = SORT_BY_COUNTRY; break;
        default: current_sort_field = SORT_BY_ID; break;
    }
    
    // Sort contacts using the selected field and current direction
    contact_head = sortContacts(contact_head, current_sort_field, current_sort_direction);
}

// Sort direction button click handler
static void sort_direction_button_click(void* user_data) {
    // Toggle the sort direction
    current_sort_direction = (current_sort_direction == SORT_ASCENDING) ? 
                            SORT_DESCENDING : SORT_ASCENDING;
    
    // Re-sort contacts with the new direction
    contact_head = sortContacts(contact_head, current_sort_field, current_sort_direction);
    
    // Update the button icon (will be handled in main loop's redraw)
    Button* sort_button = (Button*)user_data;
    if (sort_button) {
        sort_button->icon = icon_constants_get(
            current_sort_direction == SORT_ASCENDING ? ICON_ARROW_UP : ICON_ARROW_DOWN
        );
    }
    
    printf("Sort direction changed to: %s\n", 
           current_sort_direction == SORT_ASCENDING ? "Ascending" : "Descending");
}

void main_view_create(int width, int height, const char* title) {
    // Initialize fonts and icons
    font_constants_init(18);
    icon_constants_init();
    
    // Load contacts from file
    printf("Loading contacts from file...\n");
    readFile(&contact_head);
    
    // If contacts were loaded, sort them according to default sort settings
    if (contact_head) {
        // Sort contacts according to default sort settings
        contact_head = sortContacts(contact_head, current_sort_field, current_sort_direction);
        printf("Contacts loaded and sorted.\n");
    } else {
        printf("No contacts loaded or file not found. Starting with empty contact list.\n");
    }

    Window* window = window_create(width, height, title);
    if (!window) return;
    
    // Register contact form submit callback
    contact_form_set_submit_callback(handle_contact_submit, window);
    
    main_view_loop(window);
    window_destroy(window);
    
    // Save contacts to both binary and text files for backup
    printf("Saving contacts to files...\n");
    saveFileBin(contact_head, contacts_filename_bin);
    saveFileTxt(contact_head, contacts_filename_txt);
    printf("Contacts saved successfully.\n");

    // Cleanup
    font_constants_cleanup();
    icon_constants_cleanup();
}

void main_view_loop(Window* window) {
    bool running = true;
    int scroll_row = 0;
    int max_visible_rows = 0;
    bool need_redraw = true;
    
    // Add a flag to track filtered contacts
    bool is_filtering = false;
    Contact* filtered_contacts = NULL;

    // Fix: Add a tracking variable for the dropdown's previous state
    bool previous_dropdown_open = false;

    // Increased margins and spacing for better layout
    const int margin = 30; // Increased from 20 for more space
    
    // Label position - at the top with increased margin
    int header_x = margin;
    int header_y = margin * 2; // Increased vertical spacing
    
    // Add search input position - to the right of the header
    int search_input_x = header_x + 200;
    int search_input_y = header_y;
    int search_input_width = 350;
    int search_input_height = 40;
    
    // Dropdown position - further down below the header label with more spacing
    int dropdown_x = header_x;
    int dropdown_y = header_y + 60; // Increased from 40 for more vertical space
    
    // Increased space for dropdown expansion - allow room for 5 items
    const int dropdown_expanded_height = 40 * 6; // 40px height per item plus header, 5 items total
    
    // Table display parameters - moved further down with space for dropdown expansion
    int x = margin;
    int base_table_y = dropdown_y + 80; // Base position when dropdown is closed
    int y = base_table_y; // Current table position, will be adjusted based on dropdown state
    int row_height = 40;  // Slightly increased for better readability
    
    // Adjusted column widths for better proportions
    int col_widths[] = { 50, 120, 120, 130, 160, 100, 100 };
    
    // Updated headers
    const char* headers[] = { "ID", "Imię", "Nazwisko", "Telefon", "Adres", "Miasto", "Kraj" };
    int header_count = 7;
    
    // Create search text input
    TextInput* search_input = text_input_create(
        search_input_x, search_input_y,
        search_input_width, search_input_height,
        "Szukaj kontaktów...",
        FONT_TYPE_DISPLAY
    );
    
    // Create the "Add Contact" button - positioned in top right corner with better margin
    Button* add_button = button_create_with_icon(
        window->width - 180 - margin, header_y,  // Consistent right margin
        160, 40,                                // Slightly larger button
        COLOR_BUTTON_GREEN,                     // Green background color
        COLOR_BUTTON_TEXT,                      // Button text color
        "Dodaj Kontakt", FONT_TYPE_BOLD,        // Label and font
        icon_constants_get(ICON_ADD)            // Using the icon constant
    );
    
    // Set button click handler
    button_set_click_handler(add_button, add_contact_button_click, window);

    // Create buttons container for table
    TableRowButtons* row_buttons = table_row_buttons_create();
    
    // Create a dropdown list with improved width - increased height
    DropdownList* filter_dropdown = dropdown_list_create(
        dropdown_x, dropdown_y,      // Positioned below header label with more space
        350, 40,                     // Increased width and height
        "Sortuj według:", "Wybierz pole",
        FONT_TYPE_DISPLAY           // Font type
    );
    
    // Create sort direction toggle button next to the dropdown
    Button* sort_direction_button = button_create_with_icon(
        dropdown_x + 360, dropdown_y,   // Position right after dropdown
        40, 40,                         // Square button of same height as dropdown
        COLOR_LIGHT_GRAY,               // Light gray background
        COLOR_TEXT,                     // Text color
        NULL,                           // No label
        FONT_TYPE_DISPLAY,              // Font type
        icon_constants_get(ICON_ARROW_UP) // Start with arrow up for ascending
    );
    
    // Set click handler for sort direction button
    button_set_click_handler(sort_direction_button, sort_direction_button_click, sort_direction_button);
    
    // Add dropdown items
    dropdown_list_add_item(filter_dropdown, "ID");
    dropdown_list_add_item(filter_dropdown, "Imię");
    dropdown_list_add_item(filter_dropdown, "Nazwisko");
    dropdown_list_add_item(filter_dropdown, "Telefon");
    dropdown_list_add_item(filter_dropdown, "Adres");
    dropdown_list_add_item(filter_dropdown, "Miasto");
    dropdown_list_add_item(filter_dropdown, "Kraj");
    
    // Set the callback for item selection
    dropdown_list_set_item_selected_callback(filter_dropdown, dropdown_item_selected, window);
    
    // Select the "ID" item by default
    dropdown_list_select_item(filter_dropdown, 0);

    // Force initial redraw
    need_redraw = true;

    while (running) {
        // Check if dropdown state changed and adjust table position accordingly
        if (filter_dropdown->is_open) {
            // Move table down to make room for dropdown expansion
            y = base_table_y + dropdown_expanded_height;
            previous_dropdown_open = true;
        } else if (previous_dropdown_open) {
            // Only reset position when dropdown was just closed
            y = base_table_y;
            previous_dropdown_open = false;
            // Force redraw when dropdown closes
            need_redraw = true;
        }
        
        // Recalculate max_visible_rows in case window is resized
        int window_height = window->height;
        
        // Fix: Calculate max_visible_rows correctly
        // Account for the header row, top spacing, and bottom margin
        int table_header_height = row_height;
        int table_start_y = y;
        int bottom_margin = margin; // Consistent margin at bottom
        
        // Available height for rows = window height - table start position - header height - bottom margin
        int available_height = window_height - table_start_y - table_header_height - bottom_margin;
        
        // Calculate how many complete rows fit in available height
        max_visible_rows = available_height / row_height;
        if (max_visible_rows < 1) max_visible_rows = 1;

        ALLEGRO_EVENT ev;
        al_wait_for_event(window->queue, &ev);

        if (ev.type == ALLEGRO_EVENT_DISPLAY_CLOSE) {
            running = false;
        }
        
        // Handle text input events
        if (text_input_handle_event(search_input, &ev)) {
            // Update search filter when text changes
            update_search_filter(search_input);
            
            // Apply filtering logic
            if (current_search_text[0] != '\0') {
                // Free any previous filtered contacts list
                if (filtered_contacts) {
                    Contact* temp;
                    Contact* current = filtered_contacts;
                    while (current) {
                        temp = current;
                        current = current->next;
                        free(temp);
                    }
                    filtered_contacts = NULL;
                }
                
                // Create a new filtered list based on search text
                Contact* result = NULL;
                Contact* tail = NULL;
                
                for (Contact* c = contact_head; c != NULL; c = c->next) {
                    if (contact_matches_search(c, current_search_text)) {
                        // Create a new contact node
                        Contact* new_node = (Contact*)malloc(sizeof(Contact));
                        if (new_node) {
                            // Copy contact data
                            *new_node = *c;
                            new_node->next = NULL;
                            
                            // Add to filtered list
                            if (result == NULL) {
                                result = new_node;
                                tail = new_node;
                            } else {
                                tail->next = new_node;
                                tail = new_node;
                            }
                        }
                    }
                }
                
                filtered_contacts = result;
                is_filtering = true;
            } else {
                // If search text is empty, clear filtering
                is_filtering = false;
                
                // Free any previous filtered contacts list
                if (filtered_contacts) {
                    Contact* temp;
                    Contact* current = filtered_contacts;
                    while (current) {
                        temp = current;
                        current = current->next;
                        free(temp);
                    }
                    filtered_contacts = NULL;
                }
            }
            
            // Reset scroll position when filter changes
            scroll_row = 0;
            need_redraw = true;
        }
        // Handle dropdown events
        else if (dropdown_list_handle_event(filter_dropdown, &ev)) {
            need_redraw = true;
        }
        // Handle button events - both add button, sort direction button and row buttons
        else if (button_handle_event(add_button, &ev) ||
                 button_handle_event(sort_direction_button, &ev) ||
                 table_row_buttons_handle_event(row_buttons, &ev)) {
            need_redraw = true;
        }
        
        // Improved keyboard navigation
        if (ev.type == ALLEGRO_EVENT_KEY_DOWN) {
            if (ev.keyboard.keycode == ALLEGRO_KEY_DOWN) {
                ++scroll_row;
                need_redraw = true;
            } else if (ev.keyboard.keycode == ALLEGRO_KEY_UP) {
                if (scroll_row > 0) {
                    --scroll_row;
                    need_redraw = true;
                }
            } else if (ev.keyboard.keycode == ALLEGRO_KEY_PGDN) {
                scroll_row += max_visible_rows;
                need_redraw = true;
            } else if (ev.keyboard.keycode == ALLEGRO_KEY_PGUP) {
                scroll_row -= max_visible_rows;
                if (scroll_row < 0) scroll_row = 0;
                need_redraw = true;
            } else if (ev.keyboard.keycode == ALLEGRO_KEY_HOME) {
                scroll_row = 0;
                need_redraw = true;
            } else if (ev.keyboard.keycode == ALLEGRO_KEY_END) {
                // Get total number of rows
                int total_rows = 0;
                Contact* display_contacts = is_filtering ? filtered_contacts : contact_head;
                for (Contact* c = display_contacts; c; c = c->next) ++total_rows;
                
                scroll_row = total_rows > max_visible_rows ? total_rows - max_visible_rows : 0;
                need_redraw = true;
            }
        }
        
        // Improved mouse wheel for smoother scrolling
        if (ev.type == ALLEGRO_EVENT_MOUSE_AXES) {
            // Check if mouse wheel was moved
            if (ev.mouse.dz != 0) {
                // Scroll more lines at once for better feel
                int scroll_amount = 2; // Reduced from 3 for smoother scrolling
                if (ev.mouse.dz < 0) { // scroll down (wheel away from user)
                    scroll_row += scroll_amount;
                } else if (ev.mouse.dz > 0 && scroll_row > 0) { // scroll up (wheel toward user)
                    scroll_row -= scroll_amount;
                    if (scroll_row < 0) scroll_row = 0;
                }
                need_redraw = true;
            }
        }

        if (ev.type == ALLEGRO_EVENT_DISPLAY_LOST) {
            // Handle display lost
            need_redraw = true;
        } else if (ev.type == ALLEGRO_EVENT_DISPLAY_FOUND) {
            // Handle display found - force redraw
            need_redraw = true;
        } else if (ev.type == ALLEGRO_EVENT_DISPLAY_RESIZE) {
            // Handle window resize
            al_acknowledge_resize(window->display);
            need_redraw = true;
        }

        // Determine which contacts to display
        Contact* display_contacts = is_filtering ? filtered_contacts : contact_head;
        
        // Get total number of rows for the current display list
        int total_rows = 0;
        for (Contact* c = display_contacts; c; c = c->next) ++total_rows;

        // Clamp scroll_row
        if (scroll_row < 0) scroll_row = 0;
        int max_scroll_row = total_rows - max_visible_rows;
        if (max_scroll_row < 0) max_scroll_row = 0;
        if (scroll_row > max_scroll_row) scroll_row = max_scroll_row;

        // Only redraw when needed
        if (need_redraw) {
            // Set the target to the backbuffer before drawing
            al_set_target_backbuffer(window->display);
            
            al_clear_to_color(COLOR_BACKGROUND);

            FontType fontType = FONT_TYPE_DISPLAY;
            FontType headerFont = FONT_TYPE_BOLD;

            // Draw main header with correct capitalization
            draw_label(header_x, header_y, "Lista Kontaktów:", COLOR_TEXT, headerFont);
            
            // Draw the search input
            text_input_draw(search_input);
            
            // Draw the add contact button
            button_draw(add_button);
            
            // Draw the sort direction button
            button_draw(sort_direction_button);
            
            // Draw an improved divider line between controls and table
            al_draw_line(margin, y - 20, window->width - margin, y - 20, COLOR_GRAY, 1.5f);

            // Calculate table width for better proportions
            int table_width = 0;
            for (int i = 0; i < header_count; i++) {
                table_width += col_widths[i];
            }
            table_width += 80; // Width for action buttons column

            // Draw table with scrolling using the appropriate contact list
            table_display_draw(
                x, y,
                row_height,
                col_widths, header_count,
                headers,
                display_contacts,   // Use filtered contacts if filtering
                fontType,
                COLOR_TABLE_HEADER,   // Header color
                COLOR_TABLE_CELL,     // Cell color
                COLOR_GRID_LINE,      // Grid color
                scroll_row,
                max_visible_rows,
                edit_contact_button_click,    // Edit button callback
                delete_contact_button_click,  // Delete button callback
                window,                       // User data (window pointer)
                row_buttons                   // Pass the row buttons container
            );

            // Draw scroll indicators if there are more rows than can be displayed
            if (total_rows > max_visible_rows) {
                int scroll_indicator_width = 10; // Increased from 8
                int scroll_track_height = row_height * max_visible_rows;
                int scroll_x = x + table_width + 15; // Increased spacing from table
                int scroll_y = y + row_height; // Start below header
                int scrollbar_height = (max_visible_rows * scroll_track_height) / total_rows;
                if (scrollbar_height < 20) scrollbar_height = 20; // Minimum size
                
                float scroll_position = 0;
                if (total_rows - max_visible_rows > 0) {
                    scroll_position = scroll_row / (float)(total_rows - max_visible_rows);
                }
                int scroll_offset = (int)((scroll_track_height - scrollbar_height) * scroll_position);
                
                // Draw scroll track
                al_draw_filled_rectangle(
                    scroll_x, scroll_y,
                    scroll_x + scroll_indicator_width, scroll_y + scroll_track_height,
                    COLOR_LIGHT_GRAY
                );
                
                // Draw scrollbar
                al_draw_filled_rectangle(
                    scroll_x, scroll_y + scroll_offset,
                    scroll_x + scroll_indicator_width, scroll_y + scroll_offset + scrollbar_height,
                    COLOR_GRAY
                );
            }
            
            // Draw the dropdown list LAST to ensure it's always on top
            dropdown_list_draw(filter_dropdown);

            al_flip_display();
            need_redraw = false;
        }
    }
    
    // Clean up resources
    button_destroy(add_button);
    button_destroy(sort_direction_button); // Destroy the sort direction button
    table_row_buttons_destroy(row_buttons);
    dropdown_list_destroy(filter_dropdown);
    text_input_destroy(search_input); // Clean up text input
    
    // Free any filtered contacts
    if (filtered_contacts) {
        Contact* temp;
        Contact* current = filtered_contacts;
        while (current) {
            temp = current;
            current = current->next;
            free(temp);
        }
    }
}

// Contact action handlers remain unchanged
static void add_contact_button_click(void* user_data) {
    Window* window = (Window*)user_data;
    
    printf("Add Contact button clicked!\n");
    
    // Open the contact form with no contact to edit (new contact)
    contact_form_view_create(window, NULL);
}

static void edit_contact_button_click(Contact* contact, void* user_data) {
    Window* window = (Window*)user_data;
    
    printf("Edit Contact button clicked for ID: %d\n", contact->id);
    
    // Open contact form with the contact to edit
    contact_form_view_create(window, contact);
}

static void delete_contact_button_click(Contact* contact, void* user_data) {
    Window* window = (Window*)user_data;
    
    printf("Delete Contact button clicked for ID: %d\n", contact->id);
    
    // Delete the contact from the list
    deleteContact(&contact_head, contact->id);
}

static void handle_contact_submit(Contact* contact, void* user_data) {
    Window* window = (Window*)user_data;
    
    if (contact) {
        printf("Contact form submitted: %s %s\n", contact->firstname, contact->lastname);
        
        // Check if this is an existing contact being edited (has an ID > 0)
        if (contact->id > 0) {
            // This is an edit operation - update the existing contact with the new data
            printf("Updating existing contact ID: %d\n", contact->id);
            editContact(contact_head, contact->id, 
                contact->firstname, contact->lastname, contact->phone, contact->address);
        } else {
            // This is a new contact - generate a new ID and add to the list
            int new_id = 0;  // Find the next available ID
            Contact* current = contact_head;
            while (current) {
                if (current->id > new_id) {
                    new_id = current->id;
                }
                current = current->next;
            }
            new_id++; // Increment to get the next available ID
            
            printf("Creating new contact with ID: %d\n", new_id);
            
            // Create a new contact and add it to the list
            Address addr = contact->address;
            contact_head = addContact(contact_head, new_id, 
                contact->firstname, contact->lastname, contact->phone, addr);
        }
        
        // Re-sort the contacts according to current sort field and direction
        contact_head = sortContacts(contact_head, current_sort_field, current_sort_direction);
    }
}