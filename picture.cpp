// Roll No. BSCS26044
#include "picture.h"
#include "helper.h"
#include "raylib.h"
#include <iostream>
#include <fstream>
using namespace std;

int border_thickness = 0;
unsigned int get_bmp_value(unsigned char bytes[], int start){
    unsigned int value = 0;
    value = bytes[start];
    value = value | ((unsigned int)bytes[start + 1] << 8);
    value = value | ((unsigned int)bytes[start + 2] << 16);
    value = value | ((unsigned int)bytes[start + 3] << 24);

    return value;
}
bool read_bmp(Picture& pic, const char* filename){
    ifstream file(filename, ios::binary);
    if (!file){
        cout << "Cannot open BMP file!" << endl;
        return false;
    }
    unsigned char header[54];
    file.read((char*)header, 54);
    if (!file || header[0] != 'B' || header[1] != 'M'){
        cout << "Invalid BMP file!" << endl;
        return false;
    }
    unsigned int offset = get_bmp_value(header, 10);
    int width = (int)get_bmp_value(header, 18);
    int height = (int)get_bmp_value(header, 22);
    int bits = header[28] | (header[29] << 8);
    unsigned int compression = get_bmp_value(header, 30);
    if (width <= 0 || width > 1000 || height == 0 || height == -2147483647 - 1){
        cout << "Invalid image dimensions!" << endl;
        return false;
    }
    bool top_down = false;
    if (height < 0){
        top_down = true;
        height = -height;
    }
    if (height > 1000 || bits != 24 || compression != 0){
        cout << "Only uncompressed 24-bit BMP files up to 1000x1000 are supported!" << endl;
        return false;
    }
    int row_size = (width * 3 + 3) / 4 * 4;
    unsigned char row[3004];
    pic.W = width;
    pic.H = height;
    file.seekg(offset, ios::beg);
    int file_row = 0;
    while (file_row < height){
        file.read((char*)row, row_size);
        if (!file){
            cout << "Error reading BMP pixels!" << endl;
            return false;
        }
        int y;
        if (top_down){
            y = file_row;
        }
        else{
            y = height - 1 - file_row;
        }
        int x = 0;
        while (x < width){
            pic.pic[y][x][0] = row[x * 3 + 2];
            pic.pic[y][x][1] = row[x * 3 + 1];
            pic.pic[y][x][2] = row[x * 3];
            x++;
        }
        file_row++;
    }
    file.close();
    cout << "BMP image loaded successfully!" << endl;
    return true;
}
void put_bmp_value(unsigned char bytes[], int start, unsigned int value){
    bytes[start] = value & 255;
    bytes[start + 1] = (value >> 8) & 255;
    bytes[start + 2] = (value >> 16) & 255;
    bytes[start + 3] = (value >> 24) & 255;
}
bool write_bmp(Picture& pic, const char* filename){
    ofstream file(filename, ios::binary);
    if(!file){
        return false;
    }
    int row_size = (pic.W * 3 + 3) / 4 * 4;
    unsigned char header[54] = {'B', 'M'};
    put_bmp_value(header, 2, 54 + row_size * pic.H);
    put_bmp_value(header, 10, 54);
    put_bmp_value(header, 14, 40);
    put_bmp_value(header, 18, pic.W);
    put_bmp_value(header, 22, pic.H);
    header[26] = 1;
    header[28] = 24;
    put_bmp_value(header, 34, row_size * pic.H);
    file.write((char*)header, 54);

    unsigned char row[3004] = {0};
    int y = pic.H - 1;
    while(y >= 0){
        int x = 0;
        while(x < pic.W){
            row[x * 3] = pic.pic[y][x][2];
            row[x * 3 + 1] = pic.pic[y][x][1];
            row[x * 3 + 2] = pic.pic[y][x][0];
            x++;
        }
        file.write((char*)row, row_size);
        y--;
    }
    file.close();
    return !file.fail();
}

void draw_with_mouse(Picture& pic, int choice, unsigned char red, unsigned char green, unsigned char blue, int toolbar_height){
    static bool drawing = false;
    static int start_x = 0;
    static int start_y = 0;
    static Picture backup;
    Position mouse = get_mouse_pos();
    if(is_mouse_left_pressed() && mouse.y >= toolbar_height){
        start_x = mouse.x;
        start_y = mouse.y - toolbar_height;
        if(start_x >= 0 && start_x < pic.W && start_y >= 0 && start_y < pic.H){
            int y = 0;
            while(y < pic.H){
                int x = 0;
                while(x < pic.W){
                    int c = 0;
                    while(c < 3){
                        backup.pic[y][x][c] = pic.pic[y][x][c];
                        c++;
                    }
                    x++;
                }
                y++;
            }
            drawing = true;
        }
    }
    if(drawing && is_mouse_left_down()){
        int current_x = mouse.x;
        int current_y = mouse.y - toolbar_height;
        int y = 0;
        while(y < pic.H){
            int x = 0;
            while(x < pic.W){
                int c = 0;
                while(c < 3){
                    pic.pic[y][x][c] = backup.pic[y][x][c];
                    c++;
                }
                x++;
            }
            y++;
        }
        shape(pic, choice, start_x, start_y, current_x, current_y, red, green, blue);
    }
    if(drawing && !is_mouse_left_down()){
        drawing = false;
    }
}
void grey(Picture& pic){
    int row = 0;
    while(row < pic.H){
        int col = 0;
        while(col < pic.W){
            int average = (pic.pic[row][col][0] + pic.pic[row][col][1] + pic.pic[row][col][2])/3;
            pic.pic[row][col][0] = average;
            pic.pic[row][col][1] = average;
            pic.pic[row][col][2] = average;
            col++;
        }
        row++;
    }
}
void red(Picture& pic){
    int row = 0;
    while(row < pic.H){
        int col = 0;
        while(col < pic.W){
            pic.pic[row][col][1] = 0;
            pic.pic[row][col][2] = 0;
            col++;
         }
         row++;
    }
}
void rectangle(Picture& pic, int s_row, int s_col, int e_row, int e_col, unsigned char red, unsigned char green, unsigned char blue){
    int temp;
    if(s_row > e_row){
        temp = s_row;
        s_row = e_row;
        e_row = temp;
    }
    if(s_col > e_col){
        temp = s_col;
        s_col = e_col;
        e_col = temp;
    }
    int col = s_col;
    while(col <= e_col){
        put_pixel(pic, col, s_row, red, green, blue);
        put_pixel(pic, col, e_row, red, green, blue);
        col++;
    }
    int row = s_row;
    while(row <= e_row){
        put_pixel(pic, s_col, row, red, green, blue);
        put_pixel(pic, e_col, row, red, green, blue);
        row++;
    }
}
void draw_rectangle(Picture& pic){
    cout << "Enter starting X: ";
    int x1 = read_number();
    cout << "Enter starting Y: ";
    int y1 = read_number();
    cout << "Enter ending X: ";
    int x2 = read_number();
    cout << "Enter ending Y: ";
    int y2 = read_number();
    cout << "Enter red value (0-255): ";
    int r = read_number();
    cout << "Enter green value (0-255): ";
    int g = read_number();
    cout << "Enter blue value (0-255): ";
    int b = read_number();
    if(x1 < 0 || x1 >= pic.W || x2 < x1 || x2 >= pic.W || y1 < 0 || y1 >= pic.H || y2 < y1 || y2 >= pic.H || r < 0 || r > 255 || g < 0 || g > 255 || b < 0 || b > 255){
        cout << "Invalid value" << endl;
        return;
    }
    rectangle(pic, y1, x1, y2, x2, (unsigned char)r, (unsigned char)g, (unsigned char)b);
}
void shape(Picture& pic, int choice, int x1, int y1, int x2, int y2, unsigned char red, unsigned char green, unsigned char blue){
    int dx = x2 - x1;
    int dy = y2 - y1;
    int radius_x = dx;
    if(radius_x < 0){
        radius_x = -radius_x;
    }
    int radius_y = dy;
    if(radius_y < 0){
        radius_y = -radius_y;
    }
    if(choice == 1){
        line(pic, x1, y1, x2, y2, red, green, blue);
    }
    else if(choice == 2){
        rectangle(pic, y1, x1, y2, x2, red, green, blue);
    }
    else if(choice == 3){
        int radius = radius_x;
        if(radius_y > radius){
            radius = radius_y;
        }
        circle(pic, x1, y1, radius, red, green, blue);
    }
    else if(choice == 4){
        int left = x1;
        int right = x2;
        int top = y1;
        int bottom = y2;
        if(left > right){
            int temp = left;
            left = right;
            right = temp;
        }
        if(top > bottom){
            int temp = top;
            top = bottom;
            bottom = temp;
        }
        int middle = (left + right) / 2;
        triangle(pic, middle, top, left, bottom, right, bottom, red, green, blue);
    }
    else if(choice == 5){
        int radius = radius_x;
        if(radius_y > radius){
            radius = radius_y;
        }
        arc(pic, x1, y1, radius, red, green, blue);
    }
}
void circle(Picture& pic, int center_x, int center_y, int radius, unsigned char red, unsigned char green, unsigned char blue){
    if(radius < 0){
        radius = -radius;
    }
    int y = center_y - radius;
    while(y <= center_y + radius){
        int x = center_x - radius;
        while(x <= center_x + radius){
            int dx = x - center_x;
            int dy = y - center_y;
            int distance = dx * dx + dy * dy;
            int radius_square = radius * radius;
            if(distance >= radius_square - radius && distance <= radius_square + radius){
                put_pixel(pic, x, y, red, green, blue);
            }
            x++;
        }
        y++;
    }
}
void draw_circle(Picture& pic){
    cout << "Enter center X: ";
    int x = read_number();
    cout << "Enter center Y: ";
    int y = read_number();
    cout << "Enter radius: ";
    int radius = read_number();
    cout << "Enter red value (0 - 255): ";
    int r = read_number();
    cout << "Enter green value (0 - 255): ";
    int g = read_number();
    cout << "Enter blue value (0 - 255): ";
    int b = read_number();
    if(x < 0 || x >= pic.W || y < 0 || y >= pic.H || radius <= 0 || r < 0 || r > 255 || g < 0 || g > 255 || b < 0 || b > 255){
        cout << "Invalid value" << endl;
        return;
    }
    circle(pic, x, y, radius, (unsigned char)r, (unsigned char)g, (unsigned char)b);
}
void triangle(Picture& pic, int x1, int y1, int x2, int y2, int x3, int y3, unsigned char red, unsigned char green, unsigned char blue){
    line(pic, x1, y1, x2, y2, red, green, blue);
    line(pic, x2, y2, x3, y3, red, green, blue);
    line(pic, x3, y3, x1, y1, red, green, blue);
}
void draw_triangle(Picture& pic){
    cout << "Enter first point X: ";
    int x1 = read_number();
    cout << "Enter first point Y: ";
    int y1 = read_number();
    cout << "Enter second point X: ";
    int x2 = read_number();
    cout << "Enter second point Y: ";
    int y2 = read_number();
    cout << "Enter third point X: ";
    int x3 = read_number();
    cout << "Enter third point Y: ";
    int y3 = read_number();
    cout << "Enter red value (0-255): ";
    int r = read_number();
    cout << "Enter green value (0-255): ";
    int g = read_number();
    cout << "Enter blue value (0-255): ";
    int b = read_number();
    if(x1 < 0 || x1 >= pic.W || x2 < 0 || x2 >= pic.W || x3 < 0 || x3 >= pic.W || y1 < 0 || y1 >= pic.H || y2 < 0 || y2 >= pic.H || y3 < 0 || y3 >= pic.H || r < 0 || r > 255 || g < 0 || g > 255 || b < 0 || b > 255){
        cout << "Invalid value" << endl;
        return;
    }
    triangle(pic, x1, y1, x2, y2, x3, y3, (unsigned char)r, (unsigned char)g, (unsigned char)b);
}
void arc(Picture& pic, int center_x, int center_y, int radius, unsigned char red, unsigned char green, unsigned char blue){
    if(radius <= 0){
        return;
    }
    int y = center_y - radius;
    while(y <= center_y){
        int x = center_x - radius;
        while(x <= center_x + radius){
            int dx = x - center_x;
            int dy = y - center_y;
            int distance = dx * dx + dy * dy;
            int radius_square = radius * radius;
            if(distance >= radius_square - radius &&
               distance <= radius_square + radius){
                put_pixel(pic, x, y, red, green, blue);
            }
            x++;
        }
        y++;
    }
}
void draw_arc(Picture& pic){
    cout << "Enter center X: ";
    int x = read_number();
    cout << "Enter center Y: ";
    int y = read_number();
    cout << "Enter radius: ";
    int radius = read_number();
    cout << "Enter red value (0-255): ";
    int r = read_number();
    cout << "Enter green value (0-255): ";
    int g = read_number();
    cout << "Enter blue value (0-255): ";
    int b = read_number();
    if(x < 0 || x >= pic.W || y < 0 || y >= pic.H || radius <= 0 || r < 0 || r > 255 || g < 0 || g > 255 || b < 0 || b > 255){
        cout << "Invalid value" << endl;
        return;
    }
    arc(pic, x, y, radius, (unsigned char)r, (unsigned char)g, (unsigned char)b);
}
void pencil(Picture& pic, unsigned char red, unsigned char green, unsigned char blue, int thickness, int toolbar_height){
    static bool drawing = false;
    static int previous_x = 0;
    static int previous_y = 0;
    Position mouse = get_mouse_pos();
    if(is_mouse_left_pressed() && mouse.y >= toolbar_height){
        int canvas_y = mouse.y - toolbar_height;
        if (mouse.x >= 0 && mouse.x < pic.W && canvas_y >= 0 && canvas_y < pic.H){
            drawing = true;
            previous_x = mouse.x;
            previous_y = canvas_y;
        }
    }
    if(drawing && is_mouse_left_down()){
        int current_x = mouse.x;
        int current_y = mouse.y - toolbar_height;
        if(mouse.y < toolbar_height){
            drawing = false;
            return;
        }
        int dx = current_x - previous_x;
        int dy = current_y - previous_y;
        int steps = dx;
        if(steps < 0){
            steps = -steps;
        }
        int height = dy;
        if(height < 0){
            height = -height;
        }
        if(height > steps){
            steps = height;
        }
        if(steps == 0){
            steps = 1;
        }
        int start = -(thickness / 2);
        int end = start + thickness - 1;
        int i = 0;
        while(i <= steps){
            int x = previous_x + dx * i / steps;
            int y = previous_y + dy * i / steps;
            int brush_y = start;
            while(brush_y <= end){
                int brush_x = start;
                while(brush_x <= end){
                    put_pixel(pic, x + brush_x, y + brush_y, red, green, blue);
                    brush_x++;
                }
                brush_y++;
            }
            i++;
        }
        previous_x = current_x;
        previous_y = current_y;
    }
    if (drawing && !is_mouse_left_down()) {
        drawing = false;
    }
}
void line(Picture& pic, int x1, int y1, int x2, int y2, unsigned char red, unsigned char green, unsigned char blue){
    int dx = x2 - x1;
    int dy = y2 - y1;
    int steps = dx;
    if(steps < 0){
        steps = -steps;
    }
    int height = dy;
    if(height < 0){
        height = -height;
    }
    if(height > steps){
        steps = height;
    }
    if(steps == 0){
    put_pixel(pic, x1, y1, red, green, blue);
    return;
    }
    int i = 0;
    while(i <= steps){
        int x = x1 + dx * i / steps;
        int y = y1 + dy * i / steps;
        put_pixel(pic, x, y, red, green, blue);
        i++;
    }
}
void draw_line(Picture& pic){
    cout << "Enter starting X: ";
    int x1 = read_number();
    cout << "Enter starting Y: ";
    int y1 = read_number();
    cout << "Enter ending X: ";
    int x2 = read_number();
    cout << "Enter ending Y: ";
    int y2 = read_number();
    cout << "Enter red value (0-255): ";
    int r = read_number();
    cout << "Enter green value (0-255): ";
    int g = read_number();
    cout << "Enter blue value (0-255): ";
    int b = read_number();
    if(x1 < 0 || x1 >= pic.W || x2 < 0 || x2 >= pic.W || y1 < 0 || y1 >= pic.H || y2 < 0 || y2 >= pic.H || r < 0 || r > 255 || g < 0 || g > 255 || b < 0 || b > 255){
        cout << "Invalid value" << endl;
        return;
    }
    line(pic, x1, y1, x2, y2, (unsigned char)r, (unsigned char)g, (unsigned char)b);
}
void tint(Picture& pic, unsigned char red, unsigned char green, unsigned char blue){
    int row = 0;
    while(row < pic.H){
        int col = 0;
        while(col < pic.W){
            pic.pic[row][col][0] = (pic.pic[row][col][0] + red) / 2;
            pic.pic[row][col][1] = (pic.pic[row][col][1] + green) / 2;
            pic.pic[row][col][2] = (pic.pic[row][col][2] + blue) / 2;
            col++;
        }
        row++;
    }
}
// Asks for typed input inside the window. Returns false if the user cancels with Esc.
bool read_text(const char prompt[], char input[], int max_length, bool digits_only){
    int length = 0;
    input[0] = '\0';
    while(true){
        BeginDrawing();
        ClearBackground(RAYWHITE);
        DrawText(prompt, 30, 40, 20, DARKBLUE);
        DrawRectangleLines(30, 75, 590, 40, DARKGRAY);
        DrawText(input, 40, 85, 20, BLACK);
        DrawText("Enter = OK     Esc = Cancel", 30, 130, 16, DARKGRAY);
        EndDrawing();

        if(WindowShouldClose() || IsKeyPressed(KEY_ESCAPE)){
            return false;
        }
        int key = GetCharPressed();
        while(key > 0){
            bool digit = key >= '0' && key <= '9';
            bool printable = key >= ' ' && key <= '~';
            if(length < max_length && (digit || (printable && !digits_only))){
                input[length] = (char)key;
                length++;
                input[length] = '\0';
            }
            key = GetCharPressed();
        }
        if(length > 0 && (IsKeyPressed(KEY_BACKSPACE) || IsKeyPressedRepeat(KEY_BACKSPACE))){
            length--;
            input[length] = '\0';
        }
        if(length > 0 && (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_KP_ENTER))){
            return true;
        }
    }
}
// Keeps asking until the number is between min and max. Returns -1 if cancelled.
int read_number(const char prompt[], int min, int max){
    char input[8];
    while(true){
        if(!read_text(TextFormat("%s (%d to %d):", prompt, min, max), input, 6, true)){
            return -1;
        }
        int n = 0;
        int i = 0;
        while(input[i] != '\0'){
            n = n * 10 + (input[i] - '0');
            i++;
        }
        if(n >= min && n <= max){
            return n;
        }
    }
}
void mirror(Picture& pic, int choice)
{
    if (choice == 1)
    {
        int row = 0;

        while (row < pic.H)
        {
            int col = 0;

            while (col < pic.W / 2)
            {
                int opposite = pic.W - 1 - col;
                int c = 0;

                while (c < 3)
                {
                    unsigned char temp = pic.pic[row][col][c];
                    pic.pic[row][col][c] = pic.pic[row][opposite][c];
                    pic.pic[row][opposite][c] = temp;
                    c++;
                }

                col++;
            }

            row++;
        }
    }
    else if (choice == 2)
    {
        int row = 0;

        while (row < pic.H / 2)
        {
            int opposite = pic.H - 1 - row;
            int col = 0;

            while (col < pic.W)
            {
                int c = 0;

                while (c < 3)
                {
                    unsigned char temp = pic.pic[row][col][c];
                    pic.pic[row][col][c] = pic.pic[opposite][col][c];
                    pic.pic[opposite][col][c] = temp;
                    c++;
                }

                col++;
            }

            row++;
        }
    }
}
void stretch(Picture& pic, int width, int height)
{
    if (width <= 0 || width > 1000 ||
        height <= 0 || height > 1000)
    {
        cout << "Invalid dimensions!" << endl;
        return;
    }

    static Picture temp;

    temp.W = width;
    temp.H = height;

    int row = 0;

    while (row < height)
    {
        int col = 0;

        while (col < width)
        {
            int old_row = row * pic.H / height;
            int old_col = col * pic.W / width;

            temp.pic[row][col][0] = pic.pic[old_row][old_col][0];
            temp.pic[row][col][1] = pic.pic[old_row][old_col][1];
            temp.pic[row][col][2] = pic.pic[old_row][old_col][2];

            col++;
        }

        row++;
    }

    pic = temp;
    border_thickness = 0;
}
void scale(Picture& pic){
    int longest = pic.W;
    if(pic.H > longest){
        longest = pic.H;
    }
    int percent = read_number("Scale percent", 1, 100000 / longest);
    if(percent == -1){
        return;
    }
    int new_width = pic.W * percent / 100;
    int new_height = pic.H * percent / 100;
    if(new_width < 1){
        new_width = 1;
    }
    if(new_height < 1){
        new_height = 1;
    }
    stretch(pic, new_width, new_height);
}
void crop(Picture& pic, int s_row, int s_col, int e_row, int e_col){
    if(s_row < 0 || s_row >= pic.H || s_col < 0 || s_col >= pic.W || e_row < 0 || e_row >= pic.H || e_col < 0 || e_col >= pic.W || s_row > e_row || s_col > e_col){      
        cout << "Invalid input for crop" << endl;
        return;
    }
    static Picture temp;
    temp.W = e_col - s_col + 1;
    temp.H = e_row - s_row + 1;
    int row = 0;
    while(row < temp.H){
        int col = 0;
        while(col < temp.W){
            temp.pic[row][col][0] = pic.pic[row + s_row][col + s_col][0];
            temp.pic[row][col][1] = pic.pic[row + s_row][col + s_col][1];
            temp.pic[row][col][2] = pic.pic[row + s_row][col + s_col][2];
            col++;
        }
        row++;
    }
    pic = temp;
    border_thickness = 0;
}
void border(Picture& pic){
    int max_thickness = pic.W / 2;
    if(pic.H / 2 < max_thickness){
        max_thickness = pic.H / 2;
    }
    if(max_thickness < 1){
        return;
    }
    int thickness = read_number("Border thickness", 1, max_thickness);
    if(thickness == -1){
        return;
    }
    border_thickness = thickness;
    int row = 0;
    while(row < pic.H){
        int col = 0;
        while(col < pic.W){
            if(row < border_thickness || row >= pic.H - border_thickness || col < border_thickness || col >= pic.W - border_thickness){
                pic.pic[row][col][0] = 0;
                pic.pic[row][col][1] = 0;
                pic.pic[row][col][2] = 0;
            }
            col++;
        }
        row++;
    }
    cout << "Border created successfully!" << endl;
}
void frame(Picture& pic, int r, int g, int b)
{
    if (border_thickness == 0)
    {
        border(pic);
    }
    if (border_thickness == 0)
    {
        return;
    }

    int row = 0;

    while (row < pic.H)
    {
        int col = 0;

        while (col < pic.W)
        {
            if (row < border_thickness ||
                row >= pic.H - border_thickness ||
                col < border_thickness ||
                col >= pic.W - border_thickness)
            {
                pic.pic[row][col][0] = r;
                pic.pic[row][col][1] = g;
                pic.pic[row][col][2] = b;
            }

            col++;
        }

        row++;
    }
}
void text(Picture& pic, const char message[], int x, int y, int size, int r, int g, int b){
    Letter letters[94] ={
        {'A', {{0,1,1,1,0},
               {1,0,0,0,1},
               {1,0,0,0,1},
               {1,1,1,1,1},
               {1,0,0,0,1},
               {1,0,0,0,1},
               {1,0,0,0,1}}},

        {'B', {{1,1,1,1,0},
               {1,0,0,0,1},
               {1,0,0,0,1},
               {1,1,1,1,0},
               {1,0,0,0,1},
               {1,0,0,0,1},
               {1,1,1,1,0}}},

        {'C', {{0,1,1,1,1},
               {1,0,0,0,0},
               {1,0,0,0,0},
               {1,0,0,0,0},
               {1,0,0,0,0},
               {1,0,0,0,0},
               {0,1,1,1,1}}},

        {'D', {{1,1,1,1,0},
               {1,0,0,0,1},
               {1,0,0,0,1},
               {1,0,0,0,1},
               {1,0,0,0,1},
               {1,0,0,0,1},
               {1,1,1,1,0}}},

        {'E', {{1,1,1,1,1},
               {1,0,0,0,0},
               {1,0,0,0,0},
               {1,1,1,1,0},
               {1,0,0,0,0},
               {1,0,0,0,0},
               {1,1,1,1,1}}},

        {'F', {{1,1,1,1,1},
               {1,0,0,0,0},
               {1,0,0,0,0},
               {1,1,1,1,0},
               {1,0,0,0,0},
               {1,0,0,0,0},
               {1,0,0,0,0}}},

        {'G', {{0,1,1,1,1},
               {1,0,0,0,0},
               {1,0,0,0,0},
               {1,0,1,1,1},
               {1,0,0,0,1},
               {1,0,0,0,1},
               {0,1,1,1,1}}},

        {'H', {{1,0,0,0,1},
               {1,0,0,0,1},
               {1,0,0,0,1},
               {1,1,1,1,1},
               {1,0,0,0,1},
               {1,0,0,0,1},
               {1,0,0,0,1}}},

        {'I', {{1,1,1,1,1},
               {0,0,1,0,0},
               {0,0,1,0,0},
               {0,0,1,0,0},
               {0,0,1,0,0},
               {0,0,1,0,0},
               {1,1,1,1,1}}},

        {'J', {{0,0,0,1,1},
               {0,0,0,0,1},
               {0,0,0,0,1},
               {0,0,0,0,1},
               {1,0,0,0,1},
               {1,0,0,0,1},
               {0,1,1,1,0}}},

        {'K', {{1,0,0,0,1},
               {1,0,0,1,0},
               {1,0,1,0,0},
               {1,1,0,0,0},
               {1,0,1,0,0},
               {1,0,0,1,0},
               {1,0,0,0,1}}},

        {'L', {{1,0,0,0,0},
               {1,0,0,0,0},
               {1,0,0,0,0},
               {1,0,0,0,0},
               {1,0,0,0,0},
               {1,0,0,0,0},
               {1,1,1,1,1}}},

        {'M', {{1,0,0,0,1},
               {1,1,0,1,1},
               {1,0,1,0,1},
               {1,0,1,0,1},
               {1,0,0,0,1},
               {1,0,0,0,1},
               {1,0,0,0,1}}},

        {'N', {{1,0,0,0,1},
               {1,1,0,0,1},
               {1,0,1,0,1},
               {1,0,0,1,1},
               {1,0,0,0,1},
               {1,0,0,0,1},
               {1,0,0,0,1}}},

        {'O', {{0,1,1,1,0},
               {1,0,0,0,1},
               {1,0,0,0,1},
               {1,0,0,0,1},
               {1,0,0,0,1},
               {1,0,0,0,1},
               {0,1,1,1,0}}},

        {'P', {{1,1,1,1,0},
               {1,0,0,0,1},
               {1,0,0,0,1},
               {1,1,1,1,0},
               {1,0,0,0,0},
               {1,0,0,0,0},
               {1,0,0,0,0}}},

        {'Q', {{0,1,1,1,0},
               {1,0,0,0,1},
               {1,0,0,0,1},
               {1,0,0,0,1},
               {1,0,1,0,1},
               {1,0,0,1,0},
               {0,1,1,0,1}}},

        {'R', {{1,1,1,1,0},
               {1,0,0,0,1},
               {1,0,0,0,1},
               {1,1,1,1,0},
               {1,0,1,0,0},
               {1,0,0,1,0},
               {1,0,0,0,1}}},

        {'S', {{0,1,1,1,1},
               {1,0,0,0,0},
               {1,0,0,0,0},
               {0,1,1,1,0},
               {0,0,0,0,1},
               {0,0,0,0,1},
               {1,1,1,1,0}}},

        {'T', {{1,1,1,1,1},
               {0,0,1,0,0},
               {0,0,1,0,0},
               {0,0,1,0,0},
               {0,0,1,0,0},
               {0,0,1,0,0},
               {0,0,1,0,0}}},

        {'U', {{1,0,0,0,1},
               {1,0,0,0,1},
               {1,0,0,0,1},
               {1,0,0,0,1},
               {1,0,0,0,1},
               {1,0,0,0,1},
               {0,1,1,1,0}}},

        {'V', {{1,0,0,0,1},
               {1,0,0,0,1},
               {1,0,0,0,1},
               {1,0,0,0,1},
               {1,0,0,0,1},
               {0,1,0,1,0},
               {0,0,1,0,0}}},

        {'W', {{1,0,0,0,1},
               {1,0,0,0,1},
               {1,0,0,0,1},
               {1,0,1,0,1},
               {1,0,1,0,1},
               {1,1,0,1,1},
               {1,0,0,0,1}}},

        {'X', {{1,0,0,0,1},
               {1,0,0,0,1},
               {0,1,0,1,0},
               {0,0,1,0,0},
               {0,1,0,1,0},
               {1,0,0,0,1},
               {1,0,0,0,1}}},

        {'Y', {{1,0,0,0,1},
               {1,0,0,0,1},
               {0,1,0,1,0},
               {0,0,1,0,0},
               {0,0,1,0,0},
               {0,0,1,0,0},
               {0,0,1,0,0}}},

        {'Z', {{1,1,1,1,1},
               {0,0,0,0,1},
               {0,0,0,1,0},
               {0,0,1,0,0},
               {0,1,0,0,0},
               {1,0,0,0,0},
               {1,1,1,1,1}}},

        {'0', {{0,1,1,1,0},
               {1,0,0,0,1},
               {1,0,0,1,1},
               {1,0,1,0,1},
               {1,1,0,0,1},
               {1,0,0,0,1},
               {0,1,1,1,0}}},

        {'1', {{0,0,1,0,0},
               {0,1,1,0,0},
               {0,0,1,0,0},
               {0,0,1,0,0},
               {0,0,1,0,0},
               {0,0,1,0,0},
               {0,1,1,1,0}}},

        {'2', {{0,1,1,1,0},
               {1,0,0,0,1},
               {0,0,0,0,1},
               {0,0,0,1,0},
               {0,0,1,0,0},
               {0,1,0,0,0},
               {1,1,1,1,1}}},

        {'3', {{1,1,1,1,0},
               {0,0,0,0,1},
               {0,0,0,0,1},
               {0,1,1,1,0},
               {0,0,0,0,1},
               {0,0,0,0,1},
               {1,1,1,1,0}}},

        {'4', {{1,0,0,1,0},
               {1,0,0,1,0},
               {1,0,0,1,0},
               {1,1,1,1,1},
               {0,0,0,1,0},
               {0,0,0,1,0},
               {0,0,0,1,0}}},

        {'5', {{1,1,1,1,1},
               {1,0,0,0,0},
               {1,0,0,0,0},
               {1,1,1,1,0},
               {0,0,0,0,1},
               {0,0,0,0,1},
               {1,1,1,1,0}}},

        {'6', {{0,1,1,1,0},
               {1,0,0,0,0},
               {1,0,0,0,0},
               {1,1,1,1,0},
               {1,0,0,0,1},
               {1,0,0,0,1},
               {0,1,1,1,0}}},

        {'7', {{1,1,1,1,1},
               {0,0,0,0,1},
               {0,0,0,1,0},
               {0,0,1,0,0},
               {0,1,0,0,0},
               {0,1,0,0,0},
               {0,1,0,0,0}}},

        {'8', {{0,1,1,1,0},
               {1,0,0,0,1},
               {1,0,0,0,1},
               {0,1,1,1,0},
               {1,0,0,0,1},
               {1,0,0,0,1},
               {0,1,1,1,0}}},

        {'9', {{0,1,1,1,0},
               {1,0,0,0,1},
               {1,0,0,0,1},
               {0,1,1,1,1},
               {0,0,0,0,1},
               {0,0,0,0,1},
               {0,1,1,1,0}}},

        {'!', {{0,0,1,0,0}, {0,0,1,0,0}, {0,0,1,0,0}, {0,0,1,0,0}, {0,0,1,0,0}, {0,0,0,0,0}, {0,0,1,0,0}}},
        {'"', {{0,1,0,1,0}, {0,1,0,1,0}, {0,1,0,1,0}, {0,0,0,0,0}, {0,0,0,0,0}, {0,0,0,0,0}, {0,0,0,0,0}}},
        {'#', {{0,1,0,1,0}, {0,1,0,1,0}, {1,1,1,1,1}, {0,1,0,1,0}, {1,1,1,1,1}, {0,1,0,1,0}, {0,1,0,1,0}}},
        {'$', {{0,0,1,0,0}, {0,1,1,1,1}, {1,0,1,0,0}, {0,1,1,1,0}, {0,0,1,0,1}, {1,1,1,1,0}, {0,0,1,0,0}}},
        {'%', {{1,1,0,0,0}, {1,1,0,0,1}, {0,0,0,1,0}, {0,0,1,0,0}, {0,1,0,0,0}, {1,0,0,1,1}, {0,0,0,1,1}}},
        {'&', {{0,1,0,0,0}, {1,0,1,0,0}, {1,0,1,0,0}, {0,1,0,0,0}, {1,0,1,0,1}, {1,0,0,1,0}, {0,1,1,0,1}}},
        {'\'', {{0,1,1,0,0}, {0,0,1,0,0}, {0,1,0,0,0}, {0,0,0,0,0}, {0,0,0,0,0}, {0,0,0,0,0}, {0,0,0,0,0}}},
        {'(', {{0,0,0,1,0}, {0,0,1,0,0}, {0,1,0,0,0}, {0,1,0,0,0}, {0,1,0,0,0}, {0,0,1,0,0}, {0,0,0,1,0}}},
        {')', {{0,1,0,0,0}, {0,0,1,0,0}, {0,0,0,1,0}, {0,0,0,1,0}, {0,0,0,1,0}, {0,0,1,0,0}, {0,1,0,0,0}}},
        {'*', {{0,0,1,0,0}, {1,0,1,0,1}, {0,1,1,1,0}, {1,1,1,1,1}, {0,1,1,1,0}, {1,0,1,0,1}, {0,0,1,0,0}}},
        {'+', {{0,0,0,0,0}, {0,0,1,0,0}, {0,0,1,0,0}, {1,1,1,1,1}, {0,0,1,0,0}, {0,0,1,0,0}, {0,0,0,0,0}}},
        {',', {{0,0,0,0,0}, {0,0,0,0,0}, {0,0,0,0,0}, {0,0,0,0,0}, {0,1,1,0,0}, {0,0,1,0,0}, {0,1,0,0,0}}},
        {'-', {{0,0,0,0,0}, {0,0,0,0,0}, {0,0,0,0,0}, {1,1,1,1,1}, {0,0,0,0,0}, {0,0,0,0,0}, {0,0,0,0,0}}},
        {'.', {{0,0,0,0,0}, {0,0,0,0,0}, {0,0,0,0,0}, {0,0,0,0,0}, {0,0,0,0,0}, {0,1,1,0,0}, {0,1,1,0,0}}},
        {'/', {{0,0,0,0,0}, {0,0,0,0,1}, {0,0,0,1,0}, {0,0,1,0,0}, {0,1,0,0,0}, {1,0,0,0,0}, {0,0,0,0,0}}},
        {':', {{0,0,0,0,0}, {0,1,1,0,0}, {0,1,1,0,0}, {0,0,0,0,0}, {0,1,1,0,0}, {0,1,1,0,0}, {0,0,0,0,0}}},
        {';', {{0,0,0,0,0}, {0,1,1,0,0}, {0,1,1,0,0}, {0,0,0,0,0}, {0,1,1,0,0}, {0,0,1,0,0}, {0,1,0,0,0}}},
        {'<', {{0,0,0,1,0}, {0,0,1,0,0}, {0,1,0,0,0}, {1,0,0,0,0}, {0,1,0,0,0}, {0,0,1,0,0}, {0,0,0,1,0}}},
        {'=', {{0,0,0,0,0}, {0,0,0,0,0}, {1,1,1,1,1}, {0,0,0,0,0}, {1,1,1,1,1}, {0,0,0,0,0}, {0,0,0,0,0}}},
        {'>', {{0,1,0,0,0}, {0,0,1,0,0}, {0,0,0,1,0}, {0,0,0,0,1}, {0,0,0,1,0}, {0,0,1,0,0}, {0,1,0,0,0}}},
        {'?', {{0,1,1,1,0}, {1,0,0,0,1}, {0,0,0,0,1}, {0,0,0,1,0}, {0,0,1,0,0}, {0,0,0,0,0}, {0,0,1,0,0}}},
        {'@', {{0,1,1,1,0}, {1,0,0,0,1}, {0,0,0,0,1}, {0,1,1,0,1}, {1,0,1,0,1}, {1,0,1,0,1}, {0,1,1,1,0}}},
        {'[', {{0,1,1,1,0}, {0,1,0,0,0}, {0,1,0,0,0}, {0,1,0,0,0}, {0,1,0,0,0}, {0,1,0,0,0}, {0,1,1,1,0}}},
        {'\\', {{0,0,0,0,0}, {1,0,0,0,0}, {0,1,0,0,0}, {0,0,1,0,0}, {0,0,0,1,0}, {0,0,0,0,1}, {0,0,0,0,0}}},
        {']', {{0,1,1,1,0}, {0,0,0,1,0}, {0,0,0,1,0}, {0,0,0,1,0}, {0,0,0,1,0}, {0,0,0,1,0}, {0,1,1,1,0}}},
        {'^', {{0,0,1,0,0}, {0,1,0,1,0}, {1,0,0,0,1}, {0,0,0,0,0}, {0,0,0,0,0}, {0,0,0,0,0}, {0,0,0,0,0}}},
        {'_', {{0,0,0,0,0}, {0,0,0,0,0}, {0,0,0,0,0}, {0,0,0,0,0}, {0,0,0,0,0}, {0,0,0,0,0}, {1,1,1,1,1}}},
        {'`', {{0,1,0,0,0}, {0,0,1,0,0}, {0,0,0,1,0}, {0,0,0,0,0}, {0,0,0,0,0}, {0,0,0,0,0}, {0,0,0,0,0}}},
        {'a', {{0,0,0,0,0}, {0,0,0,0,0}, {0,1,1,1,0}, {0,0,0,0,1}, {0,1,1,1,1}, {1,0,0,0,1}, {0,1,1,1,1}}},
        {'b', {{1,0,0,0,0}, {1,0,0,0,0}, {1,0,1,1,0}, {1,1,0,0,1}, {1,0,0,0,1}, {1,0,0,0,1}, {1,1,1,1,0}}},
        {'c', {{0,0,0,0,0}, {0,0,0,0,0}, {0,1,1,1,0}, {1,0,0,0,0}, {1,0,0,0,0}, {1,0,0,0,1}, {0,1,1,1,0}}},
        {'d', {{0,0,0,0,1}, {0,0,0,0,1}, {0,1,1,0,1}, {1,0,0,1,1}, {1,0,0,0,1}, {1,0,0,0,1}, {0,1,1,1,1}}},
        {'e', {{0,0,0,0,0}, {0,0,0,0,0}, {0,1,1,1,0}, {1,0,0,0,1}, {1,1,1,1,1}, {1,0,0,0,0}, {0,1,1,1,0}}},
        {'f', {{0,0,1,1,0}, {0,1,0,0,1}, {0,1,0,0,0}, {1,1,1,0,0}, {0,1,0,0,0}, {0,1,0,0,0}, {0,1,0,0,0}}},
        {'g', {{0,0,0,0,0}, {0,1,1,1,1}, {1,0,0,0,1}, {1,0,0,0,1}, {0,1,1,1,1}, {0,0,0,0,1}, {0,1,1,1,0}}},
        {'h', {{1,0,0,0,0}, {1,0,0,0,0}, {1,0,1,1,0}, {1,1,0,0,1}, {1,0,0,0,1}, {1,0,0,0,1}, {1,0,0,0,1}}},
        {'i', {{0,0,1,0,0}, {0,0,0,0,0}, {0,1,1,0,0}, {0,0,1,0,0}, {0,0,1,0,0}, {0,0,1,0,0}, {0,1,1,1,0}}},
        {'j', {{0,0,0,1,0}, {0,0,0,0,0}, {0,0,1,1,0}, {0,0,0,1,0}, {0,0,0,1,0}, {1,0,0,1,0}, {0,1,1,0,0}}},
        {'k', {{1,0,0,0,0}, {1,0,0,0,0}, {1,0,0,1,0}, {1,0,1,0,0}, {1,1,0,0,0}, {1,0,1,0,0}, {1,0,0,1,0}}},
        {'l', {{0,1,1,0,0}, {0,0,1,0,0}, {0,0,1,0,0}, {0,0,1,0,0}, {0,0,1,0,0}, {0,0,1,0,0}, {0,1,1,1,0}}},
        {'m', {{0,0,0,0,0}, {0,0,0,0,0}, {1,1,0,1,0}, {1,0,1,0,1}, {1,0,1,0,1}, {1,0,0,0,1}, {1,0,0,0,1}}},
        {'n', {{0,0,0,0,0}, {0,0,0,0,0}, {1,0,1,1,0}, {1,1,0,0,1}, {1,0,0,0,1}, {1,0,0,0,1}, {1,0,0,0,1}}},
        {'o', {{0,0,0,0,0}, {0,0,0,0,0}, {0,1,1,1,0}, {1,0,0,0,1}, {1,0,0,0,1}, {1,0,0,0,1}, {0,1,1,1,0}}},
        {'p', {{0,0,0,0,0}, {0,0,0,0,0}, {1,1,1,1,0}, {1,0,0,0,1}, {1,1,1,1,0}, {1,0,0,0,0}, {1,0,0,0,0}}},
        {'q', {{0,0,0,0,0}, {0,0,0,0,0}, {0,1,1,0,1}, {1,0,0,1,1}, {0,1,1,1,1}, {0,0,0,0,1}, {0,0,0,0,1}}},
        {'r', {{0,0,0,0,0}, {0,0,0,0,0}, {1,0,1,1,0}, {1,1,0,0,1}, {1,0,0,0,0}, {1,0,0,0,0}, {1,0,0,0,0}}},
        {'s', {{0,0,0,0,0}, {0,0,0,0,0}, {0,1,1,1,0}, {1,0,0,0,0}, {0,1,1,1,0}, {0,0,0,0,1}, {1,1,1,1,0}}},
        {'t', {{0,1,0,0,0}, {0,1,0,0,0}, {1,1,1,0,0}, {0,1,0,0,0}, {0,1,0,0,0}, {0,1,0,0,1}, {0,0,1,1,0}}},
        {'u', {{0,0,0,0,0}, {0,0,0,0,0}, {1,0,0,0,1}, {1,0,0,0,1}, {1,0,0,0,1}, {1,0,0,1,1}, {0,1,1,0,1}}},
        {'v', {{0,0,0,0,0}, {0,0,0,0,0}, {1,0,0,0,1}, {1,0,0,0,1}, {1,0,0,0,1}, {0,1,0,1,0}, {0,0,1,0,0}}},
        {'w', {{0,0,0,0,0}, {0,0,0,0,0}, {1,0,0,0,1}, {1,0,0,0,1}, {1,0,1,0,1}, {1,0,1,0,1}, {0,1,0,1,0}}},
        {'x', {{0,0,0,0,0}, {0,0,0,0,0}, {1,0,0,0,1}, {0,1,0,1,0}, {0,0,1,0,0}, {0,1,0,1,0}, {1,0,0,0,1}}},
        {'y', {{0,0,0,0,0}, {0,0,0,0,0}, {1,0,0,0,1}, {1,0,0,0,1}, {0,1,1,1,1}, {0,0,0,0,1}, {0,1,1,1,0}}},
        {'z', {{0,0,0,0,0}, {0,0,0,0,0}, {1,1,1,1,1}, {0,0,0,1,0}, {0,0,1,0,0}, {0,1,0,0,0}, {1,1,1,1,1}}},
        {'{', {{0,0,0,1,0}, {0,0,1,0,0}, {0,0,1,0,0}, {0,1,0,0,0}, {0,0,1,0,0}, {0,0,1,0,0}, {0,0,0,1,0}}},
        {'|', {{0,0,1,0,0}, {0,0,1,0,0}, {0,0,1,0,0}, {0,0,1,0,0}, {0,0,1,0,0}, {0,0,1,0,0}, {0,0,1,0,0}}},
        {'}', {{0,1,0,0,0}, {0,0,1,0,0}, {0,0,1,0,0}, {0,0,0,1,0}, {0,0,1,0,0}, {0,0,1,0,0}, {0,1,0,0,0}}},
        {'~', {{0,0,0,0,0}, {0,0,0,0,0}, {0,1,0,0,0}, {1,0,1,0,1}, {0,0,0,1,0}, {0,0,0,0,0}, {0,0,0,0,0}}}
    };
    if(message[0] == '\0' || x < 0 || y < 0 || x >= pic.W || y >= pic.H || size < 1 || size > 10 || r < 0 || r > 255 || g < 0 || g > 255 || b < 0 || b > 255){
    cout << "Invalid value" << endl;
    return;
}
    int char_index = 0;
    int current_x = x;
    while(message[char_index] != '\0'){
        char current_char = message[char_index];
        if(current_char == ' '){
            current_x = current_x + 6 * size;
            char_index++;
            continue;
        }
        int letter_index = 0;
        while(letter_index < 94 && letters[letter_index].character != current_char){
            letter_index++;
        }
        if(letter_index == 94){
            cout << "Unsupported character" << endl;
            return;
        }
        int row = 0;
        while(row < 7){
            int col = 0;
            while(col < 5){
                if(letters[letter_index].pixels[row][col] == 1){
                    int dy = 0;
                    while(dy < size){
                        int dx = 0;
                        while(dx < size){
                            int draw_x = current_x + col * size + dx;
                            int draw_y = y + row * size + dy;
                            if(draw_x >= 0 && draw_x < pic.W &&
                               draw_y >= 0 && draw_y < pic.H){
                                pic.pic[draw_y][draw_x][0] = r;
                                pic.pic[draw_y][draw_x][1] = g;
                                pic.pic[draw_y][draw_x][2] = b;
                            }
                            dx++;
                        }
                        dy++;
                    }
                }
                col++;
            }
            row++;
        }
        current_x = current_x + 6 * size;
        char_index++;
    }
    cout << "Text added successfully!" << endl;
}
void put_pixel(Picture& pic, int x, int y,
               unsigned char red, unsigned char green, unsigned char blue){

    if(x >= 0 && x < pic.W && y >= 0 && y < pic.H){
        pic.pic[y][x][0] = red;
        pic.pic[y][x][1] = green;
        pic.pic[y][x][2] = blue;
    }
}