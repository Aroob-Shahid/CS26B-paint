#include "picture.h"
#include <iostream>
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
void triangle(Picture& pic, int x1, int y1, int x2, int y2, int x3, int y3, unsigned char red, unsigned char green, unsigned char blue){
    line(pic, x1, y1, x2, y2, red, green, blue);
    line(pic, x2, y2, x3, y3, red, green, blue);
    line(pic, x3, y3, x1, y1, red, green, blue);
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
            while(col < pic.W){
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
void crop(Picture& pic){
    cout << "Enter starting row: ";
    int s_row = read_number();
    cout << "Enter starting column: ";
    int s_col = read_number();
    cout << "Enter ending row: ";
    int e_row = read_number();
    cout << "Enter ending column: ";
    int e_col = read_number();
    if(s_row < 0 || s_col < 0 || e_row >= pic.H || e_col >= pic.W || s_row > e_row || s_col > e_col){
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