# Imagine Getting Noclipped (IGN)

A 3D First-Person Shooter (FPS) themed around Backrooms and DooM, written in C++17 with OpenGL and GLFW 3.4 for the Grafika dan Teknik Interaktif course at Universitas Diponegoro.

You spawn inside a randomly generated dark maze and have to survive, move around with a flickering lantern, and shoot all the enemies chasing you.

## Features
- Smooth first-person mouse look (raw cursor capture) and normalized WASD strafing with wall sliding
- Procedural BSP maze generator that guarantees every room is connected to spawn
- Flickering lantern lighting, distance fog, muzzle flash light, and planar enemy shadows
- 3D yaw + pitch hitscan shooting with a crosshair hit-marker and dynamic enemy separation
- Textured walls, floor, ceiling, and billboard enemies with a fading death animation
- Toggleable corner minimap, live FPS readout, lantern status, health bar, and Game Over / Victory screens

## Controls
- `W` / `A` / `S` / `D` : move forward / strafe left / backward / strafe right
- `Mouse` : aim (horizontal and vertical look)
- `Left Click` / `SPACE` : shoot
- `F` : toggle lantern on / off
- `M` : toggle minimap on / off
- `TAB` : toggle mouse cursor lock (left click re-locks when unlocked)
- `R` : restart the game
- `ESC` / `Q` : quit

## What's inside

```
.github/
└── pull_request_template.md    # pull request format and pre-merge checklist
src/
└── core/
    └── game_config.h           # shared constants, platform headers, and texture ids
    └── game_engine.h / .cpp    # glfw window, delta_time loop, callbacks, and demo mode
    └── input_state.h / .cpp    # live polled wasd movement state
└── world/
    └── room_bounds.h           # room rectangle struct
    └── bsp_node.h / .cpp       # bsp partition tree node
    └── map_generator.h / .cpp  # bsp dungeon carving and connectivity pass
    └── game_map.h / .cpp       # grid ownership, collision, and line of sight queries
└── entities/
    └── player.h / .cpp         # position, camera angles, bobbing, health, and damage flash
    └── weapon.h / .cpp         # pistol recoil, cooldown, muzzle flash light, and viewmodel
    └── lantern.h / .cpp        # flickering light0, fog, and handheld lantern model
    └── enemy.h / .cpp          # enemy ai, wall sliding, shadow, billboard, and death fade
    └── enemy_manager.h / .cpp  # spawning, separation, 3d hitscan, and sorted drawing
└── rendering/
    └── primitive_mesh.h / .cpp # simple cube and sphere drawing helpers
    └── bitmap_font.h / .cpp    # 5x7 bitmap font renderer for hud text
    └── texture_manager.h / .cpp # texture loading using stb_image
    └── world_renderer.h / .cpp # 3d camera, floor, ceiling, and maze wall rendering
    └── hud_renderer.h / .cpp   # hud, crosshair, hit-marker, minimap, and end screens
└── main.cpp                    # entry point (also supports --demo-test <output_dir>)
third_party/
└── stb_image.h                 # single-header image loader
Wall_sprite.png                 # wall texture
Floor_sprite.png                # floor texture
Ceiling_sprite.png              # ceiling texture
Enemy_sprite.jpeg               # enemy sprite texture
Makefile                        # build script for macos and linux
compile.txt                     # manual compile commands
```

## How to build and run

### macOS
Install GLFW first if you don't have it yet:
```bash
brew install glfw
```
Then build and run:
```bash
make
make run
```

### Linux
Make sure GLFW, OpenGL, and GLU dev packages are installed, then:
```bash
make
make run
```

### Windows (MinGW)
See `compile.txt` for the full `g++` command.

## Developers (Group 7 - Class C)
- Azka Aqylla Maulana (24060124140195)
- Agil Yudis Wibawa (24060124120045)
- Akmal Kafli Anan (24060124120042)
- Adel Rayyan Hakim (24060124140173)
