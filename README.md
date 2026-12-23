# temporalRenderer

A real-time 3D renderer written in C++20 with Vulkan (vulkan-hpp RAII), built as a foundation for temporal rendering techniques.

## Demo

![Demo](docs/demo.gif)

The spinning `viking_room` scene rendered by this project. A higher-quality version is available as [docs/demo.mp4](docs/demo.mp4).

## Features

- Vulkan 1.3+ renderer using `vulkan-hpp` RAII handles
- Swapchain with depth buffer and resize handling
- Double-buffered frames in flight with fence/semaphore synchronization
- Offscreen render target with MSAA support
- Slang shaders compiled to SPIR-V at build time
- OBJ model loading (tinyobjloader) and PNG texture loading (stb_image)
- Scene pass: textured, continuously rotating model

## Requirements

- CMake 3.20+
- C++20 compiler (GCC or Clang)
- Vulkan SDK / headers (with `vulkan_raii.hpp`)
- GLFW 3
- [Slang](https://shader-slang.com/) compiler (`slangc` available on `PATH`)
- GLM

On Arch Linux: `sudo pacman -S cmake vulkan-headers vulkan-validation-layers glfw slang glm`

## Build

```bash
cmake -B build
cmake --build build
```

## Run

Run from the repository root (assets and the compiled shader are loaded via relative paths):

```bash
./build/temporalRenderer
```

## Project Layout

```
src/
├── core/        Application loop, window, Vulkan context
├── renderer/    Renderer, swapchain, render targets, frame context
├── passes/      Render passes (currently ScenePass)
├── pipeline/    Graphics pipeline, descriptors, shader loading
├── resources/   Buffers, images, textures, uploader
├── scene/       Mesh, model loading, vertex/uniform layouts
└── utils/       File and Vulkan helpers
shaders/         Slang shader sources
assets/          Models and textures
thirdParty/      Vendored single-header libraries (stb, tinyobjloader) and GLFW include guard
```

## Roadmap

The name points at where this is headed: temporal rendering.
Planned explorations include frame history buffers, reprojection, temporal anti-aliasing (TAA), and temporal accumulation.

## Credits

- `assets/models/viking_room.obj` and `assets/textures/viking_room.png` are from
  [Sascha Willems' Vulkan examples](https://github.com/SaschaWillems/Vulkan)
- [stb_image](https://github.com/nothings/stb) — public domain image loader
- [tinyobjloader](https://github.com/tinyobjloader/tinyobjloader) — single-header OBJ loader
