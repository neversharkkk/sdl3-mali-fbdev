/*
 * Minimal GLES2 link stub. See egl_stub.c for why this exists.
 * SDL3 loads every gl* entry point through SDL_LoadFunction() at runtime.
 */
#include <stddef.h>

void glClear(void) {}
void glClearColor(float r, float g, float b, float a) { (void)r; (void)g; (void)b; (void)a; }
void glGetIntegerv(unsigned int p, int *v) { (void)p; (void)v; }
void glGetFloatv(unsigned int p, float *v) { (void)p; (void)v; }
void glGetBooleanv(unsigned int p, unsigned char *v) { (void)p; (void)v; }
const unsigned char *glGetString(unsigned int n) { (void)n; return (const unsigned char *)""; }
const unsigned char *glGetStringi(unsigned int n, unsigned int i) { (void)n; (void)i; return (const unsigned char *)""; }
void glViewport(int x, int y, int w, int h) { (void)x; (void)y; (void)w; (void)h; }
void glScissor(int x, int y, int w, int h) { (void)x; (void)y; (void)w; (void)h; }
void glEnable(unsigned int c) { (void)c; }
void glDisable(unsigned int c) { (void)c; }
void glDepthFunc(unsigned int f) { (void)f; }
void glDepthMask(unsigned char m) { (void)m; }
void glStencilMask(unsigned int m) { (void)m; }
void glClearDepthf(float d) { (void)d; }
void glColorMask(unsigned char r, unsigned char g, unsigned char b, unsigned char a) { (void)r; (void)g; (void)b; (void)a; }
void glColorMaskf(float r, float g, float b, float a) { (void)r; (void)g; (void)b; (void)a; }
void glBlendFunc(unsigned int s, unsigned int d) { (void)s; (void)d; }
void glBlendFuncSeparate(unsigned int s, unsigned int d, unsigned int s2, unsigned int d2) { (void)s; (void)d; (void)s2; (void)d2; }
void glBlendEquation(unsigned int m) { (void)m; }
void glFlush(void) {}
void glFinish(void) {}
void glReadPixels(int x, int y, int w, int h, unsigned int f, unsigned int t, void *p) { (void)x; (void)y; (void)w; (void)h; (void)f; (void)t; (void)p; }
void glGenTextures(int n, unsigned int *t) { (void)n; (void)t; }
void glDeleteTextures(int n, const unsigned int *t) { (void)n; (void)t; }
void glBindTexture(unsigned int t, unsigned int i) { (void)t; (void)i; }
void glTexImage2D(unsigned int t, int l, int i, int w, int h, int b, unsigned int f, unsigned int ty, const void *d) { (void)t; (void)l; (void)i; (void)w; (void)h; (void)b; (void)f; (void)ty; (void)d; }
void glTexSubImage2D(unsigned int t, int l, int x, int y, int w, int h, unsigned int f, unsigned int ty, const void *d) { (void)t; (void)l; (void)x; (void)y; (void)w; (void)h; (void)f; (void)ty; (void)d; }
void glTexParameteri(unsigned int t, unsigned int p, int v) { (void)t; (void)p; (void)v; }
void glGetTexImage(unsigned int t, int l, unsigned int f, unsigned int ty, void *p) { (void)t; (void)l; (void)f; (void)ty; (void)p; }
void glGenerateMipmap(unsigned int t) { (void)t; }
void glActiveTexture(unsigned int u) { (void)u; }
void glCreateShader_(unsigned int t) {}
void glAttachShader(unsigned int p, unsigned int s) { (void)p; (void)s; }
void glShaderSource(unsigned int s, int c, const char *const *v, const int *l) { (void)s; (void)c; (void)v; (void)l; }
void glCompileShader(unsigned int s) { (void)s; }
void glGetShaderiv(unsigned int s, unsigned int p, int *v) { (void)s; (void)p; (void)v; }
void glGetShaderInfoLog(unsigned int s, int c, int *l, char *log) { (void)s; (void)c; (void)l; (void)log; }
void glDeleteShader(unsigned int s) { (void)s; }
void glCreateProgram_(void) {}
void glLinkProgram(unsigned int p) { (void)p; }
void glGetProgramiv(unsigned int p, unsigned int a, int *v) { (void)p; (void)a; (void)v; }
void glGetProgramInfoLog(unsigned int p, int c, int *l, char *log) { (void)p; (void)c; (void)l; (void)log; }
void glUseProgram(unsigned int p) { (void)p; }
void glDeleteProgram(unsigned int p) { (void)p; }
void glBindAttribLocation(unsigned int p, unsigned int a, const char *n) { (void)p; (void)a; (void)n; }
void glGetAttribLocation(unsigned int p, const char *n) { (void)p; (void)n; return 0; }
void glUniform1i(int l, int v) { (void)l; (void)v; }
void glUniform1f(int l, float v) { (void)l; (void)v; }
void glUniform2f(int l, float a, float b) { (void)l; (void)a; (void)b; }
void glUniform3f(int l, float a, float b, float c) { (void)l; (void)a; (void)b; (void)c; }
void glUniform4f(int l, float a, float b, float c, float d) { (void)l; (void)a; (void)b; (void)c; (void)d; }
void glUniformMatrix2fv(int l, int n, unsigned char t, const void *v) { (void)l; (void)n; (void)t; (void)v; }
void glUniformMatrix3fv(int l, int n, unsigned char t, const void *v) { (void)l; (void)n; (void)t; (void)v; }
void glUniformMatrix4fv(int l, int n, unsigned char t, const void *v) { (void)l; (void)n; (void)t; (void)v; }
void glVertexAttribPointer(unsigned int i, int s, unsigned int t, unsigned char n, const void *o) { (void)i; (void)s; (void)t; (void)n; (void)o; }
void glEnableVertexAttribArray(unsigned int i) { (void)i; }
void glDisableVertexAttribArray(unsigned int i) { (void)i; }
void glVertexAttribDivisor(unsigned int i, unsigned int d) { (void)i; (void)d; }
void glVertexAttrib4f(unsigned int i, float a, float b, float c, float d) { (void)i; (void)a; (void)b; (void)c; (void)d; }
void glVertexAttrib3f(unsigned int i, float a, float b, float c) { (void)i; (void)a; (void)b; (void)c; }
void glVertexAttrib2f(unsigned int i, float a, float b) { (void)i; (void)a; (void)b; }
void glDrawArrays(unsigned int m, int f, int c) { (void)m; (void)f; (void)c; }
void glDrawElements(unsigned int m, int c, unsigned int t, const void *i) { (void)m; (void)c; (void)t; (void)i; }
void glDrawElementsBaseVertex(unsigned int m, int c, unsigned int t, const void *i, int b) { (void)m; (void)c; (void)t; (void)i; (void)b; }
void glDrawRangeElements(unsigned int m, unsigned int s, unsigned int e, int c, unsigned int t, const void *i) { (void)m; (void)s; (void)e; (void)c; (void)t; (void)i; }
void glDrawElementsInstanced(unsigned int m, int c, unsigned int t, const void *i, int n) { (void)m; (void)c; (void)t; (void)i; (void)n; }
void glDrawArraysInstanced(unsigned int m, int f, int c, int n) { (void)m; (void)f; (void)c; (void)n; }
int glGetError(void) { return 0; }
void glPixelStorei(unsigned int p, int v) { (void)p; (void)v; }
void glBindFramebuffer(unsigned int t, unsigned int f) { (void)t; (void)f; }
void glGenFramebuffers(int n, unsigned int *f) { (void)n; (void)f; }
void glDeleteFramebuffers(int n, const unsigned int *f) { (void)n; (void)f; }
void glFramebufferTexture2D(unsigned int t, unsigned int a, unsigned int at, unsigned int f, int l) { (void)t; (void)a; (void)at; (void)f; (void)l; }
unsigned int glCheckFramebufferStatus(unsigned int t) { (void)t; return 0; }
void glGenRenderbuffers(int n, unsigned int *r) { (void)n; (void)r; }
void glBindRenderbuffer(unsigned int t, unsigned int r) { (void)t; (void)r; }
void glRenderbufferStorage(unsigned int t, unsigned int f, int w, int h) { (void)t; (void)f; (void)w; (void)h; }
void glRenderbufferStorageMultisample(unsigned int t, int s, unsigned int f, int w, int h) { (void)t; (void)s; (void)f; (void)w; (void)h; }
void glFramebufferRenderbuffer(unsigned int t, unsigned int a, unsigned int at, unsigned int r) { (void)t; (void)a; (void)at; (void)r; }
void glGetFramebufferAttachmentParameteriv(unsigned int t, unsigned int a, unsigned int p, int *v) { (void)t; (void)a; (void)p; (void)v; }
void glBlitFramebuffer(int s0, int y0, int w0, int h0, int s1, int y1, int w1, int h1, int m, int f) { (void)s0; (void)y0; (void)w0; (void)h0; (void)s1; (void)y1; (void)w1; (void)h1; (void)m; (void)f; }
void glCullFace(unsigned int f) { (void)f; }
void glFrontFace(unsigned int f) { (void)f; }
void glHint(unsigned int t, unsigned int m) { (void)t; (void)m; }
void glPolygonOffset(float f, float u) { (void)f; (void)u; }
void glLineWidth(float w) { (void)w; }
void glBindBuffer(unsigned int t, unsigned int b) { (void)t; (void)b; }
void glGenBuffers(int n, unsigned int *b) { (void)n; (void)b; }
void glDeleteBuffers(int n, const unsigned int *b) { (void)n; (void)b; }
void glBufferData(unsigned int t, long s, const void *d, unsigned int u) { (void)t; (void)s; (void)d; (void)u; }
void glBufferSubData(unsigned int t, long o, long s, const void *d) { (void)t; (void)o; (void)s; (void)d; }
void glBindVertexArray(unsigned int v) { (void)v; }
void glGenVertexArrays(int n, unsigned int *v) { (void)n; (void)v; }
void glDeleteVertexArrays(int n, const unsigned int *v) { (void)n; (void)v; }
void glEnableVertexAttribArray_(unsigned int i) { (void)i; }
