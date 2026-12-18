.PHONY: build start run test conformance clean container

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
SCENE ?= assets/demo.json
OUTPUT ?= image.jpg

build:
	$(RUN) sh -c "cmake $(CMAKE_FLAGS) && cmake --build build"

start: build
	$(RUN) ./build/raytracer "$(SCENE)" "$(OUTPUT)"

run: start

test: build
	$(RUN) ctest --test-dir build --output-on-failure

# Renders each scene of conformance/ and compares it with its expected image
# (RFC 07). The tool runs with the host's Node.js 20 or later.
EXACT_SCENES := flat

conformance: build
	@failed=0; for dir in conformance/*/; do \
	  name=$$(basename $$dir); exact=""; \
	  case " $(EXACT_SCENES) " in *" $$name "*) exact=--exact;; esac; \
	  echo "== $$name $$exact"; \
	  $(RUN) ./build/raytracer $$dir/scene.json build/conformance-$$name.png > /dev/null || exit 1; \
	  node conformance/compare.mjs $$dir/expected.png build/conformance-$$name.png $$exact || failed=1; \
	done; exit $$failed

clean:
	rm -rf build

container:
	docker compose run --rm dev bash

