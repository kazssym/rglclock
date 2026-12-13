FROM mcr.microsoft.com/devcontainers/cpp:1-ubuntu-24.04

RUN apt-get update \
    && apt-get install --no-install-recommends -y \
        gettext \
        libgl-dev \
        libglu1-mesa-dev \
        libgtk-3-dev \
        libltdl-dev \
        libpng-dev \
        libxml2-dev \
        meson \
        ninja-build \
        pkg-config \
        texinfo \
        bison \
    && rm -rf /var/lib/apt/lists/*
