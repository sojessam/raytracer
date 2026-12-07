.PHONY: build start run test clean container

# If cmake and ninja are both available in the current environment (e.g., inside the
# Dev Container), run commands directly. Otherwise, run them inside the Dev Container
# via Docker Compose: a host with cmake but no ninja cannot build with -G Ninja.
HAS_CMAKE := $(shell command -v cmake 2>/dev/null)
HAS_NINJA := $(shell command -v ninja 2>/dev/null)
ifeq ($(and $(HAS_CMAKE),$(HAS_NINJA)),)
    RUN := docker compose run --rm dev
else
    RUN :=
endif

CMAKE_FLAGS := -B build -G Ninja -DCMAKE_BUILD_TYPE=Debug
SCENE ?= assets/scenes/demo.json
OUTPUT ?= image.jpg

build:
	$(RUN) sh -c "cmake $(CMAKE_FLAGS) && cmake --build build"

start: build
	$(RUN) ./build/raytracer "$(SCENE)" "$(OUTPUT)"

run: start

test: build
	$(RUN) ctest --test-dir build --output-on-failure

clean:
	rm -rf build

container:
	docker compose run --rm dev bash

