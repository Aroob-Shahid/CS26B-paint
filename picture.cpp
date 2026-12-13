// Roll No. BSCS26044
#include "picture.h"
#include <iostream>
#include <fstream>
using namespace std;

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
    int col = s_col;
    while(col <= e_col){
        if(s_row >= 0 && s_row < pic.H && col >= 0 && col < pic.W){
            pic.pic[s_row][col][0] = red;
            pic.pic[s_row][col][1] = green;
            pic.pic[s_row][col][2] = blue;
        }
        if(e_row >= 0 && e_row < pic.H && col >= 0 && col < pic.W){
            pic.pic[e_row][col][0] = red;
            pic.pic[e_row][col][1] = green;
            pic.pic[e_row][col][2] = blue;
        }
        col++;
    }
    int row = s_row;
    while(row <= e_row){
        if(row >= 0 && row < pic.H && s_col >= 0 && s_col < pic.W){
           pic.pic[row][s_col][0] = red;
           pic.pic[row][s_col][1] = green;
           pic.pic[row][s_col][2] = blue; 
        }
        if(row >= 0 && row < pic.H && e_col >= 0 && e_col < pic.W){
            pic.pic[row][e_col][0] = red;
            pic.pic[row][e_col][1] = green;
            pic.pic[row][e_col][2] = blue;
        }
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
    if(choice == 1){
        line(pic, x1, y1, x2, y2, red, green, blue);
    }
    else if(choice == 2){
        rectangle(pic, y1, x1, y2, x2, red, green, blue);
    }
    else if(choice == 3){
        int radius = x2 - x1;
        if(radius < 0){
            radius = -radius;
        }
        circle(pic, x1, y1, radius, red, green, blue);
    }
}
void circle(Picture& pic, int center_x, int center_y, int radius, unsigned char red, unsigned char green, unsigned char blue){
    int y = 0;
    while(y < pic.H){
        int x = 0;
        while(x < pic.W){
            int dx = x - center_x;
            int dy = y - center_y;
            int distance = dx * dx + dy * dy;
            int radius_square = radius * radius;
            if(distance >= radius_square - radius && distance <= radius_square + radius){
                pic.pic[y][x][0] = red;
                pic.pic[y][x][1] = green;
                pic.pic[y][x][2] = blue;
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
    int y = center_y - radius;
    while(y <= center_y){
        int x = center_x - radius;
        while(x <= center_x + radius){
            int dx = x - center_x;
            int dy = y - center_y;
            int distance = dx * dx + dy * dy;
            int radius_square = radius * radius;
            if(distance >= radius_square - radius && distance <= radius_square + radius){
                if(x >= 0 && x < pic.W && y >= 0 && y < pic.H){
                    pic.pic[y][x][0] = red;
                    pic.pic[y][x][1] = green;
                    pic.pic[y][x][2] = blue;
                }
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
void line(Picture& pic, int x1, int y1, int x2, int y2, unsigned char red, unsigned char green, unsigned char blue){
    int steps = x2 - x1;
    if(steps < 0){
        steps = -steps;
    }
    int height_steps = y2 - y1;
    if(height_steps < 0){
        height_steps = -height_steps;
    }
    if(height_steps > steps){
        steps = height_steps;
    }
    if(steps == 0){
        if(x1 >= 0 && x1 < pic.W && y1 >= 0 && y1 < pic.H){
            pic.pic[y1][x1][0] = red;
            pic.pic[y1][x1][1] = green;
            pic.pic[y1][x1][2] = blue;
        }
        return;
    }
    int i = 0;
    while(i <= steps){
        int x = x1 + (x2 - x1) * i / steps;
        int y = y1 + (y2 - y1) * i / steps;
        if(x >= 0 && x < pic.W && y >= 0 && y < pic.H){
            pic.pic[y][x][0] = red;
            pic.pic[y][x][1] = green;
            pic.pic[y][x][2] = blue;
        }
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
int read_number(){
    int n;
    cout << "Enter a number: ";
    cin >> n;
    return n;
}
void mirror(Picture& pic){
    cout << " Enter 1: Horizontal or 2: Vertical: ";
    int choice = read_number();

    if(choice == 1){
        int row = 0;
        while(row < pic.H){
            int col = 0;
            while(col < pic.W / 2){
                int invert = pic.W - 1 - col;
                int channel = 0;
                while(channel < 3){
                    unsigned char temp = pic.pic[row][col][channel];
                    pic.pic[row][col][channel] = pic.pic[row][invert][channel];
                    pic.pic[row][invert][channel] = temp;
                    channel++;
                }
                col++;
            }
            row++;
        }
    }
    else if(choice == 2){
        int row = 0;
        while(row < pic.H / 2){
            int invert = pic.H -1 - row;
            int col = 0;
            while(col < pic.W){
                int channel = 0;
                while(channel < 3){
                    unsigned char temp = pic.pic[row][col][channel];
                    pic.pic[row][col][channel] = pic.pic[invert][col][channel];
                    pic.pic[invert][col][channel] = temp;
                    channel++;
                }
                col++;
            }
            row++;
        }
    }
    else{
        cout << "Invalid choice" << endl;
    }
}
void stretch(Picture& pic){
    cout << "Enter width: ";
    int width = read_number();
    cout << "Enter height: ";
    int height = read_number();
    if(width <= 0 || width > 1000 || height <= 0 || height > 1000){
        cout << "Invalid dimensions" << endl;
        return;
    }
    static Picture temp;
    temp.W = width;
    temp.H = height;
    int row = 0;
    while(row < temp.H){
        int col = 0;
        while(col < temp.W){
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
}
void scale(Picture& pic){
    cout << "Enter new width: ";
    int new_width = read_number();
    cout << "Enter new height: ";
    int new_height = read_number();
    if(new_width <= 0 || new_width > 1000 || new_height <= 0 || new_height > 1000)
    {
        cout << "Invalid dimensions" << endl;
        return;
    }
    static Picture temp;
    int row = 0;
    while(row < new_height){
        int col = 0;
        while(col < new_width){
            int old_row = row * pic.H / new_height;
            int old_col = col * pic.W / new_width;
            temp.pic[row][col][0] = pic.pic[old_row][old_col][0];
            temp.pic[row][col][1] = pic.pic[old_row][old_col][1];
            temp.pic[row][col][2] = pic.pic[old_row][old_col][2];
            col++;
        }
        row++;
    }
    pic.W = new_width;
    pic.H = new_height;
    row = 0;
    while(row < pic.H){
        int col = 0;
        while(col < pic.W){
            int color = 0;
            while(color < 3){
                pic.pic[row][col][color] = temp.pic[row][col][color];
                color++;
            }
            col++;
        }
        row++;
    }
}
void crop(Picture& pic){
    cout << "Enter starting row: ";
    int s_row = read_number();
    cout << "Enter starting column: ";
    int s_col = read_number();
    cout << "Enter ending row: ";
    int e_row = read_number();
    cout << "Enter ending column: ";
    int e_col = read_number();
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
}
void border(Picture& pic){
    cout << "Choose border colour: " << endl;
    cout << "1. Red" << endl;
    cout << "2. Green" << endl;
    cout << "3. Blue" << endl;
    cout << "4. Black" << endl;
    cout << "5. White" << endl;
    int choice = read_number();
    cout << "Enter border thickness: ";
    int thickness = read_number();
    if(thickness <= 0){
        cout << "Invalid thickness" << endl;
        return;
    }
    int r = 0, g = 0, b = 0;
    if(choice == 1){
        r = 255;
    }
    else if(choice == 2){
        g = 255;
    }
    else if(choice == 3){
        b = 255;
    }
    else if(choice == 4){
        r = g = b = 0;
    }
    else if(choice == 5){
        r = g = b = 255;
    }
    else{
        cout << "Invalid choice" << endl;
        return;
    }
    int row = 0;
    while(row < pic.H){
        int col = 0;
        while(col < pic.W){
            if(row < thickness || row >= pic.H - thickness || col < thickness || col >= pic.W - thickness){
                pic.pic[row][col][0] = r;
                pic.pic[row][col][1] = g;
                pic.pic[row][col][2] = b;
            }
            col++;
        }
        row++;
    }
}
void frame(Picture& pic){
    cout << "Enter frame thickness: ";
    int thickness = read_number();
    if(thickness <= 0){
        cout << "Invalid thickness" << endl;
        return;
    }
    cout << "Choose frame style: " << endl;
    cout << "1. Single frame" << endl;
    cout << "2. Double frame" << endl;
    cout << "3. Triple frame" << endl;
    int choice = read_number();
    if(choice < 1 || choice > 3){
        cout << "Invalid choice" << endl;
        return;
    }
    int r = 255, g = 255, b = 255;
    int layer = 0;
    while(layer < choice){
        int current_thickness = thickness * (layer + 1);
        if(current_thickness * 2 > pic.W || current_thickness * 2 > pic.H){
            cout << "Frame is too thick" << endl;
            return;
        }
    int row = 0;
    while(row < pic.H){
        int col = 0;
        while(col < pic.W){
            if(row >= current_thickness - thickness && row < current_thickness){
                pic.pic[row][col][0] = r;
                pic.pic[row][col][1] = g;
                pic.pic[row][col][2] = b;
            }
            if(row >= pic.H - current_thickness && row < pic.H - current_thickness + thickness){
                pic.pic[row][col][0] = r;
                pic.pic[row][col][1] = g;
                pic.pic[row][col][2] = b; 
            }
            if(col >= current_thickness - thickness && col < current_thickness){
                pic.pic[row][col][0] = r;
                pic.pic[row][col][1] = g;
                pic.pic[row][col][2] = b;
            }
            if(col >= pic.W - current_thickness && col < pic.W - current_thickness + thickness){
                pic.pic[row][col][0] = r;
                pic.pic[row][col][1] = g;
                pic.pic[row][col][2] = b;
            }
            col++;
        }
        row++;
    }
    layer++;
}
} 
void text(Picture& pic){
    Letter letters[36] ={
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
               {0,1,1,1,0}}}
    };
    char message[100];
    cout << "Enter text(without spacing): ";
    cin >> message;
    cout << "Enter starting X: ";
    int x = read_number();
    cout << "Enter starting Y: ";
    int y = read_number();
    cout << "Enter text size (1-10): ";
    int size = read_number();
    cout << "Enter red value (0-255): ";
    int r = read_number();
    cout << "Enter green value (0-255): ";
    int g = read_number();
    cout << "Enter blue value (0-255): ";
    int b = read_number();
    if(x < 0 || y < 0 || x >= pic.W || y >= pic.H || size < 1 || size > 10 || r < 0 || r > 255 || g < 0 || g > 255 || b < 0 || b > 255){
        cout << "Invalid value" << endl;
        return;
    }
    int char_index = 0;
    int current_x = x;
    while(message[char_index] != '\0'){
        char current_char = message[char_index];
        if(current_char >= 'a' && current_char <= 'z'){
            current_char = current_char - 32;
        }
        if(current_char == ' '){
            current_x = current_x + 6 * size;
            char_index++;
            continue;
        }
        int letter_index = 0;
        while(letter_index < 36 && letters[letter_index].character != current_char){
            letter_index++;
        }
        if(letter_index == 36){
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