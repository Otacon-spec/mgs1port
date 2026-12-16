/*
 * gte_mgs_pgxp.h - Hook PsyCross's DuckStation-style shadow-memory PGXP into
 * MGS's GTE screen-coordinate store macros. All helpers no-op when
 * g_PsxUsePgxp == 0.
 */
#ifndef MGS_GTE_PGXP_H
#define MGS_GTE_PGXP_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif
extern void PGXP_StoreAddr(void *addr, int slot);
extern void Shadow_Copy(void *dst, const void *src);
#ifdef __cplusplus
}
#endif

#undef gte_stsxy
#define gte_stsxy( r0 ) do { void *_a = (void *)(uintptr_t)(r0); (*(uint32_t *)_a) = MFC2(14); PGXP_StoreAddr(_a, 2); } while (0)
#undef gte_stsxy2
#define gte_stsxy2( r0 ) do { void *_a = (void *)(uintptr_t)(r0); (*(uint32_t *)_a) = MFC2(14); PGXP_StoreAddr(_a, 2); } while (0)
#undef gte_stsxy1
#define gte_stsxy1( r0 ) do { void *_a = (void *)(uintptr_t)(r0); (*(uint32_t *)_a) = MFC2(13); PGXP_StoreAddr(_a, 1); } while (0)
#undef gte_stsxy0
#define gte_stsxy0( r0 ) do { void *_a = (void *)(uintptr_t)(r0); (*(uint32_t *)_a) = MFC2(12); PGXP_StoreAddr(_a, 0); } while (0)

#undef gte_stsxy01
#define gte_stsxy01( r0, r1 ) do { \
    void *_a0 = (void *)(uintptr_t)(r0); void *_a1 = (void *)(uintptr_t)(r1); \
    (*(uint32_t *)_a0) = MFC2(12); PGXP_StoreAddr(_a0, 0); \
    (*(uint32_t *)_a1) = MFC2(13); PGXP_StoreAddr(_a1, 1); \
} while (0)

#undef gte_stsxy01c
#define gte_stsxy01c( r0 ) do { \
    char *_b = (char *)(uintptr_t)(r0); \
    (*(uint32_t *)(_b + 0)) = MFC2(12); PGXP_StoreAddr(_b + 0, 0); \
    (*(uint32_t *)(_b + 4)) = MFC2(13); PGXP_StoreAddr(_b + 4, 1); \
} while (0)

#undef gte_stsxy3
#define gte_stsxy3( r0, r1, r2 ) do { \
    void *_a0 = (void *)(uintptr_t)(r0); void *_a1 = (void *)(uintptr_t)(r1); void *_a2 = (void *)(uintptr_t)(r2); \
    (*(uint32_t *)_a0) = MFC2(12); PGXP_StoreAddr(_a0, 0); \
    (*(uint32_t *)_a1) = MFC2(13); PGXP_StoreAddr(_a1, 1); \
    (*(uint32_t *)_a2) = MFC2(14); PGXP_StoreAddr(_a2, 2); \
} while (0)

#undef gte_stsxy3c
#define gte_stsxy3c( r0 ) do { \
    char *_b = (char *)(uintptr_t)(r0); \
    (*(uint32_t *)(_b + 0)) = MFC2(12); PGXP_StoreAddr(_b + 0, 0); \
    (*(uint32_t *)(_b + 4)) = MFC2(13); PGXP_StoreAddr(_b + 4, 1); \
    (*(uint32_t *)(_b + 8)) = MFC2(14); PGXP_StoreAddr(_b + 8, 2); \
} while (0)

#undef _MGS_STSXY3
#define _MGS_STSXY3(T, r0) do { T *_p = (T *)(r0); \
    _MGS_STXY(_p, x0, 12); PGXP_StoreAddr(&_p->x0, 0); \
    _MGS_STXY(_p, x1, 13); PGXP_StoreAddr(&_p->x1, 1); \
    _MGS_STXY(_p, x2, 14); PGXP_StoreAddr(&_p->x2, 2); \
} while (0)

#endif
