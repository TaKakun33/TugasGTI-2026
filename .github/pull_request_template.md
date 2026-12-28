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
Run the checks below locally (GitHub Actions also runs build, static analysis, tests, sanitizers, and repo hygiene automatically):
1. Clean build: `make clean && make`
2. Automated unit tests: `make test`
3. Memory & UB sanitizers: `make sanitize`
4. Static analysis (optional locally): `cppcheck --enable=warning --suppress=missingIncludeSystem --error-exitcode=1 -Isrc src/`
5. Runtime & controls check: `make run` (or `./IGN --demo-test <output_dir>`)

## Screenshots / Demo (if visual)
<!-- Attach screenshots or recordings if this PR changes rendering, lighting, HUD, or controls. -->

## Pre-Merge Checklist
- [ ] **1. Clean build:** `make clean && make` succeeds locally with zero warnings.
- [ ] **2. Runtime & textures:** Game launches smoothly via `make run` / `./IGN` with no texture loading errors.
- [ ] **3. Controls:** Verified simultaneous `WASD` strafing + mouse aiming, `LMB`/`SPACE` shooting, `F` lantern, `M` minimap, `TAB` cursor lock, `R` restart, and `ESC`/`Q` quit with no stuck keys.
- [ ] **4. Strict warnings & static analysis (CI):** `Build & Strict Warnings` and `Static Analysis (cppcheck)` jobs are green.
- [ ] **5. Sanitizers (CI):** `make sanitize` passes with zero ASan/UBSan findings.
- [ ] **6. Unit tests (CI):** `make test` passes locally and in GitHub Actions.
- [ ] **7. Rendering & resize:** Verified smooth FPS, clean OpenGL state, and proper viewport/HUD scaling on resize and Retina displays.
- [ ] **8. Repo hygiene (CI):** `Repo Hygiene` job passes — `Makefile`/`compile.txt` stay in sync and no binaries or `ai.md` are tracked.
