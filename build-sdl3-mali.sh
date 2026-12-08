#!/usr/bin/env bash
#
# build-sdl3-mali.sh
#
# Cross-compile SDL3 3.2.10 with the "mali-fbdev" video driver for the
# Allwinner H700 (aarch64 / Cortex-A53), so that the Izanagi Persona 4 port
# can open a window on a stock muOS / MustardOS image.
#
# Why this is needed
# ------------------
#   * muOS H700 has NO DRM/KMS (the vendor kernel only exposes /dev/fb0),
#     so SDL3's "kmsdrm" backend cannot work.
#   * SDL3 upstream has NO fbdev backend at all.
#   * SDL3's "offscreen" backend renders into a pbuffer that is never
#     displayed.
#   * muOS already ships a working mali-fbdev driver for its own SDL2
#     (MustardOS/roux: patches/sdl2-video/a133/0001-mali-fbdev-driver.patch).
#     This script builds the SDL3 equivalent of that driver.
#
# Requirements on the build host (Debian/Ubuntu):
#   sudo dpkg --add-architecture arm64
#   sudo apt update
#   sudo dpkg --add-architecture arm64
#   sudo apt update
#   sudo apt install -y build-essential cmake ninja-build git curl \
#        gcc-aarch64-linux-gnu g++-aarch64-linux-gnu \
#        libasound2-dev:arm64 libpulse-dev:arm64 libpipewire-0.3-dev:arm64
#
#   NOTE: the arm64 -dev packages are REQUIRED for audio.  Without them CMake's
#   CheckALSA() only prints a warning and silently builds SDL3 with NO audio
#   driver -> the game runs silent.  The verify step below hard-fails on this.
#
# Usage:
#   ./build-sdl3-mali.sh
#   CROSS_COMPILE=aarch64-linux-gnu- JOBS=8 ./build-sdl3-mali.sh
#
# Output:
#   build-sdl3-mali/out/lib/libSDL3.so.0.2.10   (copy over the port's lib/)
#
set -euo pipefail

VERSION="3.2.10"
SCRIPT_DIR="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)"
WORKSPACE="$(dirname -- "$SCRIPT_DIR")"

BUILD_ROOT="${BUILD_ROOT:-$WORKSPACE/build-sdl3-mali}"
CROSS="${CROSS_COMPILE:-aarch64-linux-gnu-}"
JOBS="${JOBS:-$( (nproc 2>/dev/null || echo 4) )}"
PATCH_FILE="${PATCH_FILE:-$SCRIPT_DIR/0001-add-mali-fbdev-video-driver.patch}"
TARBALL="$BUILD_ROOT/SDL3-$VERSION.tar.gz"
SRC="$BUILD_ROOT/SDL3-$VERSION"
PREFIX="$BUILD_ROOT/sysroot"
OUT="$BUILD_ROOT/out"

log()  { printf '\033[1;36m[build]\033[0m %s\n' "$*"; }
warn() { printf '\033[1;33m[warn ]\033[0m %s\n' "$*"; }
die()  { printf '\033[1;31m[error]\033[0m %s\n' "$*" >&2; exit 1; }

# ----------------------------------------------------------------- toolchain
log "checking build tools"
for tool in cmake ninja "${CROSS}gcc" "${CROSS}ar" patch curl tar; do
    command -v "$tool" >/dev/null 2>&1 || die "missing tool: $tool"
done
cmake --version | head -1
log "cross compiler: $(${CROSS}gcc --version | head -1)"

# The Allwinner H700 CPU is a Cortex-A53, i.e. ARMv8.0-A.  Do NOT use -march=armv8.2a
# (A55/A76 tuning) or the binary will die with SIGILL on the device.
ARCH_FLAGS="${ARCH_FLAGS:--O2 -march=armv8-a -mtune=cortex-a53 -fPIC}"

# ------------------------------------------------------------------- sources
mkdir -p "$BUILD_ROOT"
if [ ! -f "$TARBALL" ]; then
    log "downloading SDL3 $VERSION"
    curl -fsSL -o "$TARBALL" \
        "https://github.com/libsdl-org/SDL/releases/download/release-$VERSION/SDL3-$VERSION.tar.gz"
fi

if [ ! -d "$SRC" ]; then
    log "unpacking SDL3 $VERSION"
    rm -rf "$SRC"
    tar -xzf "$TARBALL" -C "$BUILD_ROOT"
fi

# --------------------------------------------------------------------- patch
log "applying mali-fbdev patch"
[ -f "$PATCH_FILE" ] || die "patch file not found: $PATCH_FILE"
( cd "$SRC" && patch -p1 --forward --dry-run < "$PATCH_FILE" >/dev/null ) \
    || die "patch does not apply to SDL3 $VERSION"
( cd "$SRC" && patch -p1 --forward < "$PATCH_FILE" >/dev/null )

# ------------------------------------------------------------- toolchain file
cat > "$BUILD_ROOT/aarch64-linux-gnu.cmake" <<EOF
set(CMAKE_SYSTEM_NAME Linux)
set(CMAKE_SYSTEM_PROCESSOR aarch64)

set(CMAKE_C_COMPILER   ${CROSS}gcc)
set(CMAKE_CXX_COMPILER ${CROSS}g++)
set(CMAKE_AR           ${CROSS}ar)
set(CMAKE_RANLIB       ${CROSS}ranlib)
set(CMAKE_STRIP        ${CROSS}strip)

set(CMAKE_SYSROOT "${PREFIX}")
set(CMAKE_FIND_ROOT_PATH "${PREFIX}")
set(CMAKE_FIND_ROOT_PATH_MODE_PROGRAM NEVER)
set(CMAKE_FIND_ROOT_PATH_MODE_LIBRARY ONLY)
set(CMAKE_FIND_ROOT_PATH_MODE_INCLUDE ONLY)
set(CMAKE_FIND_ROOT_PATH_MODE_PACKAGE ONLY)

set(CMAKE_C_FLAGS_INIT   "${ARCH_FLAGS}")
set(CMAKE_CXX_FLAGS_INIT "${ARCH_FLAGS}")
EOF

# ----------------------------------------------------------------- configure
log "configuring"
cmake -S "$SRC" -B "$BUILD_ROOT/build" -G Ninja \
    -DCMAKE_TOOLCHAIN_FILE="$BUILD_ROOT/aarch64-linux-gnu.cmake" \
    -DCMAKE_BUILD_TYPE=Release \
    -DCMAKE_INSTALL_PREFIX=/usr \
    -DCMAKE_INSTALL_LIBDIR=lib \
    \
    -DSDL_SHARED=ON \
    -DSDL_STATIC=OFF \
    -DSDL_MALI=ON \
    \
    -DSDL_VIDEO=ON \
    -DSDL_X11=OFF \
    -DSDL_WAYLAND=OFF \
    -DSDL_KMSDRM=OFF \
    -DSDL_VIVANTE=OFF \
    -DSDL_RPI=OFF \
    -DSDL_VULKAN=OFF \
    \
    -DSDL_OPENGL=ON \
    -DSDL_OPENGLES=ON \
    \
    -DSDL_AUDIO=ON \
    -DSDL_ALSA=ON \
    -DSDL_ALSA_SHARED=ON \
    -DSDL_PULSEAUDIO=ON \
    -DSDL_PULSEAUDIO_SHARED=ON \
    \
    -DSDL_TESTS=OFF \
    -DSDL_TEST_LIBRARY=OFF \
    -DSDL_EXAMPLES=OFF \
    -DSDL_INSTALL_TESTS=OFF \
    -DSDL_INSTALL_EXAMPLES=OFF \
    -DSDL_UNIX_CONSOLE_BUILD=ON

# --------------------------------------------------------------------- build
log "building with $JOBS jobs"
cmake --build "$BUILD_ROOT/build" -j "$JOBS"

log "installing to $OUT"
rm -rf "$OUT"
DESTDIR="$BUILD_ROOT/stage" cmake --install "$BUILD_ROOT/build" >/dev/null
mkdir -p "$OUT/lib"
cp -a "$BUILD_ROOT/stage/usr/lib/." "$OUT/lib/"

# ------------------------------------------------------------------ verify
LIB="$(ls "$OUT"/lib/libSDL3.so.0.* 2>/dev/null | head -1 || true)"
[ -n "$LIB" ] || die "libSDL3.so.0.* was not produced"

log "verifying the new library"
if command -v "${CROSS}readelf" >/dev/null 2>&1; then
    echo "--- SONAME / NEEDED ---"
    "${CROSS}readelf" -d "$LIB" | sed -n 's/.*\(SONAME\|NEEDED\).*/&/p' | head -30
    echo "--- GLIBC version requirements ---"
    "${CROSS}objdump" -T "$LIB" 2>/dev/null | grep -o 'GLIBC_[0-9.]*' | sort -Vu | tail -5 || true
fi

# The mali driver must be compiled in; check for its bootstrap symbol.
if command -v "${CROSS}nm" >/dev/null 2>&1; then
    if "${CROSS}nm" -D --defined-only "$LIB" 2>/dev/null | grep -q "MALI_bootstrap"; then
        log "OK: MALI_bootstrap is exported"
    else
        warn "MALI_bootstrap not found - is SDL_MALI=ON really applied?"
    fi
fi

# Hard-fail if the audio driver SONAME is missing.  A previous build shipped a
# silent library because the arm64 ALSA dev package was not installed and CMake
# silently skipped the backend.  Check for the embedded driver name string.
log "verifying audio backend is compiled in"
if grep -a -q "libasound.so.2" "$LIB"; then
    log "OK: ALSA audio backend embedded (libasound.so.2)"
else
    die "ALSA audio backend MISSING - install libasound2-dev:arm64 and rebuild"
fi

cat <<EOF

============================================================
 Build finished
   $LIB
============================================================

Next steps
----------
1. Copy the library into the port's lib/ directory, keeping the SONAME
   symlink chain intact:

     cp -a "$OUT"/lib/libSDL3.so.0* <port>/persona4/lib/

2. Make sure the old upstream SDL3 is replaced (the port ships
   libSDL3.so.0 + libSDL3.so.0.2.10; both must be the new build).

3. Set SDL_VIDEO_DRIVER=mali in the launch script.

4. Launch and check the log output; on a working setup you should see
   "mali" as the chosen video driver and a GLES3 context on the
   framebuffer.
============================================================
EOF
