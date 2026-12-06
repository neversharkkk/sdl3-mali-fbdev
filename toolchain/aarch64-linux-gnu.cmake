# CMake toolchain for cross-compiling SDL3 to aarch64 (Allwinner H700 / Cortex-A53)
#
# Target ABI: aarch64-linux-gnu (glibc >= 2.28 baseline, built on ubuntu-22.04
# which ships glibc 2.35 -> the produced library requires at most GLIBC_2.35,
# comfortably below muOS's 2.44 and Knulli's 2.40).
#
# CPU: ARMv8.0-A (Cortex-A53 is ARMv8.0; using armv8.2-a would SIGILL).

set(CMAKE_SYSTEM_NAME Linux)
set(CMAKE_SYSTEM_PROCESSOR aarch64)

set(CMAKE_C_COMPILER   aarch64-linux-gnu-gcc)
set(CMAKE_CXX_COMPILER aarch64-linux-gnu-g++)

# EGL/GLES stub headers (the real ARM libmali only exists on the device)
set(EGL_STUB_ROOT "${CMAKE_CURRENT_LIST_DIR}/../stub" CACHE PATH "EGL/GLES stub root")

set(CMAKE_FIND_ROOT_PATH_MODE_PROGRAM BEFORE)
set(CMAKE_FIND_ROOT_PATH_MODE_LIBRARY ONLY)
set(CMAKE_FIND_ROOT_PATH_MODE_INCLUDE ONLY)
set(CMAKE_FIND_ROOT_PATH_MODE_PACKAGE ONLY)

# The stub tree must stay on the include path for the cross build.
set(CMAKE_FIND_ROOT_PATH "${EGL_STUB_ROOT}" /usr/aarch64-linux-gnu)

# Compiler target tuning
set(_sdl_flags "-march=armv8-a -mtune=cortex-a53 -fPIC")

set(CMAKE_C_FLAGS_INIT   "${_sdl_flags}")
set(CMAKE_CXX_FLAGS_INIT "${_sdl_flags}")
set(CMAKE_ASM_FLAGS_INIT "${_sdl_flags}")

# Shared library naming / SONAME: libSDL3.so.0 -> libSDL3.so.0.2.10
set(CMAKE_SHARED_LIBRARY_SONAME_C_FLAG "-Wl,-soname,libSDL3.so.0")

# Link the stub EGL/GLES so the shared library has no unresolved EGL symbols.
# SDL3 dlopen()s these at runtime on the device (real ARM libmali).
set(CMAKE_EXE_LINKER_FLAGS_INIT "-L${EGL_STUB_ROOT}/lib -Wl,-rpath-link,${EGL_STUB_ROOT}/lib")
set(CMAKE_SHARED_LINKER_FLAGS_INIT "-L${EGL_STUB_ROOT}/lib -Wl,-rpath-link,${EGL_STUB_ROOT}/lib")

# pkg-config should look into the arm64 sysroot
set(ENV{PKG_CONFIG_SYSROOT_DIR} "/usr/aarch64-linux-gnu")
set(ENV{PKG_CONFIG_LIBDIR} "/usr/lib/aarch64-linux-gnu/pkgconfig:/usr/share/pkgconfig")
