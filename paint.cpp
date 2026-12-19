// Roll No. BSCS26044
#include "picture.h"
#include "helper.h"
#include <iostream>
using namespace std;

Picture img; // You can load any bmp image into this Picture struct and display() will show it in a window.

int main() {
    img.W = 400;
    img.H = 300;

    int y = 0;
    while (y < img.H) {
        int x = 0;
        while (x < img.W) {
            img.pic[y][x][0] = 30;
            img.pic[y][x][1] = 120;
            img.pic[y][x][2] = 220;
            x++;
        }
        y++;
    }
       int selected_shape = 0;
    cout << "PAINT APPLICATION" << endl;
    cout << "G: Grey | R: Red | T: Tint" << endl;
    cout << "S: Stretch | P: Scale | O: Crop" << endl;
    cout << "B: Border | F: Frame | M: Mirror" << endl;
    cout << "E or 2: Rectangle" << endl;
    cout << "C or 3: Circle" << endl;
    cout << "L or 1: Line" << endl;
    cout << "N or 4: Triangle" << endl;
    cout << "A or 5: Arc" << endl;
    cout << "X: Text" << endl;
    cout << "Hold left mouse and drag to draw a shape." << endl;
    cout << "Q: Quit" << endl;

    while (display(img, 60)) {
        // is_key_pressed: true only ONCE per key press
        if (is_key_pressed('Q')) {
            close_display();   // display() returns false next time, so the loop ends
        }
        if(is_key_pressed('G')){
            grey(img);
        }
        if(is_key_pressed('R')){
            red(img);
        }
        if(is_key_pressed('T')){
            tint(img, 255, 0, 0);
        }
        if (is_key_pressed('E') || is_key_pressed('2')){
            selected_shape = 2;
            cout << "Rectangle selected. Drag the mouse to draw." << endl;
        }
       if (is_key_pressed('C') || is_key_pressed('3')){
            selected_shape = 3;
            cout << "Circle selected. Drag the mouse to draw." << endl;
        }
         if (is_key_pressed('L') || is_key_pressed('1')){
            selected_shape = 1;
            cout << "Line selected. Drag the mouse to draw." << endl;
        }
         if (is_key_pressed('N') || is_key_pressed('4')){
            selected_shape = 4;
            cout << "Triangle selected. Drag the mouse to draw." << endl;
        }
        if (is_key_pressed('A') || is_key_pressed('5')){
            selected_shape = 5;
            cout << "Arc selected. Drag the mouse to draw." << endl;
        }
        if(is_key_pressed('S')){
            stretch(img);
        }
        if(is_key_pressed('P')){
            scale(img);
        }
        if(is_key_pressed('X')){
            text(img);
        }
        if(is_key_pressed('B')){
            border(img);
        }
        if(is_key_pressed('F')){
            frame(img);
        }
        if(is_key_pressed('M')){
            mirror(img);
        }
        if(is_key_pressed('O')){
            crop(img);
        }
        if (selected_shape != 0){
            draw_with_mouse(img, selected_shape, 255, 255, 255);
        }
        // is_mouse_left_pressed: true only in the one frame the button goes down
        if (is_mouse_left_pressed()){
            Position pos = get_mouse_pos();
            cout << "Clicked at " << pos.x << ", " << pos.y
                << " after " << get_time() << " seconds\n";
        }

        // is_mouse_left_down: true in EVERY frame while the button is held
        if (is_mouse_left_down()){
            Position pos = get_mouse_pos();

            // 5x5 patch (25 pixels around cursor), clamped to image bounds
            int dy = -2;
            while (dy <= 2) {
                int dx = -2;
                while (dx <= 2) {
                    int px = pos.x + dx;
                    int py = pos.y + dy;
                    if (px >= 0 && px < img.W && py >= 0 && py < img.H) {
                        img.pic[py][px][0] = 255;
                        img.pic[py][px][1] = 255;
                        img.pic[py][px][2] = 0;
                    }
                    dx++;
                }
                dy++;
            }
        }
    }

    return 0;
}


/*
Build and run on Windows (in the w64devkit terminal that comes with the raylib installer):
g++ paint.cpp helper.cpp -o paint_app.exe -IC:/raylib/raylib/src -LC:/raylib/raylib/src -lraylib -lopengl32 -lgdi32 -lwinmm
./paint_app.exe

Build and run on macOS:
g++ -std=c++17 paint.cpp helper.cpp -o paint_app -I$(brew --prefix)/include -L$(brew --prefix)/lib -lraylib
./paint_app

Build and run on Linux:
g++ -std=c++17 -O2 paint.cpp helper.cpp -o paint_app -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
./paint_app
*/