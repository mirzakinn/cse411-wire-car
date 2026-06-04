# CSE 411 – Project #1: Animated Wire Car

My project for CSE 411. It's an animated car made with C++ and OpenGL/GLUT.
When you run it, two windows open:

- **Wire Car** – the wireframe car. The body is a `glutWireCube` and the wheels,
  axles, steering wheel and the column/shaft are made by hand. Perspective view.
- **Solid Car** – the same car but drawn solid and lit (blue), using lights,
  materials, depth buffering and a bit of fog. Right click for a menu to look at
  it from top / left / right / front. (This is the bonus part.)

The wheels keep spinning so the car looks like it's moving.

## Build & run (macOS)

```sh
make run
```

`make` just builds `./wirecar` and `make clean` deletes it.
On Linux you need freeglut first: `sudo apt install freeglut3-dev`.

## Controls
- `A` / `S` – turn the front wheels left / right
- `Space` – pause / continue the animation
- `+` / `-` – wheels spin faster / slower
- arrow keys – move the camera around the car (works in both windows)
- `R` – reset everything back to the start
- right click in the Solid Car window – pick the view (top / left / right / front)
- `Esc` – quit

## Files
- `src/main.cpp` – all the code
- `Makefile` – build
- `REPORT.md` – the report
