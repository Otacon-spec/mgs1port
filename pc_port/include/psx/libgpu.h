/*
 * PC port wrapper around PsyCross' libgpu.h (also reached as <libgpu.h>).
 *
 * MGS is built with USE_EXTENDED_PRIM_POINTERS=0: primitives keep the exact
 * PSX layout (a 32-bit tag = 24-bit next address + 8-bit length), which the
 * engine relies on (libdg links its packets by hand and stores z/flags in the
 * tag). A 24-bit link cannot hold a host pointer, so the OT walker rebuilds it:
 *   - offsets below 2 MB are PSX RAM, which the port maps at 0x80000000;
 *   - anything else is host static data / fiber stacks, linked (wasm32,
 *     GLOBAL_BASE=2 MB) below 16 MB.
 */
#ifndef MGS_PC_LIBGPU_WRAPPER_H
#define MGS_PC_LIBGPU_WRAPPER_H

#include "../../PsyCross/include/psx/libgpu.h"

#if !USE_EXTENDED_PRIM_POINTERS
static inline unsigned long mgs_psx_ptr24(unsigned int a)
{
    return (a != 0 && a < 0x200000u) ? (0x80000000ul | a) : (unsigned long)a;
}
#undef nextPrim
#define nextPrim(p) ((void *)(uintptr_t)mgs_psx_ptr24(((P_TAG *)(p))->addr))
#endif

#endif
