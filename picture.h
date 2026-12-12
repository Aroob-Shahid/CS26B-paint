#ifndef PICTURE_H
#define PICTURE_H

struct Picture {
    unsigned char pic[1000][1000][3];
    int W;
    int H;
};

// Required function names (students choose parameters)
/*

Must implement the following functions. Use your own judgement for deciding arguments and or return type

stretch x
scale
crop x
border x
frame x
mirror x
text
shape x
rectangle x
circle x
triangle x
arc x
line x
read_number x
tint x
grey x
red x

*/
void stretch(Picture& pic);
void scale(Picture& pic);
void crop(Picture& pic);
void border(Picture& pic);
void frame(Picture& pic);
void mirror(Picture& pic);
void shape(Picture& pic, int choice, int x1, int y1, int x2, int y2, unsigned char red, unsigned char green, unsigned char blue);
void rectangle(Picture& pic, int s_row, int s_col, int e_row, int e_col, unsigned char red, unsigned char green, unsigned char blue);
void circle(Picture& pic, int center_x, int center_y, int radius, unsigned char red, unsigned char green, unsigned char blue);
void triangle(Picture& pic, int x1, int y1, int x2, int y2, int x3, int y3, unsigned char red, unsigned char green, unsigned char blue);
void arc(Picture& pic, int center_x, int center_y, int radius, unsigned char red, unsigned char green, unsigned char blue);
void line(Picture& pic, int x1, int y1, int x2, int y2, unsigned char red, unsigned char green, unsigned char blue);
void tint(Picture& pic, unsigned char red, unsigned char green, unsigned char blue);
void grey(Picture& pic);
void red(Picture& pic); 
int read_number();

#endif // PICTURE_H