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
- [ ] **4. Static analysis / strict typecheck:** Passes strict compile (`-Wall -Wextra -Werror`) and static check (e.g. `clang-tidy` or `cppcheck`) with no uninitialized variables, narrowing, or dead code issues.
- [ ] **5. Sanitizers (memory & UB):** Runs cleanly under `-fsanitize=address,undefined` with zero memory leaks, out-of-bounds accesses, null dereferences, or undefined behavior.
- [ ] **6. Automated tests:** Core logic tests pass (BSP map connectivity across seeds, `GameMap` collision/LOS, `Player` movement/damage, `Weapon` cooldown, `Enemy`/`EnemyManager` AI & 3D hitscan).
- [ ] **7. Performance & rendering integrity:** Verified smooth FPS via `./IGN --demo-test <dir>`, proper viewport/HUD scaling on window resize & Retina displays, and clean OpenGL state restoration across passes.
- [ ] **8. CI & repo hygiene:** All CI checks pass (if configured), `Makefile` and `compile.txt` stay in sync with source/dependency changes, and no binaries (`IGN`, `IGN.exe`, `*.o`) or local-only files (`ai.md`) are committed.
