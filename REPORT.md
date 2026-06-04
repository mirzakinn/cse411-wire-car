# CSE 411 – Computer Graphics – Project #1 Report
## Animated Wire Car

**Name / ID:** Mirzahan Akın, 221805053
**Platform:** macOS, C++ with OpenGL + GLUT

### How I made the car

All my code is in `src/main.cpp`. I drew the car in a function `drawCar()` and it
calls smaller functions for each piece so it doesn't get too messy:

- **Body:** a `glutWireCube` that I scaled into a box shape and lifted up a bit so
  it sits on top of the wheels.
- **Wheels:** each wheel is a torus for the tire (`glutWireTorus` / `glutSolidTorus`)
  plus 8 spokes and a little cylinder hub in the middle. The spokes are important
  because without them you can't really tell the wheel is spinning.
- **Axles:** thin cylinders with `gluCylinder` that go across between the wheels.
- **Steering:** a cylinder leaning back a little for the column, and a small torus
  on top for the steering wheel. The steering wheel also turns when you steer.

I used +X as forward, +Y as up and +Z to the side, and the ground is at y = 0. I
kept the geometry in one place and just pass a `solid` flag so the same functions
can draw the wireframe window and the solid window. That way I didn't have to
copy all the car code twice.

---

### Moving and turning the wheels

The wheel part was the trickiest. The torus lies flat in the X-Y plane so its
axle points along Z. So I needed two rotations:

- rolling = rotate around Z (this is `wheelSpin`)
- steering = rotate around Y (this is `steer`, only the front wheels)

I do the steering rotation first and then the rolling, otherwise a turned wheel
spins in a weird direction. I found this out the hard way because at first I had
them the other way around and the front wheels looked broken when I turned.

Everything is positioned with `glPushMatrix` / `glPopMatrix` and translate/rotate
so each part has its own little coordinate space and doesn't mess up the others.

---

### Animation and keys

A `glutTimerFunc` runs about 60 times per second, adds a bit to `wheelSpin` and
asks for a redraw. I use double buffering so it doesn't flicker. The same timer
refreshes both windows.

For the keys I used `glutKeyboardFunc` for the normal keys and `glutSpecialFunc`
for the arrow keys (the arrows aren't normal characters). The keys do:

- `A` / `S` – change the `steer` angle (I clamped it to ±35° so the wheels don't
  look like they snap off)
- `Space` – pause/continue (just a bool that the timer checks)
- `+` / `-` – change the wheel speed
- arrow keys – move the camera around the car using yaw/pitch angles
- `R` – set everything back to the starting values

Both windows share the same camera angles, so the arrows move both at the same
time. The right-click menu in the solid window just snaps the camera to a preset
angle (top, left, right, front).

---

### The bonus window (lighting and materials)

For the second window I turned on `GL_LIGHTING` with one light (`GL_LIGHT0`) and
gave it diffuse, ambient and a bit of specular so the car looks shaded and not
flat. I used `GL_COLOR_MATERIAL` so I can just set the color with `glColor` and
made the car blue. Because I scale the body, I also turned on `GL_NORMALIZE` so
the lighting doesn't look wrong on the scaled parts.

I turned on depth buffering (`GL_DEPTH_TEST`) so the parts in front hide the parts
behind, and I added a little linear fog (`GL_FOG`) as depth queuing so the far end
of the car fades into the black background. The solid window uses an orthographic
projection so the side/top views look flat like a technical drawing.

---

### Building it

On macOS OpenGL and GLUT already come with the system, so it builds with:

```
clang++ src/main.cpp -o wirecar -framework OpenGL -framework GLUT
```

I put this in a Makefile so I can just type `make run`.

---

### Problems I ran into

- The wheel axis thing I mentioned above (torus is built around Z) took me a while.
- At first my lighting looked flat/weird until I realized I needed `GL_NORMALIZE`
  because of the scaled body.
- I also forgot at first that each window has its own OpenGL state, so I had to
  set up the lighting and fog separately for the solid window.

---

### References

1. OpenGL Programming Guide ("Red Book") – transformations and lighting.
2. GLUT documentation by Mark Kilgard – `glutWireCube`, `glutWireTorus`, menus,
   timers and the special keys.
3. GLU reference – `gluPerspective`, `gluLookAt`, `gluCylinder`.

I wrote all the code in `src/main.cpp` myself for this assignment.
