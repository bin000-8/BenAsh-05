FROM ubuntu:24.04

ENV DEBIAN_FRONTEND=noninteractive

RUN apt-get update && apt-get install -y \
    build-essential \
    cmake \
    ninja-build \
    git \
    ca-certificates \
    pkg-config \
    ffmpeg \
    libglm-dev \
    libboost-dev \
    libgl-dev \
    libegl-dev \
    libgles-dev \
    libgl1-mesa-dri \
    libegl-mesa0 \
    libx11-dev \
    libxext-dev \
    libxrandr-dev \
    libxcursor-dev \
    libxi-dev \
    libxfixes-dev \
    libxss-dev \
    libxtst-dev \
    libxkbcommon-dev \
    libwayland-dev \
    libdecor-0-dev \
    libdrm-dev \
    libgbm-dev \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /app

COPY shared/ shared/
COPY external/boost/boost/ external/boost/boost/

COPY server/CMakeLists.txt server/
COPY server/src/ server/src/
COPY server/header/ server/header/
COPY server/shaders/ server/shaders/
COPY server/assets/ server/assets/

COPY server/external/glad/ server/external/glad/
COPY server/external/glm/ server/external/glm/
COPY server/external/stb/ server/external/stb/

RUN cmake -S server -B build -G Ninja \
    -DCMAKE_BUILD_TYPE=Release

RUN cmake --build build --parallel 4

ENV SDL_VIDEO_DRIVER=offscreen

EXPOSE 5002/udp

WORKDIR /app/server

ENTRYPOINT ["/app/build/smgl_server"]
