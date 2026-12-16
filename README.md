# Tower Defense

A 3D tower defense simulation developed in C++ and OpenGL as a university programming project at the University of Patras. Enemy tanks approach a central base in successive waves, while fixed defensive turrets automatically acquire targets and fire projectiles.

The project focuses on object-oriented gameplay logic, entity management, geometric transformations, and the integration of a game simulation with an existing graphics framework.

## Features

- Wave-based tank spawning, with increasing numbers of enemies.
- Tank movement towards the base, deceleration near the target, proximity checks, and animated wheels.
- Six automated defensive turrets, with nearest-target selection, firing intervals, and barrel animation.
- Projectile movement, distance-based hit detection, tank damage, and removal of expired projectiles and defeated tanks.
- Tank health indicators rendered as billboards.
- 3D rendering with textured models, instanced drawing, lighting, and shadow mapping.
- Free-moving camera for observing the simulation.

## Implementation

Gameplay entities and their interactions were implemented in C++. The project builds on graphics infrastructure and supporting libraries supplied by the university laboratory, rather than a graphics engine written entirely from scratch.

| Component | Responsibility |
| --- | --- |
| `Tank` / `Tanks` | Individual tank state, movement, wheel animation, firing, wave generation and tank proximity checks. |
| `Gun` / `Guns` | Defensive turret state, target selection, firing and barrel animation; management of the six turrets. |
| `Bullet` / `Bullets` | Projectile motion, lifetime, hit checks, and active projectile management. |
| `Collision` | Distance-based projectile-to-tank collision checks and damage application. |
| `Billboards` | Rendering health indicators above tanks. |
| `MyOBJDraw` | Common interface and rendering support for scene objects. |
| `lab.cpp` | Application initialization, scene setup, render loop, and integration with the graphics framework. |

Tank and projectile movement use elapsed frame time and vector calculations. Entity collections use `std::list`; nearest-target selection and collision checks use linear scans of the active tanks. Model matrices represent translation, rotation and scaling of the rendered objects.

## Technology Stack

- **Language:** C++ (C++11-era codebase)
- **Graphics:** OpenGL 3.3, GLSL
- **Libraries:** GLFW 3.2.1, GLEW 1.13.0, GLM 0.9.7.1, SOIL, tinyobjloader, tinyxml2
- **Build system:** CMake
- **Development environment:** Visual Studio (Windows build configuration in the original project)

## Project Structure

```text
Tower_Defense/
├── CMakeLists.txt       # Build configuration
├── obj_classes/         # Gameplay entities and scene-object classes
├── common/              # Laboratory graphics utilities
├── external/            # Bundled third-party dependencies and CMake modules
├── lab_shadow_mapping/  # Entry point, GLSL shaders and runtime assets
├── .gitignore
└── README.md
```

## Build and Run

The instructions below describe the intended Windows build using the original CMake configuration. They require the complete laboratory framework, bundled dependencies and runtime assets. The repository includes these dependencies and the runtime assets referenced by the application.

### Prerequisites

- Visual Studio 2022 with the **Desktop development with C++** workload
- CMake 3.x (the original project uses legacy CMake policies; CMake 4.x may require changes)
- A graphics driver supporting OpenGL 3.3

From the project root, run the following in PowerShell:

```powershell
cmake -S . -B build -G "Visual Studio 17 2022" -A x64
cmake --build build --config Release --target lab_shadow_mapping
Set-Location lab_shadow_mapping
.\lab_shadow_mapping.exe
```

The CMake configuration copies the executable into `lab_shadow_mapping/` after a successful build. Launch it from that directory because models, textures and shaders are loaded using relative paths.

Alternatively, generate the solution with CMake, open `build/VVR_OGL_LABORATORY.sln` in Visual Studio, and build the `lab_shadow_mapping` target.

## Controls

| Input | Action |
| --- | --- |
| `W` / `A` / `S` / `D` | Move the camera |
| Mouse | Look around |
| Up / Down arrows | Adjust camera field of view |
| `Esc` | Exit |

The defensive turrets operate automatically; the camera controls are used to observe the simulation.

## Project Status

This is an archived academic project, not a production-ready game. The original implementation is retained as a portfolio example of C++ programming, object-oriented design and simulation logic. A fresh build on current tooling has not been verified. Some original OBJ models reference MTL files that were not present in the supplied archive; their geometry and the explicitly loaded BMP textures are preserved. No replacement materials have been generated.

## Acknowledgements and Licensing

The project was developed as part of university coursework. The laboratory-provided graphics framework and bundled third-party libraries are distinct from the original gameplay implementation. Third-party components retain their respective copyright notices and licenses.

No project-wide open-source license is asserted. Redistribution and reuse of the laboratory framework, 3D models and textures are subject to their respective permissions and license terms.
