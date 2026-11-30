#ifndef PICTURE_H
#define PICTURE_H

struct Picture {
    unsigned char pic[1000][1000][3];
    int W;
    int H;
};

// Required function names (students choose parameters)
void stretch();
void scale();
void crop();
void border();
void frame();
void mirror();
void text();
void shape();
void rectangle();
void circle();
void triangle();
void arc();
void line();
void read_number();
void tint();
void grey();
void red();

#endif // PICTURE_H