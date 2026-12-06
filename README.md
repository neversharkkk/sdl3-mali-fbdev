# SDL3 with mali-fbdev video backend (Allwinner H700)

Adds a `mali-fbdev` video backend to SDL3 3.2.10 so that SDL3-based ports
(e.g. Persona 4 Izanagi `p4pc64`) can run on the Allwinner H700 (RG34XX SP)
handhelds running **muOS (MustardOS)** or **Knulli**.

## Why

- muOS H700 kernel exposes **no DRM/KMS** (`/dev/dri` does not exist); the
  display is a legacy framebuffer at `/dev/fb0`.
- Upstream SDL3 has **no fbdev/fbcon video backend** at all
  (`kmsdrm`, `offscreen`, `vivante`, `x11`, `wayland`, ...).
- The only EGL/GLES implementation on the device is ARM's proprietary
  `libmali.so` (r20p0), which exposes the **fbdev** winsys
  (`mali_egl_winsys_fbdev.c`) and is reached through `eglGetDisplay()`
  with `EGL_DEFAULT_DISPLAY`.

So this port mirrors the SDL2 `mali-fbdev` driver that muOS/Knulli already
ship, re-expressed against SDL3's `VideoBootStrap` / `SDL_VideoDevice` API.

## Layout

```
patches/0001-add-mali-fbdev-video-driver.patch   the driver + build integration
src/                                               the 4 driver source files (same content as the patch)
toolchain/aarch64-linux-gnu.cmake                  cross-compile toolchain
.github/workflows/build.yml                        CI: builds libSDL3.so.0.2.10 for aarch64
```

## CI

`.github/workflows/build.yml` cross-compiles SDL3 3.2.10 to
`aarch64-linux-gnu` and uploads `libSDL3.so.0.2.10` as an artifact.

Build options: `-DSDL_MALI=ON`, `-DSDL_X11=OFF -DSDL_WAYLAND=OFF
-DSDL_KMSDRM=OFF -DSDL_OFFSCREEN=OFF -DSDL_VIVANTE=OFF`,
audio `-DSDL_ALSA=ON -DSDL_PULSEAUDIO=ON -DSDL_PIPEWIRE=ON`,
input `-DSDL_LINUXEV=ON`.

Target tuning: `-march=armv8-a -mtune=cortex-a53` (Cortex-A53 is ARMv8.0;
`armv8.2-a` would SIGILL on the device).

## Deploying to the device

Copy `libSDL3.so.0.2.10` over the one in
`/ports/persona4/persona4/lib/`, and make sure the symlink exists:

```
ln -s libSDL3.so.0.2.10 libSDL3.so.0
```

Then launch with `SDL_VIDEO_DRIVER=mali` (the shipped launch script picks
`kmsdrm` or `mali` automatically depending on whether `/dev/dri` exists).
