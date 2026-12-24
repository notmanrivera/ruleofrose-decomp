# ror-port: builds port/ for 32-bit Linux and, with MinGW-w64, for Windows
# (the same packages as .github/workflows/checks.yml). No game data inside.
#   docker build -t ror-port docker/port
FROM ubuntu:24.04
RUN dpkg --add-architecture i386 && apt-get update -q \
 && apt-get install -y -q --no-install-recommends ca-certificates cmake ninja-build python3 \
    g++-multilib gdb pkg-config libx11-dev:i386 libxext-dev:i386 libxcursor-dev:i386 \
    libxi-dev:i386 libxrandr-dev:i386 libxss-dev:i386 libxfixes-dev:i386 libxtst-dev:i386 \
    libxkbcommon-dev:i386 libudev-dev:i386 libgl-dev:i386 \
    g++-mingw-w64-i686-posix gcc-mingw-w64-i686-posix binutils-mingw-w64-i686 \
 && rm -rf /var/lib/apt/lists/*
WORKDIR /work
