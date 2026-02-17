# Environment Configuration for TrayCer

This document describes how to configure TrayCer using environment variables.

## Overview

TrayCer uses environment variables to manage build and runtime configuration. This allows you to:

- Customize rendering parameters without modifying code
- Separate configuration from source code
- Share commits without exposing personal settings
- Support multiple development/production environments

## Quick Start

1. Copy the example environment file:
   ```bash
   cp .env.example .env
   ```

2. Edit `.env` with your desired configuration:
   ```bash
   nano .env  # or your favorite editor
   ```

3. Run TrayCer:
   ```bash
   g++ main.cc -o traycer -std=c++17 -O3
   ./traycer scene.json output.ppm
   ```

## Environment Variables

### Scene Configuration

| Variable | Description | Default |
|----------|-------------|---------|
| `TRAYCER_DEFAULT_SCENE` | Default scene file if not specified | `scene.json` |

### Output Configuration

| Variable | Description | Default |
|----------|-------------|---------|
| `TRAYCER_OUTPUT_DIR` | Directory for rendered images | `outputs` |

### Image Configuration

| Variable | Description | Default |
|----------|-------------|---------|
| `TRAYCER_DEFAULT_IMAGE_WIDTH` | Default image width | `256` |
| `TRAYCER_DEFAULT_ASPECT_RATIO` | Default aspect ratio (e.g., `16:9`) | `16:9` |

### Rendering Configuration

| Variable | Description | Default |
|----------|-------------|---------|
| `TRAYCER_DEFAULT_SAMPLES` | Default samples per pixel | `100` |
| `TRAYCER_DEFAULT_MAX_DEPTH` | Default max ray bounces | `50` |
| `TRAYCER_DEFAULT_GAMMA` | Default gamma correction | `0.5` |

### Performance & Debugging

| Variable | Description | Default |
|----------|-------------|---------|
| `TRAYCER_VERBOSE` | Enable console output (1 = enabled) | `1` |
| `TRAYCER_NUM_THREADS` | Number of threads (0 = auto) | `0` |
| `TRAYCER_DEBUG` | Enable debug mode (1 = enabled) | `0` |

## Usage Examples

### Basic Usage

```bash
# Use default scene and output to default directory
./traycer

# Specify custom scene file
./traycer my_scene.json

# Specify custom output file
./traycer scene.json my_output.ppm

# Specify both scene and output
./traycer my_scene.json my_output.ppm
```

### Environment Override

Override any configuration on the command line:

```bash
# Render with higher quality settings
TRAYCER_DEFAULT_SAMPLES=500 TRAYCER_DEFAULT_MAX_DEPTH=100 ./traycer

# Quiet mode (no console output)
TRAYCER_VERBOSE=0 ./traycer scene.json output.ppm

# Custom output directory
TRAYCER_OUTPUT_DIR=/path/to/renders ./traycer scene.json render.ppm
```

### Development vs Production

**Development (.env.dev):**
```bash
TRAYCER_DEFAULT_IMAGE_WIDTH=512
TRAYCER_DEFAULT_SAMPLES=50
TRAYCER_MAX_DEPTH=25
TRAYCER_DEBUG=1
TRAYCER_VERBOSE=1
```

**Production (.env.prod):**
```bash
TRAYCER_DEFAULT_IMAGE_WIDTH=4096
TRAYCER_DEFAULT_SAMPLES=1000
TRAYCER_MAX_DEPTH=100
TRAYCER_DEBUG=0
TRAYCER_VERBOSE=0
```

Load environment for each:
```bash
# Development
export $(cat .env.dev | xargs)
./traycer

# Production
export $(cat .env.prod | xargs)
./traycer
```

## Security Best Practices

1. **Never commit `.env` files** - They are excluded by `.gitignore`
2. **Use `.env.example`** - Document your expected configuration
3. **Separate secrets** - Environment variables are visible to process dumps
4. **Review access** - Ensure proper file permissions on `.env` files

## Compiling TrayCer

```bash
# Basic compilation
g++ main.cc -o traycer -std=c++17 -O3

# With debugging symbols
g++ main.cc -o traycer -std=c++17 -g

# With optimization and warnings
g++ main.cc -o traycer -std=c++17 -O3 -Wall -Wextra
```

## Troubleshooting

### "Could not open scene file"
- Ensure the scene file path is correct
- Check that you're running from the correct directory
- Verify file permissions

### "Could not create output file"
- Ensure the output directory exists (created automatically)
- Check write permissions on the output directory
- Verify the output path is valid

### Configuration Not Applying
- Ensure variables are exported: `export TRAYCER_VERBOSE=1`
- Verify `.env` file is being sourced if used
- Check variable names are spelled correctly

## Programmatic Usage

You can access configuration values in code via the `Config` class:

```cpp
#include "config.h"

// Get configuration values
std::string scene_file = Config::get_default_scene();
int samples = Config::get_default_samples();
bool debug = Config::is_debug();

// Print current configuration
Config::print_config();
```

## See Also

- `.env.example` - Template for configuration
- `config.h` - Configuration implementation
- `scene.json` - Example scene file