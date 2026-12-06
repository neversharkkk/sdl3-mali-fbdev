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
 *  \file SDL_malivideo.h
 *
 *  Video driver for ARM Mali GPUs running on the Linux framebuffer (fbdev)
 *  platform.  It talks to ARM's proprietary libmali EGL implementation,
 *  which is compiled for the "EGL_API_FB" winsys, so no DRM/KMS subsystem
 *  is required at all.
 *
 *  This is the SDL3 port of the mali-fbdev driver that muOS and Knulli ship
 *  for SDL2 on the Allwinner H700 / A133 handhelds.  The native-window
 *  layout and the EGL call sequence are kept byte-for-byte identical to that
 *  known-good SDL2 driver so that the same libmali (r20p0) blob works.
 */
#include "../../SDL_internal.h"

#ifndef SDL_malivideo_h_
#define SDL_malivideo_h_

#include "../SDL_sysvideo.h"

#ifdef SDL_VIDEO_OPENGL_EGL
#include "../SDL_egl_c.h"
#endif

#include <linux/fb.h>
#include <sys/ioctl.h>
#include <sys/types.h>
#include <fcntl.h>
#include <unistd.h>

/* ARM's proprietary EGL (egl/src/winsys/linux/mali_egl_winsys_fbdev.c) takes
   the native window as a pointer to a small struct that starts with the
   width and the height of the framebuffer window.  This layout is copied
   verbatim from the SDL2 mali-fbdev driver used by muOS/Knulli, which is
   known to work against libmali r20p0 on the H700. */
typedef struct
{
    unsigned short width;
    unsigned short height;
} MALI_NativeDisplay;

struct SDL_VideoData
{
    int fb_fd;
};

struct SDL_DisplayData
{
    MALI_NativeDisplay native_display;
};

struct SDL_WindowData
{
#ifdef SDL_VIDEO_OPENGL_EGL
    EGLSurface egl_surface;
#endif
};

/****************************************************************************/
/* SDL_VideoDevice functions declaration                                    */
/****************************************************************************/

/* Display and window functions */
extern bool MALI_VideoInit(SDL_VideoDevice *_this);
extern void MALI_VideoQuit(SDL_VideoDevice *_this);
extern bool MALI_CreateWindow(SDL_VideoDevice *_this, SDL_Window *window, SDL_PropertiesID create_props);
extern void MALI_SetWindowTitle(SDL_VideoDevice *_this, SDL_Window *window);
extern bool MALI_SetWindowPosition(SDL_VideoDevice *_this, SDL_Window *window);
extern void MALI_SetWindowSize(SDL_VideoDevice *_this, SDL_Window *window);
extern void MALI_ShowWindow(SDL_VideoDevice *_this, SDL_Window *window);
extern void MALI_HideWindow(SDL_VideoDevice *_this, SDL_Window *window);
extern void MALI_DestroyWindow(SDL_VideoDevice *_this, SDL_Window *window);

/* Event functions */
extern void MALI_PumpEvents(SDL_VideoDevice *_this);

#endif /* SDL_malivideo_h_ */
