// Roll No. BSCS26044
#ifndef PICTURE_H
#define PICTURE_H

struct Picture {
    unsigned char pic[1000][1000][3];
    int W;
    int H;
};
struct Letter {
    char character;
    int pixels[7][5];
};

// Required function names (students choose parameters)
/*

Must implement the following functions. Use your own judgement for deciding arguments and or return type

stretch x
scale x
crop x
border x
frame x
mirror x
text x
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
void stretch(Picture& pic, int width, int height);
void scale(Picture& pic);
void crop(Picture& pic, int s_row, int s_col, int e_row, int e_col);
void border(Picture& pic);
void frame(Picture& pic, int r, int g, int b);
void mirror(Picture& pic, int choice);
void text(Picture& pic, const char message[], int x, int y, int size, int r, int g, int b);
void shape(Picture& pic, int choice, int x1, int y1, int x2, int y2, unsigned char red, unsigned char green, unsigned char blue);
void rectangle(Picture& pic, int s_row, int s_col, int e_row, int e_col, unsigned char red, unsigned char green, unsigned char blue);
void draw_rectangle(Picture& pic);
void circle(Picture& pic, int center_x, int center_y, int radius, unsigned char red, unsigned char green, unsigned char blue);
void draw_circle(Picture& pic);
void triangle(Picture& pic, int x1, int y1, int x2, int y2, int x3, int y3, unsigned char red, unsigned char green, unsigned char blue);
void draw_triangle(Picture& pic);
void arc(Picture& pic, int center_x, int center_y, int radius, unsigned char red, unsigned char green, unsigned char blue);
void line(Picture& pic, int x1, int y1, int x2, int y2, unsigned char red, unsigned char green, unsigned char blue);
void draw_arc(Picture& pic);
void draw_line(Picture& pic);
void tint(Picture& pic, unsigned char red, unsigned char green, unsigned char blue);
void grey(Picture& pic);
void red(Picture& pic); 
bool read_text(const char prompt[], char input[], int max_length, bool digits_only);
int read_number(const char prompt[] = "Enter a number", int min = 0, int max = 1000);
void put_pixel(Picture& pic, int x, int y, unsigned char red, unsigned char green, unsigned char blue);
void draw_with_mouse(Picture& pic, int choice, unsigned char red, unsigned char green, unsigned char blue, int toolbar_height);
bool read_bmp(Picture& pic, const char* filename);
bool write_bmp(Picture& pic, const char* filename);
void pencil(Picture& pic, unsigned char red, unsigned char green, unsigned char blue, int thickness, int toolbar_height);
#endif // PICTURE_H