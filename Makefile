compiler := clang++
compiler_flags := -std=c++17 -Wall -Wextra -DGL_SILENCE_DEPRECATION -O2 -Isrc -isystem third_party
target := IGN
test_target := test_game

core_sources := src/core/input_state.cpp \
	src/world/bsp_node.cpp \
	src/world/map_generator.cpp \
	src/world/game_map.cpp \
	src/entities/player.cpp \
	src/entities/weapon.cpp \
	src/entities/lantern.cpp \
	src/entities/enemy.cpp \
	src/entities/enemy_manager.cpp \
	src/rendering/primitive_mesh.cpp

sources := src/main.cpp \
	src/core/game_engine.cpp \
	src/rendering/bitmap_font.cpp \
	src/rendering/texture_manager.cpp \
	src/rendering/world_renderer.cpp \
	src/rendering/hud_renderer.cpp \
	$(core_sources)

uname_s := $(shell uname -s)
ifeq ($(uname_s),Darwin)
	compiler_flags += -I/opt/homebrew/include
	link_flags := -L/opt/homebrew/lib -lglfw -framework OpenGL -framework Cocoa -framework IOKit -Wl,-rpath,/opt/homebrew/lib
	sanitize_flags := -fsanitize=undefined
else
	compiler := g++
	link_flags := -lglfw -lGLU -lGL -lm
	sanitize_flags := -fsanitize=address,undefined
endif

.PHONY: all clean run test sanitize

all: $(target)

$(target): $(sources)
	$(compiler) $(compiler_flags) -o $(target) $(sources) $(link_flags)

test: tests/test_game.cpp $(core_sources)
	$(compiler) $(compiler_flags) -Werror -o $(test_target) tests/test_game.cpp $(core_sources) $(link_flags)
	python3 -c 'import subprocess, sys; sys.exit(subprocess.run(["./$(test_target)"], timeout=15).returncode)'
	rm -rf $(test_target) $(test_target).dSYM

sanitize: tests/test_game.cpp $(core_sources)
	$(compiler) $(compiler_flags) -Werror -g $(sanitize_flags) -o $(test_target) tests/test_game.cpp $(core_sources) $(link_flags)
	python3 -c 'import subprocess, sys; sys.exit(subprocess.run(["./$(test_target)"], timeout=15).returncode)'
	rm -rf $(test_target) $(test_target).dSYM

run: $(target)
	./$(target)

clean:
	rm -rf $(target) $(test_target) $(test_target).dSYM
