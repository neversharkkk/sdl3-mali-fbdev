/*
 * Minimal EGL/GLES link stubs.
 *
 * SDL3 resolves every EGL/GLES entry point at runtime:
 *   - SDL_EGL_LoadLibrary() -> SDL_LoadObject("libEGL.so.1")   (dlopen)
 *   - SDL_EGL_LoadLibrary() -> SDL_LoadObject("libGLESv2.so.2")(dlopen)
 *   - all gl*/egl* symbols via SDL_LoadFunction()/eglGetProcAddress
 *
 * So the *shared* SDL3 binary has no link-time dependency on them.
 * These stubs exist only so that -Wl,--no-undefined (which SDL3 enables
 * for shared builds) has nothing left to complain about on hosts that
 * lack a real EGL implementation.
 *
 * On the device the real implementations are loaded at runtime:
 *   /usr/lib/libEGL.so.1     -> libmali.so (ARM proprietary, r20p0)
 *   /usr/lib/libGLESv2.so.2  -> libmali.so
 */
#include <stddef.h>

/* EGL core */
void *eglGetDisplay(void *d) { (void)d; return NULL; }
void *eglGetPlatformDisplay(void *p, void *n, const void *a) { (void)p; (void)n; (void)a; return NULL; }
void *eglGetPlatformDisplayEXT(void *p, void *n, const void *a) { (void)p; (void)n; (void)a; return NULL; }
unsigned int eglInitialize(void *d, int *mj, int *mn) { (void)d; (void)mj; (void)mn; return 0; }
unsigned int eglTerminate(void *d) { (void)d; return 0; }
void *eglChooseConfig(void *d, const int *a, void *c, int n, int *num) { (void)d; (void)a; (void)c; (void)n; (void)num; return NULL; }
unsigned int eglGetConfigAttrib(void *d, void *c, int at, int *v) { (void)d; (void)c; (void)at; (void)v; return 0; }
void *eglCreateWindowSurface(void *d, void *c, void *w, const int *a) { (void)d; (void)c; (void)w; (void)a; return NULL; }
void *eglCreatePbufferSurface(void *d, void *c, const int *a) { (void)d; (void)c; (void)a; return NULL; }
unsigned int eglDestroySurface(void *d, void *s) { (void)d; (void)s; return 0; }
void *eglCreateContext(void *d, void *c, void *p, const int *a) { (void)d; (void)c; (void)p; (void)a; return NULL; }
unsigned int eglDestroyContext(void *d, void *c) { (void)d; (void)c; return 0; }
unsigned int eglMakeCurrent(void *d, void *s, void *s2, void *c) { (void)d; (void)s; (void)s2; (void)c; return 0; }
unsigned int eglSwapBuffers(void *d, void *s) { (void)d; (void)s; return 0; }
unsigned int eglSwapInterval(void *d, int i) { (void)d; (void)i; return 0; }
int eglGetError(void) { return 0; }
const char *eglQueryString(void *d, int n) { (void)d; (void)n; return ""; }
unsigned int eglBindAPI(unsigned int a) { (void)a; return 0; }
unsigned int eglGetDisplayAttrib(void *d, int at, int *v) { (void)d; (void)at; (void)v; return 0; }
unsigned int eglQuerySurface(void *d, void *s, int at, int *v) { (void)d; (void)s; (void)at; (void)v; return 0; }
void *eglGetProcAddress(const char *n) { (void)n; return NULL; }
void *eglWaitNative(void) { return NULL; }
void *eglWaitGL(void) { return NULL; }
void *eglCreateSyncKHR(void *d, void *c, int at, int *v) { (void)d; (void)c; (void)at; (void)v; return NULL; }
void *eglDestroySyncKHR(void *d, void *s) { (void)d; (void)s; return NULL; }
int eglClientWaitSyncKHR(void *s, int f, unsigned long long t) { (void)s; (void)f; (void)t; return 0; }
int eglWaitSyncKHR(void *d, void *s, int f, unsigned long long t) { (void)d; (void)s; (void)f; (void)t; return 0; }
