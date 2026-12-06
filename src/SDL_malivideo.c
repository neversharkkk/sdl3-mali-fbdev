/*
  Simple DirectMedia Layer
  Copyright (C) 1997-2025 Sam Lantinga <slouken@libsdl.org>

  This software is provided 'as-is', without any express or implied
  warranty.  In no event will the authors be held liable for any damages
  arising from the use of this software.

  Permission is granted to anyone to use this software for any purpose,
  including commercial applications, and to alter it and redistribute it
  freely, subject to the following restrictions:

  1. The origin of this software must not be misrepresented; you must not
     claim that you wrote the original software. If you use this software
     in a product, an acknowledgment in the product documentation would be
     appreciated but is not required.
  2. Altered source versions must be plainly marked as such, and must not be
     misrepresented as being the original software.
  3. This notice may not be removed or altered from any source distribution.
*/

/**
 *  \file SDL_malivideo.c
 *
 *  Video driver for ARM Mali GPUs on the Linux framebuffer (fbdev) platform.
 *
 *  The driver is intentionally minimal: there is exactly one display, whose
 *  geometry is read from /dev/fb0, and exactly one fullscreen window whose
 *  EGL surface is backed by that framebuffer.  Rendering is done by ARM's
 *  proprietary libmali EGL/GLES implementation (the "EGL_API_FB" winsys),
 *  so no DRM/KMS device and no display server are needed.
 */
#include "../../SDL_internal.h"

#if defined(SDL_VIDEO_DRIVER_MALI) && defined(SDL_VIDEO_OPENGL_EGL)

#include "../SDL_sysvideo.h"
#include "../../events/SDL_events_c.h"

#ifdef SDL_INPUT_LINUXEV
#include "../../core/linux/SDL_evdev.h"
#endif

#include "SDL_malivideo.h"
#include "SDL_maliopengles.h"

static void MALI_Destroy(SDL_VideoDevice *device)
{
    SDL_free(device->internal);
    SDL_free(device);
}

static SDL_VideoDevice *MALI_Create(void)
{
    SDL_VideoDevice *device;
    SDL_VideoData *data;

    device = (SDL_VideoDevice *)SDL_calloc(1, sizeof(SDL_VideoDevice));
    if (!device) {
        return NULL;
    }

    data = (SDL_VideoData *)SDL_calloc(1, sizeof(SDL_VideoData));
    if (!data) {
        SDL_free(device);
        return NULL;
    }

    device->internal = data;

    /* Setup amount of available displays */
    device->num_displays = 0;

    /* Set device free function */
    device->free = MALI_Destroy;

    /* Setup all functions which we can handle */
    device->VideoInit = MALI_VideoInit;
    device->VideoQuit = MALI_VideoQuit;
    device->CreateSDLWindow = MALI_CreateWindow;
    device->SetWindowTitle = MALI_SetWindowTitle;
    device->SetWindowPosition = MALI_SetWindowPosition;
    device->SetWindowSize = MALI_SetWindowSize;
    device->ShowWindow = MALI_ShowWindow;
    device->HideWindow = MALI_HideWindow;
    device->DestroyWindow = MALI_DestroyWindow;

    device->GL_LoadLibrary = MALI_GLES_LoadLibrary;
    device->GL_GetProcAddress = MALI_GLES_GetProcAddress;
    device->GL_UnloadLibrary = MALI_GLES_UnloadLibrary;
    device->GL_CreateContext = MALI_GLES_CreateContext;
    device->GL_MakeCurrent = MALI_GLES_MakeCurrent;
    device->GL_SetSwapInterval = MALI_GLES_SetSwapInterval;
    device->GL_GetSwapInterval = MALI_GLES_GetSwapInterval;
    device->GL_SwapWindow = MALI_GLES_SwapWindow;
    device->GL_DestroyContext = MALI_GLES_DestroyContext;

    device->PumpEvents = MALI_PumpEvents;

    return device;
}

VideoBootStrap MALI_bootstrap = {
    "mali",
    "Mali EGL Video Driver",
    MALI_Create,
    NULL, /* no ShowMessageBox implementation */
    false
};

/*****************************************************************************/
/* SDL Video and Display initialization/handling functions                   */
/*****************************************************************************/

bool MALI_VideoInit(SDL_VideoDevice *_this)
{
    SDL_VideoData *videodata = _this->internal;
    SDL_DisplayData *data;
    SDL_VideoDisplay display;
    SDL_DisplayMode mode;
    struct fb_var_screeninfo vinfo;
    int fd;

    data = (SDL_DisplayData *)SDL_calloc(1, sizeof(SDL_DisplayData));
    if (!data) {
        return false;
    }

    fd = open("/dev/fb0", O_RDWR, 0);
    if (fd < 0) {
        SDL_free(data);
        return SDL_SetError("mali-fbdev: Could not open framebuffer device /dev/fb0");
    }

    if (ioctl(fd, FBIOGET_VSCREENINFO, &vinfo) < 0) {
        close(fd);
        SDL_free(data);
        return SDL_SetError("mali-fbdev: Could not get framebuffer information");
    }
    close(fd);

    data->native_display.width = (unsigned short)vinfo.xres;
    data->native_display.height = (unsigned short)vinfo.yres;

    SDL_zero(mode);
    mode.w = vinfo.xres;
    mode.h = vinfo.yres;
    /* FIXME: Is there a way to tell the actual refresh rate? */
    mode.refresh_rate = 60.0f;
    mode.format = SDL_PIXELFORMAT_RGBX8888;

    SDL_zero(display);
    display.name = (char *)"Mali";
    display.desktop_mode = mode;
    display.internal = data;
    if (SDL_AddVideoDisplay(&display, false) == 0) {
        SDL_free(data);
        return false;
    }

#ifdef SDL_INPUT_LINUXEV
    if (!SDL_EVDEV_Init()) {
        return false;
    }
#endif

    return true;
}

void MALI_VideoQuit(SDL_VideoDevice *_this)
{
#ifdef SDL_INPUT_LINUXEV
    SDL_EVDEV_Quit();
#endif
}

bool MALI_CreateWindow(SDL_VideoDevice *_this, SDL_Window *window, SDL_PropertiesID create_props)
{
    SDL_DisplayData *displaydata;
    SDL_WindowData *data;

    displaydata = (SDL_DisplayData *)SDL_GetDisplayDriverData(SDL_GetPrimaryDisplay());
    if (!displaydata) {
        return SDL_SetError("mali-fbdev: No display available");
    }

    /* Allocate window internal data */
    data = (SDL_WindowData *)SDL_calloc(1, sizeof(SDL_WindowData));
    if (!data) {
        return false;
    }

    /* Setup driver data for this window */
    window->internal = data;

    /* There is only one window size for now: the framebuffer size. */
    window->w = displaydata->native_display.width;
    window->h = displaydata->native_display.height;
    window->windowed.w = window->w;
    window->windowed.h = window->h;
    window->floating.w = window->w;
    window->floating.h = window->h;

    /* OpenGL ES is the law here */
    window->flags |= SDL_WINDOW_OPENGL;

    if (!_this->egl_data) {
        /*
         * ARM's proprietary libmali is installed as libEGL.so.1 and
         * libGLESv2.so.2 (both are symlinks to the same libmali.so).
         * Pass the versioned EGL name explicitly so the loader does not
         * depend on SDL's per-platform default, which differs between
         * the Android/Vivante and the desktop-Linux branches.
         */
        if (!SDL_EGL_LoadLibrary(_this, "libEGL.so.1", EGL_DEFAULT_DISPLAY, 0)) {
            return false;
        }
    }

    data->egl_surface = SDL_EGL_CreateSurface(_this, window, (NativeWindowType)(uintptr_t)&displaydata->native_display);
    if (data->egl_surface == EGL_NO_SURFACE) {
        return SDL_SetError("mali-fbdev: Can't create EGL window surface");
    }

    /* One window, it always has focus */
    SDL_SetMouseFocus(window);
    SDL_SetKeyboardFocus(window);

    /* Window has been successfully created */
    return true;
}

void MALI_DestroyWindow(SDL_VideoDevice *_this, SDL_Window *window)
{
    SDL_WindowData *data = window->internal;

    if (data) {
        if (data->egl_surface != EGL_NO_SURFACE) {
            SDL_EGL_DestroySurface(_this, data->egl_surface);
            data->egl_surface = EGL_NO_SURFACE;
        }
        SDL_free(data);
    }
    window->internal = NULL;
}

void MALI_SetWindowTitle(SDL_VideoDevice *_this, SDL_Window *window)
{
}

bool MALI_SetWindowPosition(SDL_VideoDevice *_this, SDL_Window *window)
{
    return SDL_Unsupported();
}

void MALI_SetWindowSize(SDL_VideoDevice *_this, SDL_Window *window)
{
    /* The framebuffer is a fixed size, so there is nothing to do here. */
}

void MALI_ShowWindow(SDL_VideoDevice *_this, SDL_Window *window)
{
    SDL_SetMouseFocus(window);
    SDL_SetKeyboardFocus(window);
}

void MALI_HideWindow(SDL_VideoDevice *_this, SDL_Window *window)
{
    SDL_SetMouseFocus(NULL);
    SDL_SetKeyboardFocus(NULL);
}

/*****************************************************************************/
/* SDL event functions                                                       */
/*****************************************************************************/
void MALI_PumpEvents(SDL_VideoDevice *_this)
{
#ifdef SDL_INPUT_LINUXEV
    SDL_EVDEV_Poll();
#endif
}

#endif /* SDL_VIDEO_DRIVER_MALI && SDL_VIDEO_OPENGL_EGL */
