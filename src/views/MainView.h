#pragma once
#include "../ui/Window.h"
#include <allegro5/allegro.h>

void main_view_create(int width, int height, const char* title);
void main_view_loop(Window* window);