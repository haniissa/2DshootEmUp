# AGENTS.md — SDL2 Shoot 'Em Up

## Build & Run
```bash
cd build && cmake -G Ninja .. && ninja && ./shooter44.exe
```
- Builds via CMake + Ninja. Output: `build/shooter44.exe`
- C++17, depends on SDL2, SDL2_image, fmt (found via pkg-config)

## Architecture
- **Entry point:** `main.cpp` — game loop: `prepareScene` → `doInput` → update entities → `blit` → `presentScene` → `SDL_Delay(16)`
- **Globals:** `app` (App), `player` (Entity), `bullet` (Entity) — defined in `globals.cpp`, extern'd via `common.h`
- **Single-file layering:** `draw.cpp` (rendering), `input.cpp` (keyboard), `init.cpp` (SDL setup), `globals.cpp` (global definitions)
- **No entity list/container** — player and bullet are lone `Entity` vars. Multiple bullets need manual duplication or a container.

## Conventions
- `blit(texture, x, y, scaleW, scaleH, angle)` — all rendering uses this, with scale factors (not absolute pixels) and rotation angle. Ship at angle 90 (faces right).
- `Entity.health > 0` = entity is alive. Bullet spawn: set `health = 1`, position, `dx/dy` velocity. Despawn: set `health = 0`.
- Input flags (`app.up/down/left/right/fire`) are set/reset in `doKeyDown`/`doKeyUp`. Fire is `SDL_SCANCODE_LCTRL`.
- No delta-time; movement is hardcoded pixels-per-frame (`player: ±4`, `bullet: dx=16`). `SDL_Delay(16)` ≈ 60 FPS.
- All headers use `#pragma once`.

## Asset paths
Textures loaded relative to cwd: `gfx/ships/Gray1.png`, `gfx/Pixel SHMUP Free/projectile_1.png`
