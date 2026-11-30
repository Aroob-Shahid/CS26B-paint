#include "helper.h"
#include "raylib.h"
#include <vector>

static bool g_window_open = false;
static int g_fps = 60;
static Texture2D g_texture = { 0 };
static std::vector<Color> g_pixels;

static int clamp_int(int val, int lo, int hi) {
    if (val < lo) return lo;
    if (val > hi) return hi;
    return val;
}

static void sync_texture(const Picture& img) {
    int w = clamp_int(img.W, 1, 1000);
    int h = clamp_int(img.H, 1, 1000);

    g_pixels.resize(static_cast<size_t>(w) * static_cast<size_t>(h));
    for (int y = 0; y < h; ++y) {
        for (int x = 0; x < w; ++x) {
            unsigned char r = img.pic[y][x][0];
            unsigned char g = img.pic[y][x][1];
            unsigned char b = img.pic[y][x][2];
            g_pixels[y * w + x] = Color{ r, g, b, 255 };
        }
    }

    if (g_texture.id != 0) {
        UnloadTexture(g_texture);
        g_texture.id = 0;
    }

    Image ray_img = { 0 };
    ray_img.data = g_pixels.data();
    ray_img.width = w;
    ray_img.height = h;
    ray_img.mipmaps = 1;
    ray_img.format = PIXELFORMAT_UNCOMPRESSED_R8G8B8A8;

    g_texture = LoadTextureFromImage(ray_img);
}

bool display(Picture& img, int fps) {
    int w = clamp_int(img.W, 100, 1000);
    int h = clamp_int(img.H, 100, 1000);

    if (!g_window_open) {
        InitWindow(w, h, "Paint Canvas");
        if (fps > 0) {
            g_fps = fps;
        }
        else {
            g_fps = 60;
        }
        SetTargetFPS(g_fps);
        g_window_open = true;
    }
    else if (fps > 0 && fps != g_fps) {
        g_fps = fps;
        SetTargetFPS(g_fps);
    }

    if (WindowShouldClose()) {
        close_display();
        return false;
    }

    sync_texture(img);

    BeginDrawing();
    ClearBackground(RAYWHITE);
    if (g_texture.id != 0) {
        DrawTexture(g_texture, 0, 0, WHITE);
    }
    EndDrawing();

    return !WindowShouldClose();
}

void close_display() {
    if (!g_window_open) return;
    if (g_texture.id != 0) {
        UnloadTexture(g_texture);
        g_texture.id = 0;
    }
    CloseWindow();
    g_window_open = false;
}

int get_mouse_x() {
    if (g_window_open) {
        return GetMouseX();
    }
    return 0;
}

int get_mouse_y() {
    if (g_window_open) {
        return GetMouseY();
    }
    return 0;
}

bool is_mouse_left_down() {
    return g_window_open && IsMouseButtonDown(MOUSE_BUTTON_LEFT);
}

bool is_mouse_right_down() {
    return g_window_open && IsMouseButtonDown(MOUSE_BUTTON_RIGHT);
}

bool is_key_down(int key_code) {
    return g_window_open && IsKeyDown(key_code);
}