#include "picture.h"
#include "helper.h"
#include <iostream>

int main() {
    Picture img; // You can add any bmp imade in this Picture struct and then display will print that on the console.
    img.W = 400;
    img.H = 300;

    for (int y = 0; y < img.H; ++y) {
        for (int x = 0; x < img.W; ++x) {
            img.pic[y][x][0] = 30;
            img.pic[y][x][1] = 120;
            img.pic[y][x][2] = 220;
        }
    }

    while (display(img, 120)) {
        if (is_mouse_left_down()) {
            Position pos = get_mouse_pos();
            std::cout << "Mouse: " << pos.x << ", " << pos.y << "\n";

            // 5x5 patch (25 pixels around cursor), clamped to image bounds
            for (int dy = -2; dy <= 2; ++dy) {
                for (int dx = -2; dx <= 2; ++dx) {
                    int px = pos.x + dx;
                    int py = pos.y + dy;
                    if (px >= 0 && px < img.W && py >= 0 && py < img.H) {
                        img.pic[py][px][0] = 255;
                        img.pic[py][px][1] = 255;
                        img.pic[py][px][2] = 0;
                    }
                }
            }
        }
    }

    return 0;
}