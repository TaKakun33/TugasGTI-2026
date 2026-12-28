## Summary
<!-- Briefly describe what this pull request changes and why. -->

## Type of Change
- [ ] Bug fix
- [ ] New feature
- [ ] Refactor / code style
- [ ] Build / config / documentation

## Changes Made
- 
- 

## How to Test
<!-- List the steps or commands used to test your changes. -->
1. Run `make clean && make`
2. Run `make run` (or `./IGN --demo-test <output_dir>`)
3. 

## Screenshots / Demo (if visual)
<!-- Attach screenshots or recordings if this PR changes rendering, lighting, HUD, or controls. -->

## Pre-Merge Checklist
- [ ] **1. Clean build:** Compiles cleanly via `make clean && make` with zero compiler warnings (`-Wall -Wextra`).
- [ ] **2. Runtime & textures:** Launches via `make run` / `./IGN` with smooth frame pacing and zero texture loading errors.
- [ ] **3. Controls:** Verified simultaneous `WASD` strafing + mouse aiming, `LMB`/`SPACE` shooting, `F` lantern toggle, `M` minimap toggle, `TAB` cursor lock toggle, `R` restart, and `ESC`/`Q` quit with no stuck keys.
- [ ] **4. Gameplay & collisions:** Verified player/enemy wall sliding, 3D pitch+yaw hitscan & hit-marker, unique enemy spawning/separation, and Game Over / Victory freeze states.
- [ ] **5. Code style & OOP structure:** Follows one class per `snake_case` file pair, `PascalCase` types, `camelCase` methods, `lowercase snake_case` fields/constants, function header blocks, and line comments.
- [ ] **6. Build docs synced:** Updated `Makefile` and `compile.txt` if source files or dependencies changed.
- [ ] **7. Clean repo:** No compiled binaries (`IGN`, `IGN.exe`, `*.o`) or local-only files (`ai.md`) are staged or committed.
- [ ] **8. Self-review:** Reviewed `git diff` and confirmed this branch is ready to merge into `main`.
