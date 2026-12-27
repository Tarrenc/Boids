# Boids

C++ implementation of the Boids flocking algorithm, drawn with SDL2.

![Boids flocking, with one boid's view highlighted in red](docs/screenshot.png)

Each boid steers by three rules:

- **Alignment:** head the same way as the boids it can see
- **Cohesion:** move towards the middle of the boids it can see
- **Separation:** keep away from any boid that is too close, even behind it

The red boid shows what one boid can see: the outline is its 120° field of view, and the lines go to the neighbours it can see.

Neighbours are found with a quadtree, which splits crowded areas into smaller squares so each boid only checks others nearby. Press **Q** while it runs to show or hide the squares.

## Build and run (Windows)

You need [MinGW-w64](https://www.mingw-w64.org/) (64-bit) with `g++` and `mingw32-make` on your PATH. SDL2 is included in this repo.

```
mingw32-make
.\Test.exe
```

Keep `SDL2.dll` in the same folder as `Test.exe`.

## Settings

Change these and rebuild:

| Setting | File | What it does |
|---|---|---|
| `NUM_BOIDS` | `src/include/screen/screen.cpp` | Number of boids |
| `STEPS_PER_SECOND` | `src/include/screen/screen.cpp` | Simulation speed |
| `PERCEPTION_RADIUS` | `src/include/boids/boid_item.h` | How far a boid can see, in pixels |
| `FOV_DEGREES` | `src/include/boids/boid_item.h` | How wide a boid can see (360 is all around) |
| `AVOID_RADIUS` | `src/include/boids/boid_item.h` | How close is too close, in pixels |
| `ALIGN_STRENGTH`, `COHESION_STRENGTH`, `SEPARATION_STRENGTH` | `src/include/boids/boid_item.h` | How strongly each rule steers |
| `maxSpeed`, `maxForce` | `src/include/boids/boid_item.h` | Top speed and how sharply boids turn |
