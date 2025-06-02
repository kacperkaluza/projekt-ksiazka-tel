#pragma once

#include "../ui/Window.h"
#include "../contact/ContactType.h"

// Function to create and show the contact form dialog
void contact_form_view_create(Window* parent_window, Contact* contact_to_edit);

// Callback function type for when form is submitted
typedef void (*ContactFormSubmitCallback)(Contact* contact, void* user_data);

// Set the callback function for when contact form is submitted
void contact_form_set_submit_callback(ContactFormSubmitCallback callback, void* user_data);