.PHONY: build start run test clean container

# If cmake is available in the current environment (e.g., inside the Dev Container),
# run commands directly. Otherwise, run them inside the Dev Container via Docker Compose.
HAS_CMAKE := $(shell command -v cmake 2>/dev/null)
ifdef HAS_CMAKE
    RUN :=
else
    RUN := docker compose run --rm dev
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

