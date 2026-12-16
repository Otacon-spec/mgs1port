/*
 * gte_mgs_manual.h - GTE store macros that target primitive fields.
 * The PSX versions use hardcoded byte offsets into POLY_* structs; PsyCross
 * primitives carry a wider tag on 64-bit hosts, so address the fields by name.
 * Storing a whole 32-bit word at &r0 also writes the code byte, as on PSX.
 */
#ifndef MGS_GTE_MANUAL_H
#define MGS_GTE_MANUAL_H
#include <stdint.h>
#include <inline_c.h>

#define _MGS_STXY(p, f, reg) (*(uint32_t *)&(p)->f = MFC2(reg))
#define _MGS_STRGB(p, f, reg) (*(uint32_t *)&(p)->f = MFC2(reg))

#define _MGS_STSXY3(T, r0) do { T *_p = (T *)(r0); \
    _MGS_STXY(_p, x0, 12); _MGS_STXY(_p, x1, 13); _MGS_STXY(_p, x2, 14); } while (0)
#define _MGS_STRGB3(T, r0) do { T *_p = (T *)(r0); \
    _MGS_STRGB(_p, r0, 20); _MGS_STRGB(_p, r1, 21); _MGS_STRGB(_p, r2, 22); } while (0)

#define gte_stsxy3_f3(r0)  _MGS_STSXY3(POLY_F3, r0)
#define gte_stsxy3_f4(r0)  _MGS_STSXY3(POLY_F4, r0)
#define gte_stsxy3_ft3(r0) _MGS_STSXY3(POLY_FT3, r0)
#define gte_stsxy3_ft4(r0) _MGS_STSXY3(POLY_FT4, r0)
#define gte_stsxy3_g3(r0)  _MGS_STSXY3(POLY_G3, r0)
#define gte_stsxy3_g4(r0)  _MGS_STSXY3(POLY_G4, r0)
#define gte_stsxy3_gt3(r0) _MGS_STSXY3(POLY_GT3, r0)
#define gte_stsxy3_gt4(r0) _MGS_STSXY3(POLY_GT4, r0)

#define gte_strgb3_g3(r0)  _MGS_STRGB3(POLY_G3, r0)
#define gte_strgb3_g4(r0)  _MGS_STRGB3(POLY_G4, r0)
#define gte_strgb3_gt3(r0) _MGS_STRGB3(POLY_GT3, r0)
#define gte_strgb3_gt4(r0) _MGS_STRGB3(POLY_GT4, r0)

#endif
