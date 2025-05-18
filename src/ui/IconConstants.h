#pragma once

#include <allegro5/allegro.h>

// Icon types enum
typedef enum {
    ICON_ADD,
    ICON_EDIT,
    ICON_DELETE,
    ICON_FAVORITE,
    ICON_FAVORITE_FILLED,
    ICON_NAME,
    ICON_ADDRESS,
    ICON_PHONE,
    ICON_ARROW_UP,
    ICON_ARROW_DOWN,
    ICON_COUNT // Always keep this last
} IconType;

// Initialize all icons (call once at startup)
void icon_constants_init(void);

// Free all loaded icons (call at shutdown)
void icon_constants_cleanup(void);

// Get icon bitmap for a given IconType
ALLEGRO_BITMAP* icon_constants_get(IconType type);