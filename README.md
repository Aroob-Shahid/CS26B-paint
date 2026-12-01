# CS26B-paint

README for the paint project.

## Compile and Run (Linux)

```bash
g++ -std=c++17 -O2 paint.cpp helper.cpp -o paint_app -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
./paint_app