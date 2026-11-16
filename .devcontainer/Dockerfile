FROM mcr.microsoft.com/devcontainers/base:bookworm

# Remove any stale third-party apt lists if present, then install C++ toolchain & Catch2
RUN rm -f /etc/apt/sources.list.d/yarn.list \
    && apt-get update && export DEBIAN_FRONTEND=noninteractive \
    && apt-get -y install --no-install-recommends \
        build-essential \
        cmake \
        ninja-build \
        clang \
        clangd \
        clang-format \
        clang-tidy \
        lldb \
        gdb \
        catch2 \
    && apt-get clean -y && rm -rf /var/lib/apt/lists/*
