#ifndef DISPLAY_H
#define DISPLAY_H


#include "picture.h"

class IPictureDisplay {
public:
    virtual ~IPictureDisplay() = default;

    // Update the picture buffer shown on screen
    virtual void set_picture(const Picture& img) = 0;

    // Set target refresh rate in frames per second (e.g., 30 or 60)
    virtual void set_refresh_rate(int fps) = 0;

    // Run the display loop (returns false if user closes window)
    virtual bool step() = 0;

    // Optional mouse query helpers if students build paint interactions
    virtual bool is_mouse_down(int button) const = 0; // 0 = left, 1 = right
    virtual int mouse_x() const = 0;
    virtual int mouse_y() const = 0;
};

// Factory function so students never touch Raylib headers directly
IPictureDisplay* create_raylib_display(int width, int height, const char* title, int refreshRate = 60);

#endif // DISPLAY_H