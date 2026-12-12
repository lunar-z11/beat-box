# Hole in the Wall

A simple C++ game built with [raylib](https://www.raylib.com/). Control a moving circle around a 1280×720 window, accelerate in four directions, and exit with `E`.

## Features

- Smooth directional movement
- Gradual deceleration when keys are released
- Frame-rate-independent movement speed
- Full-screen refresh-rate target
- Cross-platform build support

## Controls

| Key | Action |
| --- | --- |
| `W` | Move up |
| `A` | Move left |
| `S` | Move down |
| `D` | Move right |
| `E` | Exit |

## Requirements

- A C++20-compatible compiler (`g++` or `clang++`)
- `make`
- [raylib](https://www.raylib.com/)

### Windows

The Makefile expects raylib under:

```text
C:/raylib/w64devkit
