# C - Raylib Mini Paint Tool

A simple project that aims to draw on a canvas with the mouse made with raylib in C.

## Building

### Dependencies

- Cmake
- A C compiler (GCC, MSVC)

### Compilation

run:
```sh
./build.sh
```

If it doesn't have permission to run:

```sh
chmod +x build.sh
```

or

```sh
cmake -B build
cmake --build build --parallel
```

## Usage

Run the program with:

```sh
path/to/bin <width> <height>
```

if no values are specified to width or height they will default to 16px

Select a tool either by clicking on the toolbar or by pressing the corresponding key:

- B = Brush
- E = Eraser

Then click on the canvas to Draw.

When you're ready to save press left ctrl + s, type a file name (16 chars max) and press enter