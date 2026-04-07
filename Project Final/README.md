# Real-Time Dynamic City & Sea Beach Simulation with Day–Night Cycle

A 2D computer graphics project developed in C using OpenGL and GLUT. The scene presents a stylized coastal city with animated roads, vehicles, sea waves, beach elements, buildings, trees, umbrellas, and a fully dynamic day–night cycle.

## Overview

This project simulates a living city environment where the sky, sun, moon, stars, road lights, windows, ocean, and vehicles all change over time. The scene is rendered in real time with timer-based animation and classic raster graphics algorithms.

## Features

- Dynamic day–night cycle with changing sky gradient
- Animated sun and moon movement
- Star field that appears at night with twinkling effect
- Real-time ocean wave animation
- City skyline with multiple building styles
- Road section with dashed lane markings and lamp posts
- Moving cars with custom vehicle design
- Beach area with umbrellas, sand shading, and decorative shadows
- Trees and bushes for a more natural environment
- Keyboard controls for pause/resume and time-speed adjustment

## Tech Stack

- **Language:** C
- **Graphics Library:** OpenGL
- **Windowing/Utility:** GLUT
- **Rendering Style:** 2D immediate-mode rendering
- **Algorithms Used:**
    - Mid-Point Circle Algorithm
    - Bresenham Line Algorithm
    - DDA Line Algorithm

## How It Works

The project uses timer callbacks to continuously update animated elements:

- `update()` controls cars, waves, and frame-based effects
- `updateSun()` animates the sun across the sky
- `updateMoon()` animates the moon opposite to the sun
- `display()` draws the entire scene layer by layer

The environment reacts to the sun’s position, which affects:

- sky color
- moon visibility
- star visibility
- building windows
- lamp post glow
- sand color

## Main Scene Components

### Sky and Celestial Objects

- Smooth gradient sky for day and night
- Bright sun with glow effect
- Crescent moon using circle-based masking
- Twinkling stars visible only at night

### City Buildings

- Multiple buildings of different heights and colors
- Glass building with reflection effects
- Striped buildings for visual variety
- Shop building with a striped canopy
- Window lighting that changes with time of day

### Road and Traffic

- Dark road with edge lines and center dashed markings
- Lamp posts that glow at night
- Two animated cars moving in opposite directions
- Custom car body, headlights, taillights, and wheels

### Beach and Ocean

- Layered beach area with sand gradient
- Soft wave transition between sea and shore
- Animated ocean waves using sine-based motion
- Umbrellas with tilted canopies and shadows

### Nature Details

- Trees and bushes placed near the road
- Decorative elements to make the city scene feel alive

## Keyboard Controls

- **Spacebar**: Pause / resume animation
- **+** or **=**: Speed up the day–night cycle
- **-** or **\_**: Slow down the day–night cycle
- **D**: Print day/night status in the console
- **Esc**: Exit the program

## Computer Graphics Concepts Demonstrated

- Primitive drawing using points, lines, quads, and polygons
- Scan-line style filling for circles and ellipses
- Symmetry-based rendering techniques
- Color interpolation and smooth gradients
- Layered scene composition
- Real-time animation using GLUT timers
- Conditional rendering based on scene state

## Project Structure

- `main.cpp` — complete implementation of the simulation
- `main.exe` — compiled executable

## Learning Outcome

This project strengthened practical understanding of:

- OpenGL rendering basics
- Animation in computer graphics
- Raster algorithms
- Scene design and visual composition
- Time-based state updates
- Interactive keyboard input handling

## Notes

The project is implemented as a single-file OpenGL/GLUT application, which keeps the structure simple and easy to run for demonstration purposes.
