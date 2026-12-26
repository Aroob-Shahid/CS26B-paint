// Roll No. BSCS26044
// Build and Run
// g++ paint.cpp picture.cpp helper.cpp -o paint_app.exe -IC:/raylib/raylib/src -LC:/raylib/raylib/src -lraylib -lopengl32 -lgdi32 -lwinmm
// ./paint_app.exe
#include "picture.h"
#include "helper.h"
#include "raylib.h"
#include <iostream>
#include <fstream>
using namespace std;
Picture img; 
extern int border_thickness; // defined in picture.cpp
bool pencil_selected = false;
unsigned char pencil_red = 255;
unsigned char pencil_green = 255;
unsigned char pencil_blue = 255;
int pencil_thickness = 1;
unsigned char shape_red = 255;
unsigned char shape_green = 255;
unsigned char shape_blue = 255;
float zoom = 1.0f;
float scroll_x = 0;
float scroll_y = 0;
const int UNDO_STEPS = 10;
Picture history[UNDO_STEPS];
Picture last_picture;
int undo_count = 0;
int undo_next = 0;
const int TOOLBAR_HEIGHT = 215;
const int CROP_TOOL = 6;
const int TEXT_TOOL = 7;
void copy_picture_to_buffer(Picture& pic, unsigned char buffer[]){
    int y = 0;
    while(y < pic.H){
        int x = 0;
        while (x < pic.W){
            int index = (y * pic.W + x) * 3;
            buffer[index] = pic.pic[y][x][0];
            buffer[index + 1] = pic.pic[y][x][1];
            buffer[index + 2] = pic.pic[y][x][2];
            x++;
        }
        y++;
    }
}
bool guiButton(int x, int y, int width, int height, const char* label, bool selected = false){
    Rectangle button = {
        (float)x,
        (float)y,
        (float)width,
        (float)height
    };
    bool hover = CheckCollisionPointRec(GetMousePosition(), button);
    Color buttonColor = LIGHTGRAY;
    if (selected)
        buttonColor = SKYBLUE;
    else if (hover)
        buttonColor = GRAY;
    DrawRectangleRec(button, buttonColor);
    DrawRectangleLines(x, y, width, height, DARKGRAY);
    int textWidth = MeasureText(label, 16);
    DrawText(label, x + (width - textWidth) / 2, y + (height - 16) / 2, 16, BLACK);
    return hover && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
}
bool mouse_to_image(int& image_x, int& image_y){
    Vector2 mouse = GetMousePosition();
    if (mouse.y < TOOLBAR_HEIGHT)
        return false;
    image_x = (int)((mouse.x + scroll_x) / zoom);
    image_y = (int)((mouse.y - TOOLBAR_HEIGHT + scroll_y) / zoom);
    if (image_x < 0 || image_x >= img.W || image_y < 0 || image_y >= img.H)
        return false;

    return true;
}
void restore_picture(Picture& pic, Picture& backup){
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
} 
void draw_shape_zoomed(Picture& pic, int choice){
    static bool drawing = false;
    static int start_x = 0;
    static int start_y = 0;
    static Picture backup;
    int x, y;
    if(IsMouseButtonPressed(MOUSE_BUTTON_LEFT)){
        if(mouse_to_image(x, y)){
            drawing = true;
            start_x = x;
            start_y = y;
            int row = 0;
            while(row < pic.H){
                int col = 0;
                while(col < pic.W){
                    int c = 0;
                    while(c < 3){
                        backup.pic[row][col][c] = pic.pic[row][col][c];
                        c++;
                    }
                    col++;
                }
                row++;
            }
        }
    }
    if(drawing && (IsMouseButtonDown(MOUSE_BUTTON_LEFT) || IsMouseButtonReleased(MOUSE_BUTTON_LEFT))){
        Vector2 mouse = GetMousePosition();
        int end_x = (int)((mouse.x + scroll_x) / zoom);
        int end_y = (int)((mouse.y - TOOLBAR_HEIGHT + scroll_y) / zoom);
        if (end_x < 0)
            end_x = 0;

        if (end_x >= pic.W)
            end_x = pic.W - 1;

        if (end_y < 0)
            end_y = 0;

        if (end_y >= pic.H)
            end_y = pic.H - 1;

        restore_picture(pic, backup);
        if(choice == CROP_TOOL){
            if(IsMouseButtonDown(MOUSE_BUTTON_LEFT)){
                rectangle(pic, start_y, start_x, end_y, end_x, 255, 0, 0);
            }
            else if(start_x != end_x && start_y != end_y){
                int left = start_x < end_x ? start_x : end_x;
                int right = start_x < end_x ? end_x : start_x;
                int top = start_y < end_y ? start_y : end_y;
                int bottom = start_y < end_y ? end_y : start_y;
                crop(pic, top, left, bottom, right);
            }
        }
        else{
            shape(pic, choice, start_x, start_y, end_x, end_y, shape_red, shape_green, shape_blue);
        }
        if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT))
            drawing = false;
    }
}
void draw_pencil_zoomed(Picture& pic){
    static bool drawing = false;
    static int previous_x = 0;
    static int previous_y = 0;
    int x, y;
    if(IsMouseButtonPressed(MOUSE_BUTTON_LEFT)){
        if(mouse_to_image(x, y)){
            drawing = true;
            previous_x = x;
            previous_y = y;
        }
    }
    if(drawing && IsMouseButtonDown(MOUSE_BUTTON_LEFT)){
        if(mouse_to_image(x, y)){
            line(pic, previous_x, previous_y, x, y, pencil_red, pencil_green, pencil_blue);
            int radius = pencil_thickness / 2;
            int brush_y = y - radius;
            while(brush_y <= y + radius){
                int brush_x = x - radius;
                while(brush_x <= x + radius){
                    put_pixel(pic, brush_x, brush_y, pencil_red, pencil_green, pencil_blue);
                    brush_x++;
                }
                brush_y++;
            }
            previous_x = x;
            previous_y = y;
        }
    }
    if(IsMouseButtonReleased(MOUSE_BUTTON_LEFT))
        drawing = false;
}
void add_text(Picture& pic, int x, int y){
    char message[41];
    if(!read_text("Text to add:", message, 40, false))
        return;
    int size = read_number("Text size", 1, 10);
    if(size == -1)
        return;
    text(pic, message, x, y, size, shape_red, shape_green, shape_blue);
}
bool same_picture(Picture& a, Picture& b){
    if(a.W != b.W || a.H != b.H)
        return false;
    int y = 0;
    while(y < a.H){
        int x = 0;
        while(x < a.W){
            if(a.pic[y][x][0] != b.pic[y][x][0] || a.pic[y][x][1] != b.pic[y][x][1] || a.pic[y][x][2] != b.pic[y][x][2])
                return false;
            x++;
        }
        y++;
    }
    return true;
}
// Stores the previous picture whenever an edit is finished, so every tool can be undone.
void remember_changes(Picture& pic){
    if(IsMouseButtonDown(MOUSE_BUTTON_LEFT) || same_picture(pic, last_picture))
        return;
    history[undo_next] = last_picture;
    undo_next = (undo_next + 1) % UNDO_STEPS;
    if(undo_count < UNDO_STEPS)
        undo_count++;
    last_picture = pic;
}
void undo(Picture& pic){
    if(undo_count == 0)
        return;
    undo_next = (undo_next + UNDO_STEPS - 1) % UNDO_STEPS;
    undo_count--;
    pic = history[undo_next];
    last_picture = pic;
    border_thickness = 0; // the border may be gone, so frame must ask again
}
void save_picture(Picture& pic){
    char name[41];
    const char* prompt = "Save as (name without .bmp):";
    while(read_text(prompt, name, 40, false)){
        const char* filename = TextFormat("%s.bmp", name);
        if(ifstream(filename)){
            prompt = "That file already exists. Use another name:";
        }
        else if(write_bmp(pic, filename)){
            SetWindowTitle(TextFormat("PAINT APPLICATION - saved as %s", filename));
            return;
        }
        else{
            prompt = "Could not save that file. Use another name:";
        }
    }
}
void update_scroll(){
    Vector2 wheel = GetMouseWheelMoveV();
    scroll_x -= wheel.x * 30;
    scroll_y -= wheel.y * 30;
    if(IsKeyDown(KEY_LEFT))
        scroll_x -= 10;
    if(IsKeyDown(KEY_RIGHT))
        scroll_x += 10;
    if(IsKeyDown(KEY_UP))
        scroll_y -= 10;
    if(IsKeyDown(KEY_DOWN))
        scroll_y += 10;

    float max_x = img.W * zoom - GetScreenWidth();
    float max_y = img.H * zoom - (GetScreenHeight() - TOOLBAR_HEIGHT);
    if(scroll_x > max_x)
        scroll_x = max_x;
    if(scroll_y > max_y)
        scroll_y = max_y;
    if(scroll_x < 0)
        scroll_x = 0;
    if(scroll_y < 0)
        scroll_y = 0;
}
void stretch_picture(Picture& pic){
    int width = read_number("New width", 1, 1000);
    if(width == -1)
        return;
    int height = read_number("New height", 1, 1000);
    if(height == -1)
        return;
    stretch(pic, width, height);
}
void update_zoom_slider(){
    int slider_x = 110;
    int slider_y = 145;
    int slider_width = 220;
    Rectangle slider_area = {
        (float)slider_x,
        (float)(slider_y - 15),
        (float)slider_width,
        30
    };
    Vector2 mouse = GetMousePosition();
    if(IsMouseButtonDown(MOUSE_BUTTON_LEFT) && CheckCollisionPointRec(mouse, slider_area)){
        float position = (mouse.x - slider_x) / slider_width;
        if (position < 0)
            position = 0;

        if (position > 1)
            position = 1;

        zoom = 0.1f + position * 1.9f;
    }
}
void draw_zoom_slider(){
    int slider_x = 110;
    int slider_y = 145;
    int slider_width = 220;
    DrawText("ZOOM:", 15, 135, 16, DARKGRAY);
    DrawRectangle(slider_x, slider_y, slider_width, 5, GRAY);
    int knob_x = slider_x + (int)(((zoom - 0.1f) / 1.9f) * slider_width);
    DrawCircle(knob_x, slider_y + 2, 9, BLUE);
    DrawText(
        TextFormat("%d%%", (int)(zoom * 100)), 350, 137, 18, DARKBLUE);
}
int main(){
    if(!read_bmp(img, "test.bmp")){
        cout << "Could not load test.bmp!" << endl;
        return 1;
    }
    last_picture = img;
    int window_width = img.W;
    if(window_width < 650)
        window_width = 650;

    if(window_width > 1000)
        window_width = 1000;

    int window_height = img.H + TOOLBAR_HEIGHT;
    if(window_height > 1000)
        window_height = 1000;
    SetConfigFlags(FLAG_WINDOW_RESIZABLE);
    InitWindow(window_width, window_height, "PAINT APPLICATION");
    SetWindowMinSize(650, 300);
    SetTargetFPS(60);
    SetExitKey(KEY_NULL); // Esc cancels typing, so it must not close the window
    static unsigned char packed_pixels[1000 * 1000 * 3];
    copy_picture_to_buffer(img, packed_pixels);
    Image canvas_image = {
        packed_pixels,
        img.W,
        img.H,
        1,
        PIXELFORMAT_UNCOMPRESSED_R8G8B8
    };
    Texture2D canvas_texture = LoadTextureFromImage(canvas_image);
    int selected_shape = 0;
    Color colours[8] =
    {
        WHITE,
        BLACK,
        RED,
        GREEN,
        BLUE,
        YELLOW,
        SKYBLUE,
        MAGENTA
    };
    while(!WindowShouldClose()){
        int current_width = GetScreenWidth();
        int current_height = GetScreenHeight();
        if(current_width > 1000 || current_height > 1000){
            int new_width = current_width;
            int new_height = current_height;
            if (new_width > 1000)
                new_width = 1000;

            if (new_height > 1000)
                new_height = 1000;

            SetWindowSize(new_width, new_height);
        }
        if(IsKeyPressed(KEY_G)){
            grey(img);
        }
        if(IsKeyPressed(KEY_R)){
            red(img);
        }
        if(IsKeyPressed(KEY_T)){
            tint(img, 255, 150, 100);
        }
        if(IsKeyPressed(KEY_E)){
            selected_shape = 2;
            pencil_selected = false;
        }
        if(IsKeyPressed(KEY_C)){
            selected_shape = 3;
            pencil_selected = false;
        }
        if(IsKeyPressed(KEY_L)){
            selected_shape = 1;
            pencil_selected = false;
        }
        if(IsKeyPressed(KEY_N)){
            selected_shape = 4;
            pencil_selected = false;
        }
        if(IsKeyPressed(KEY_A)){
            selected_shape = 5;
            pencil_selected = false;
        }
        update_zoom_slider();
        update_scroll();
        int text_x, text_y;
        bool place_text = selected_shape == TEXT_TOOL && IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && mouse_to_image(text_x, text_y);
        if(selected_shape != 0 && selected_shape != TEXT_TOOL){
            draw_shape_zoomed(img, selected_shape);
        }
        if(pencil_selected){
            draw_pencil_zoomed(img);
        }
        // Must run before EndDrawing, which updates the mouse state.
        remember_changes(img);
        copy_picture_to_buffer(img, packed_pixels);
        if(canvas_texture.width != img.W || canvas_texture.height != img.H){
            UnloadTexture(canvas_texture);
            canvas_image.width = img.W;
            canvas_image.height = img.H;
            canvas_texture = LoadTextureFromImage(canvas_image);
        }
        UpdateTexture(canvas_texture, packed_pixels);
        BeginDrawing();
        ClearBackground(RAYWHITE);
        DrawRectangle(0, 0, GetScreenWidth(), TOOLBAR_HEIGHT, Color{210, 220, 235, 255});
        DrawText("PAINT APPLICATION", 15, 10, 24, DARKBLUE);
        DrawText("Scroll or arrow keys = move picture", 330, 15, 15, DARKGRAY);
        DrawText("TOOLS:", 15, 48, 17, DARKGRAY);
        if(guiButton(85, 42, 75, 32, "Rectangle", selected_shape == 2)){
            selected_shape = 2;
            pencil_selected = false;
        }
        if(guiButton(165, 42, 65, 32, "Circle", selected_shape == 3)){
            selected_shape = 3;
            pencil_selected = false;
        }
        if(guiButton(235, 42, 60, 32, "Line", selected_shape == 1)){
            selected_shape = 1;
            pencil_selected = false;
        }
        if(guiButton(300, 42, 75, 32, "Triangle", selected_shape == 4)){
            selected_shape = 4;
            pencil_selected = false;
        }
        if(guiButton(380, 42, 60, 32, "Arc", selected_shape == 5)){
            selected_shape = 5;
            pencil_selected = false;
        }
        if(guiButton(445, 42, 75, 32, "Pencil", pencil_selected)){
            pencil_selected = true;
            selected_shape = 0;
        }
        if(guiButton(525, 42, 55, 32, "Text", selected_shape == TEXT_TOOL)){
            selected_shape = TEXT_TOOL;
            pencil_selected = false;
        }
        if(guiButton(585, 42, 55, 32, "Crop", selected_shape == CROP_TOOL)){
            selected_shape = CROP_TOOL;
            pencil_selected = false;
        }
        DrawText("EDIT:", 15, 176, 17, DARKGRAY);
        bool mirror_h_clicked = guiButton(85, 170, 80, 32, "Mirror H");
        bool mirror_v_clicked = guiButton(170, 170, 80, 32, "Mirror V");
        bool border_clicked = guiButton(255, 170, 70, 32, "Border");
        bool frame_clicked = guiButton(330, 170, 70, 32, "Frame");
        bool stretch_clicked = guiButton(405, 170, 75, 32, "Stretch");
        bool scale_clicked = guiButton(485, 170, 65, 32, "Scale");
        DrawText("COLOURS:", 15, 95, 17, DARKGRAY);
        int i = 0;
        while(i < 8){
            int x = 110 + i * 35;
            DrawRectangle(x, 90, 28, 28, colours[i]);
            DrawRectangleLines(x, 90, 28, 28, DARKGRAY);
            Rectangle colour_button = {
                (float)x,
                90,
                28,
                28
            };
            if(CheckCollisionPointRec(GetMousePosition(), colour_button) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)){
                pencil_red = colours[i].r;
                pencil_green = colours[i].g;
                pencil_blue = colours[i].b;

                shape_red = colours[i].r;
                shape_green = colours[i].g;
                shape_blue = colours[i].b;
            }
            i++;
        }
        DrawText("G = Grey | R = Red | T = Tint", 430, 96, 15, DARKGRAY);
        draw_zoom_slider();
        bool undo_clicked = guiButton(430, 130, 60, 32, "Undo") || (IsKeyPressed(KEY_Z) && !IsMouseButtonDown(MOUSE_BUTTON_LEFT));
        bool save_clicked = guiButton(495, 130, 60, 32, "Save") || IsKeyPressed(KEY_S);
        BeginScissorMode(0, TOOLBAR_HEIGHT, GetScreenWidth(), GetScreenHeight() - TOOLBAR_HEIGHT);
        Rectangle source = {
            0,
            0,
            (float)img.W,
            (float)img.H
        };
        Rectangle destination = {
            -scroll_x,
            TOOLBAR_HEIGHT - scroll_y,
            img.W * zoom,
            img.H * zoom
        };
        Vector2 origin = {0, 0};
        DrawTexturePro(canvas_texture, source, destination, origin, 0, WHITE);
        EndScissorMode();
        EndDrawing();

        // These may open a typing screen, which draws its own frames, so they run after EndDrawing.
        if(place_text)
            add_text(img, text_x, text_y);
        if(mirror_h_clicked)
            mirror(img, 1);
        if(mirror_v_clicked)
            mirror(img, 2);
        if(border_clicked)
            border(img);
        if(frame_clicked)
            frame(img, shape_red, shape_green, shape_blue);
        if(stretch_clicked)
            stretch_picture(img);
        if(scale_clicked)
            scale(img);
        if(save_clicked)
            save_picture(img);
        if(undo_clicked)
            undo(img);
    }
    UnloadTexture(canvas_texture);
    CloseWindow();
    return 0;
}