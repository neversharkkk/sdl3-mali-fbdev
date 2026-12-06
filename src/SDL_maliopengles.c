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
 *  \file SDL_maliopengles.c
 *
 *  OpenGL ES support for the ARM Mali fbdev video driver.
 */
#include "../../SDL_internal.h"

#if defined(SDL_VIDEO_DRIVER_MALI) && defined(SDL_VIDEO_OPENGL_EGL)

#include "SDL_malivideo.h"
#include "SDL_maliopengles.h"

/* EGL implementation of SDL OpenGL support */

bool MALI_GLES_LoadLibrary(SDL_VideoDevice *_this, const char *path)
{
    /* This driver can only ever expose an OpenGL ES context on top of ARM's
       proprietary fbdev EGL implementation.  Some applications ask for a
       desktop GL profile by accident (or by default), which would make SDL
       try to load libGL.so.1 and then fail with EGL_BAD_MATCH in
       eglBindAPI(), so pin the profile to ES 3 here. */
    if (_this->gl_config.profile_mask != SDL_GL_CONTEXT_PROFILE_ES) {
        _this->gl_config.profile_mask = SDL_GL_CONTEXT_PROFILE_ES;
    }
    if (_this->gl_config.major_version < 3) {
        _this->gl_config.major_version = 3;
        _this->gl_config.minor_version = 0;
    }

    /* EGL_DEFAULT_DISPLAY lets ARM's fbdev winsys open /dev/fb0 itself.
       A platform of 0 means "let the implementation decide", which keeps us
       on the legacy eglGetDisplay() path that libmali actually implements. */
    return SDL_EGL_LoadLibrary(_this, path, EGL_DEFAULT_DISPLAY, 0);
}

SDL_EGL_CreateContext_impl(MALI)
SDL_EGL_SwapWindow_impl(MALI)
SDL_EGL_MakeCurrent_impl(MALI)

#endif /* SDL_VIDEO_DRIVER_MALI && SDL_VIDEO_OPENGL_EGL */
