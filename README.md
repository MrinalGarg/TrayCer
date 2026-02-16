# TrayCer

A ray tracing engine written in C++.

## Building

### Building from main.cc (uses scene.json configuration)

```bash
g++ -std=c++17 -O2 main.cc -o traycer
```

### Building from main_temp.cc (uses hardcoded random scene)

```bash
g++ -std=c++17 -O2 main_temp.cc -o traycer_temp
```

Note: `main.cc` includes a hardcoded path to `nlohmann/json.hpp`. You may need to adjust the include path or vendor the JSON library in your project directory for successful compilation.

## Running

### "Hi" Mode

Prints a simple greeting:

```bash
./traycer --hi
# Output: Hi
```

```bash
./traycer_temp --hi
# Output: Hi
```

### Render Mode

Runs the ray tracer and outputs a PPM image:

```bash
./traycer output.ppm
```

```bash
./traycer_temp output.ppm
```

This will render a scene and write the output to the specified PPM file. For `main.cc`, the scene configuration is read from `scene.json`. For `main_temp.cc`, a procedural random scene is generated.

## Usage Help

If you run the program without arguments, it will display usage help:

```bash
./traycer
# Output: Usage: ./traycer <output.ppm> | --hi
```