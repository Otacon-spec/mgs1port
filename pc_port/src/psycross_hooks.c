/*
 * psycross_hooks.c - symbols the sh1pc PsyCross fork expects from its host
 * game, plus desktop-GL entry points missing from WebGL.
 */
#include <stddef.h>

/* sh1pc's "modern" mesh renderer: not used by MGS. */
void Pc_ModernShader_Initialise(const char *s4, const char *s8, const char *s16, const char *s32)
{
    (void)s4; (void)s8; (void)s16; (void)s32;
}
unsigned int Pc_ModernShader_Get(int format) { (void)format; return 0; }
int  Pc_ModernMesh_PrepareDraw(unsigned int handle, void *binding) { (void)handle; (void)binding; return 0; }
void Pc_ModernMesh_ApplyLighting(unsigned int handle, unsigned int shader) { (void)handle; (void)shader; }

#ifdef __EMSCRIPTEN__
/* Desktop-GL calls PsyCross guards at runtime by capability; WebGL lacks them. */
void glDrawBuffer(unsigned int buf) { (void)buf; }
void glGetTexLevelParameteriv(unsigned int target, int level, unsigned int pname, int *params)
{
    (void)target; (void)level; (void)pname;
    if (params) *params = 0;
}
#endif
void Pc_ModernVertex_Upload(const void *vertices, int count) { (void)vertices; (void)count; }
