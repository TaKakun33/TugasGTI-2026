compiler := clang++
compiler_flags := -std=c++17 -Wall -Wextra -DGL_SILENCE_DEPRECATION -O2 -Isrc -isystem third_party
target := IGN

sources := src/main.cpp \
	src/core/input_state.cpp \
	src/core/game_engine.cpp \
	src/world/bsp_node.cpp \
	src/world/map_generator.cpp \
	src/world/game_map.cpp \
	src/entities/player.cpp \
	src/entities/weapon.cpp \
	src/entities/lantern.cpp \
	src/entities/enemy.cpp \
	src/entities/enemy_manager.cpp \
	src/rendering/primitive_mesh.cpp \
	src/rendering/bitmap_font.cpp \
	src/rendering/texture_manager.cpp \
	src/rendering/world_renderer.cpp \
	src/rendering/hud_renderer.cpp

uname_s := $(shell uname -s)
ifeq ($(uname_s),Darwin)
	compiler_flags += -I/opt/homebrew/include
	link_flags := -L/opt/homebrew/lib -lglfw -framework OpenGL -framework Cocoa -framework IOKit -Wl,-rpath,/opt/homebrew/lib
else
	compiler := g++
	link_flags := -lglfw -lGLU -lGL -lm
endif

.PHONY: all clean run

all: $(target)

$(target): $(sources)
	$(compiler) $(compiler_flags) -o $(target) $(sources) $(link_flags)

run: $(target)
	./$(target)

clean:
	rm -f $(target)
