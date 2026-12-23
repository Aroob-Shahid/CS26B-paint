// Roll No. BSCS26044
#include "picture.h"
#include "helper.h"
#include "raylib.h"
#include <iostream>
using namespace std;

Picture img; // You can load any bmp image into this Picture struct and display() will show it in a window.
bool waiting_for_text_position = false;
bool pencil_selected = false;
unsigned char pencil_red = 255;
unsigned char pencil_green = 255;
unsigned char pencil_blue = 255;
int pencil_thickness = 1;
unsigned char shape_red = 255;
unsigned char shape_green = 255;
unsigned char shape_blue = 255;
char text_message[100];
int text_size = 1;
int text_red = 255;
int text_green = 255;
int text_blue = 255;
void pencil_menu(){
    int choice;
    cout << "===== PENCIL SETTINGS =====" << endl;
    cout << "Choose Pencil Colour:" << endl;
    cout << "1. White" << endl;
    cout << "2. Black" << endl;
    cout << "3. Red" << endl;
    cout << "4. Green" << endl;
    cout << "5. Blue" << endl;
    cout << "6. Yellow" << endl;
    cout << "7. Cyan" << endl;
    cout << "8. Magenta" << endl;
    cout << "Enter colour number: ";
    choice = read_number();
    if(choice == 1){
        pencil_red = 255;
        pencil_green = 255;
        pencil_blue = 255;
    }
    else if(choice == 2){
        pencil_red = 0;
        pencil_green = 0;
        pencil_blue = 0;
    }
    else if(choice == 3){
        pencil_red = 255;
        pencil_green = 0;
        pencil_blue = 0;
    }
    else if(choice == 4){
        pencil_red = 0;
        pencil_green = 255;
        pencil_blue = 0;
    }
    else if(choice == 5){
        pencil_red = 0;
        pencil_green = 0;
        pencil_blue = 255;
    }
    else if(choice == 6){
        pencil_red = 255;
        pencil_green = 255;
        pencil_blue = 0;
    }
    else if(choice == 7){
        pencil_red = 0;
        pencil_green = 255;
        pencil_blue = 255;
    }
    else if(choice == 8){
        pencil_red = 255;
        pencil_green = 0;
        pencil_blue = 255;
    }
    else{
        cout << "Invalid colour choice!" << endl;
        return;
    }
    cout << "Colour selected successfully!" << endl;
    cout << "\nChoose Pencil Thickness (1-20): ";
    int thickness = read_number();
    if(thickness < 1 || thickness > 20){
        cout << "Invalid thickness!" << endl;
        return;
    }
    pencil_thickness = thickness;
    cout << "Pencil thickness updated!" << endl;
}
void shape_menu(){
    int choice;
    cout << "===== SHAPE COLOUR SETTINGS =====" << endl;
    cout << "1. White" << endl;
    cout << "2. Black" << endl;
    cout << "3. Red" << endl;
    cout << "4. Green" << endl;
    cout << "5. Blue" << endl;
    cout << "6. Yellow" << endl;
    cout << "7. Cyan" << endl;
    cout << "8. Magenta" << endl;
    cout << "Enter colour number: ";
    choice = read_number();
    if(choice == 1){
        shape_red = 255;
        shape_green = 255;
        shape_blue = 255;
    }
    else if(choice == 2){
        shape_red = 0;
        shape_green = 0;
        shape_blue = 0;
    }
    else if(choice == 3){
        shape_red = 255;
        shape_green = 0;
        shape_blue = 0;
    }
    else if(choice == 4){
        shape_red = 0;
        shape_green = 255;
        shape_blue = 0;
    }
    else if(choice == 5){
        shape_red = 0;
        shape_green = 0;
        shape_blue = 255;
    }
    else if(choice == 6){
        shape_red = 255;
        shape_green = 255;
        shape_blue = 0;
    }
    else if(choice == 7){
        shape_red = 0;
        shape_green = 255;
        shape_blue = 255;
    }
    else if(choice == 8){
        shape_red = 255;
        shape_green = 0;
        shape_blue = 255;
    }
    else{
        cout << "Invalid colour choice!" << endl;
        return;
    }
    cout << "Shape colour updated successfully!" << endl;
}
int main() {
 if (!read_bmp(img, "test.bmp")) {
    cout << "Could not load test.bmp" << endl;
    return 1;
}
    int selected_shape = 0;
    cout << "========================================" << endl;
    cout << "           PAINT APPLICATION             " << endl;
    cout << "========================================" << endl;
    cout << "--- COLOUR EFFECTS ---" << endl;
    cout << "G : Grey       R : Red       T : Tint" << endl;
    cout << "--- IMAGE RESIZING ---" << endl;
    cout << "S : Stretch    P : Scale     O : Crop" << endl;
    cout << "--- IMAGE DECORATION ---" << endl;
    cout << "B : Border     F : Frame     M : Mirror" << endl;
    cout << "--- DRAWING TOOLS ---" << endl;
    cout << "1 / L : Line       2 / E : Rectangle" << endl;
    cout << "3 / C : Circle     4 / N : Triangle" << endl;
    cout << "5 / A : Arc        D : Pencil" << endl;
    cout << "X : Add Text" << endl;
    cout << "--- TOOL SETTINGS ---" << endl;
    cout << "K : Pencil Colour and Thickness" << endl;
    cout << "H : Shape Colour" << endl;
    cout << "--- INSTRUCTIONS ---" << endl;
    cout << "Hold LEFT MOUSE BUTTON and drag to draw." << endl;
    cout << "Click the image to place text." << endl;
    cout << "Q : Quit" << endl;
    cout << "========================================" << endl;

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
            pencil_selected = false;
            cout << "Rectangle selected. Drag the mouse to draw." << endl;
        }
       if (is_key_pressed('C') || is_key_pressed('3')){
            selected_shape = 3;
            pencil_selected = false;
            cout << "Circle selected. Drag the mouse to draw." << endl;
        }
         if (is_key_pressed('L') || is_key_pressed('1')){
            selected_shape = 1;
            pencil_selected = false;
            cout << "Line selected. Drag the mouse to draw." << endl;
        }
         if (is_key_pressed('N') || is_key_pressed('4')){
            selected_shape = 4;
            pencil_selected = false;
            cout << "Triangle selected. Drag the mouse to draw." << endl;
        }
        if (is_key_pressed('A') || is_key_pressed('5')){
            selected_shape = 5;
            pencil_selected = false;
            cout << "Arc selected. Drag the mouse to draw." << endl;
        }
        if(is_key_pressed('S')){
            stretch(img);
        }
        if(is_key_pressed('P')){
            scale(img);
        }
        if(is_key_pressed('D')){
            selected_shape = 0;
            pencil_selected = true;
            cout << "Pencil selected. Drag the mouse to draw." << endl;
        }
        if(is_key_pressed('H')){
            if(selected_shape != 0){
            shape_menu();
            }
        else{
             cout << "Please select a shape first!" << endl;
            }
        }
        if(is_key_pressed('K')){
            if(pencil_selected){
                pencil_menu();
            }
            else{
                cout << "Please select Pencil first by pressing D." << endl;
            }
        }
        if(is_key_pressed('X')){
            selected_shape = 0;
            pencil_selected = false;
            cout << "Enter text: ";
            cin >> ws;
            cin.getline(text_message, 100);
            cout << "Enter text size (1-10): ";
            text_size = read_number();
            cout << "Enter red value (0-255): ";
            text_red = read_number();
            cout << "Enter green value (0-255): ";
            text_green = read_number();
            cout << "Enter blue value (0-255): ";
            text_blue = read_number();
            if(text_message[0] == '\0' || text_size < 1 || text_size > 10 || text_red < 0 || text_red > 255 || text_green < 0 || text_green > 255 || text_blue < 0 || text_blue > 255){
                cout << "Invalid text settings!" << endl;
                waiting_for_text_position = false;
            }
            else{
                waiting_for_text_position = true;
                cout << "Now click the Paint window to place your text." << endl;
            }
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
        if(waiting_for_text_position && is_mouse_left_pressed()){
            Position pos = get_mouse_pos();
            text(img, text_message, pos.x, pos.y, text_size, text_red, text_green, text_blue);
            waiting_for_text_position = false;
        }
        if (selected_shape != 0){
            draw_with_mouse(img, 1, shape_red, shape_green, shape_blue, TOOLBAR_HEIGHT);
        }
        if(pencil_selected){
            pencil(img, pencil_red, pencil_green, pencil_blue, pencil_thickness, TOOLBAR_HEIGHT);
        }
        /*
        // is_mouse_left_pressed: true only in the one frame the button goes down
        if (is_mouse_left_pressed()){
            Position pos = get_mouse_pos();
            cout << "Clicked at " << pos.x << ", " << pos.y
                << " after " << get_time() << " seconds\n";
        }
        */
        /*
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
            */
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