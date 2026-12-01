#ifndef DISPLAY_HELPER_H
#define DISPLAY_HELPER_H

#include "picture.h"

struct Position {
    int x;
    int y;

};
// Opens window if not open yet, updates with current Picture, refreshes display.
// Returns false once the user clicks the X button to close the window.
bool display(Picture& img, int fps = 60);

// Clean up window resources when done
void close_display();

// Input helper functions students can use creatively

Position get_mouse_pos();
bool is_mouse_left_down();
bool is_mouse_right_down();
bool is_key_down(int key_code);

#endif // DISPLAY_HELPER_H