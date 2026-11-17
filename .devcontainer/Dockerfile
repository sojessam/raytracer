FROM mcr.microsoft.com/devcontainers/base:bookworm

# Use official French mirror (ftp.fr.debian.org) and omit security.debian.org (Fastly CDN blocked on current network)
RUN echo 'Acquire::ForceIPv4 "true";' > /etc/apt/apt.conf.d/99force-ipv4 \
    && printf "Types: deb\nURIs: http://ftp.fr.debian.org/debian\nSuites: bookworm bookworm-updates\nComponents: main\nSigned-By: /usr/share/keyrings/debian-archive-keyring.gpg\n" > /etc/apt/sources.list.d/debian.sources \
    && rm -f /etc/apt/sources.list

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

