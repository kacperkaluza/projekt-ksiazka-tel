#pragma once

#include <allegro5/allegro_color.h>
#include "../constants/FontConstants.h"

// Draws a label using a preloaded font from FontConstants
void draw_label(float x, float y, const char* text, ALLEGRO_COLOR color, FontType fontType);