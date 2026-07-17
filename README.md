# Random Trail Maker

![Demo GIF](docs/assets/demo.gif)

Random Trail Maker is a little project I put together to get some hands-on practice with SDL2 in C. It spawns a bunch of numbered agents that wander the screen in random directions, with a slight bias to keep going the way they were already headed, each one dragging its own colored trail behind it, until it wanders off the edge of the window and stops.

## Features

- Spawn any number of agents at once, each moving independently
- Random walk with directional bias, so trails read more like winding paths than static noise
- Every agent gets its own random, distinct color
- Trails stick around on screen as agents move, building up over time
- Agents stop on their own once they hit the window border
- Agent count and movement speed are both configurable from the command line

## Requirements

- [MSYS2/MinGW-w64](https://www.msys2.org/) with `gcc`
- [SDL2](https://www.libsdl.org/)

## Build

```
gcc -g src/generator.c -o build/generator.exe -lmingw32 -lSDL2main -lSDL2 -mwindows
```

## Usage

```
generator.exe <num_agents> <velocity>
```

- `num_agents`: how many agents to create
- `velocity`: extra pixels added to each movement step (0 = minimum step)

Example:

```
generator.exe 50 2
```
