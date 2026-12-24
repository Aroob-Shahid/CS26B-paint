# CS26B Paint Project

**Name:** Aroob Shahid

**Roll Number:** BSCS26044

**Deadline:** 16 December 2026

---

## About

Build your own paint application in C++. The helper files open a window, show your
`Picture`, and read the mouse and keyboard. Everything else is up to you.
Read `manual/manual.pdf` for the full project description.

## Files

| File | What it is |
|------|------------|
| `picture.h` | The `Picture` struct and the list of functions you must implement. You may change and extend it. |
| `helper.h`, `helper.cpp` | Helper functions for the window, mouse, keyboard and time. **Do not change these.** |
| `paint.cpp` | A small example `main()` that shows how the helpers work. Start your project here. |

## 1. Install raylib (once)

**Windows**
1. Download the raylib installer from https://www.raylib.com (click *Download*; if a donation box appears you can skip it).
2. Run it and keep the default folder `C:\raylib`. It also installs a `g++` compiler (w64devkit).

**macOS**
1. Install Homebrew from https://brew.sh if you do not have it.
2. Run: `brew install raylib`

**Linux**
- Fedora: `sudo dnf install raylib-devel`
- Arch: `sudo pacman -S raylib`
- Ubuntu / Debian / WSL (build from source):
  ```
  sudo apt install build-essential git libasound2-dev libx11-dev libxrandr-dev libxi-dev libgl1-mesa-dev libglu1-mesa-dev libxcursor-dev libxinerama-dev libwayland-dev libxkbcommon-dev
  git clone --depth 1 https://github.com/raysan5/raylib.git
  cd raylib/src
  make PLATFORM=PLATFORM_DESKTOP
  sudo make install
  ```

## 2. Compile and run

**Windows**: open `C:\raylib\w64devkit\w64devkit.exe`, `cd` into your project folder, then:
```
g++ paint.cpp picture.cpp helper.cpp -o paint_app.exe -IC:/raylib/raylib/src -LC:/raylib/raylib/src -lraylib -lopengl32 -lgdi32 -lwinmm
./paint_app.exe
```

**macOS**: open Terminal, `cd` into your project folder, then:
```
g++ -std=c++17 paint.cpp picture.cpp helper.cpp -o paint_app -I$(brew --prefix)/include -L$(brew --prefix)/lib -lraylib
./paint_app
```

**Linux**: open a terminal, `cd` into your project folder, then:
```
g++ -std=c++17 paint.cpp picture.cpp helper.cpp -o paint_app -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
./paint_app
```

If you add your own `.cpp` files, add them to the command, e.g. `g++ paint.cpp picture.cpp helper.cpp shapes.cpp ...`

## Helper functions at a glance

```cpp
bool display(Picture& img, int fps);   // show img; returns false when the window is closed
void close_display();                  // close the window yourself

Position get_mouse_pos();              // mouse .x and .y
bool is_mouse_left_down();             // held   (every frame)
bool is_mouse_left_pressed();          // clicked (once)
bool is_mouse_right_down();
bool is_mouse_right_pressed();

bool is_key_down(int key);             // held   (every frame), e.g. is_key_down('A')
bool is_key_pressed(int key);          // pressed (once),      e.g. is_key_pressed(257) for Enter

double get_time();                     // seconds since the window opened
```
The key code table is at the bottom of `helper.h` and at the end of the manual.

## Tips

- `img.pic[y][x][c]`: **row first, then column**. `(0,0)` is the **top-left** corner. `c` is 0 = red, 1 = green, 2 = blue (0–255).
- Keep your `Picture` variables **global** and pass them to functions **by reference** (`Picture& img`). A picture is about 3 MB.
- Always check that `x` and `y` are inside `0..W-1` and `0..H-1` before writing a pixel. The mouse can be outside the picture.
- Use `is_key_pressed` / `is_mouse_left_pressed` when something should happen **once** per press, and `..._down` when it should keep happening while held.
- Do not use `std::cin` inside the `display` loop. The window freezes while it waits.
- Esc does **not** close the window, so you can use it in your program.
- Test images must be **24-bit `.bmp`** files. To convert an image, use MS Paint *Save as > BMP picture > 24-bit Bitmap*, or GIMP *Export As > .bmp > 24 bits*.

## Common problems

| Problem | Fix |
|---------|-----|
| `raylib.h: No such file or directory` | raylib is not installed, or the `-I`/`-L` paths in the command are wrong. |
| `undefined reference to display(...)` | You forgot `helper.cpp` (or one of your files) in the `g++` command. |
| Program crashes at start | A `Picture` declared inside a function, or passed without `&`. Make it global. |
| Program crashes when clicking near the edge | You are writing outside the picture. Check bounds. |
| One key press does the action many times | Use `is_key_pressed` instead of `is_key_down`. |
| Image is upside-down / slanted / wrong colours | BMP rows are stored bottom-up, rows are padded to a multiple of 4 bytes, and pixels are stored as B, G, R. |

## Submission

Put your roll number in a comment at the very top of **every** file you write (e.g. `// Roll number: 26XXXXX`).
Leave the helper files unchanged; they do not need it. Keep all your source files (`.cpp`/`.h`, including the helper files) and any `.bmp` images you use
in a Git repository and push it to GitHub. **Submit the link to your repository** before the deadline.
Make sure the repository is accessible to the course staff. Do not commit `.exe` or other compiled files.

**Commit frequently.** Your commit history is used to see how your project progressed, and
**regular, meaningful commits carry marks**. A project pushed in one or two commits at the end
will lose these marks.

---

## My Project (fill this in)

**How to use my program (controls):**

The program opens `test.bmp` from the folder it is run in.

| Control | What it does |
|---------|--------------|
| Rectangle, Circle, Line, Triangle, Arc | Click the button, then drag on the picture. Keys: `E`, `C`, `L`, `N`, `A` |
| Pencil | Hold the left mouse button and draw |
| Text | Click on the picture, type the text, then a size from 1 to 10 |
| Crop | Drag over the part to keep |
| Colour boxes | Choose the colour for shapes, pencil, text and frame |
| Mirror H / Mirror V | Flip left-right / top-bottom |
| Border | Type a thickness to add a black border |
| Frame | Recolour the border with the chosen colour |
| Stretch | Type a new width and height (up to 1000) |
| Scale | Type a percentage; keeps the proportions |
| `G`, `R`, `T` | Grey, red and tint filters |
| Zoom slider | Zoom the view from 10% to 200% |
| Mouse wheel or arrow keys | Move around a picture that does not fit in the window |
| Undo or `Z` | Undo the last change (up to 10) |
| Save or `S` | Type a name to save the picture as a new `.bmp` file |

When typing, Enter confirms and Esc cancels.

**Features that work:**

- Loading 24-bit BMP images up to 1000 x 1000
- All required functions: stretch, scale, crop, border, frame, mirror, text, shape, rectangle, circle, triangle, arc, line, read_number, tint, grey, red

**Extra features (bonus):**

- Pencil, zoom and scrolling, undo, saving to BMP

**Known problems / things that do not work:**

- Pictures cannot be larger than 1000 x 1000
- The program always opens `test.bmp`; another picture cannot be chosen while it is running
- Pencil and shape thickness cannot be changed
