#include "picture.h"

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