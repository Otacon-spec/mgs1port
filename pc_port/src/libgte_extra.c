/*
 * libgte_extra.c - PSY-Q libgte functions MGS uses that PsyCross lacks.
 * Built on PsyCross' GTE emulation where the original used the GTE, so the
 * fixed-point results follow the hardware.
 */
#include <stdint.h>
#include <math.h>
#include <psx/types.h>
#include <psx/libgte.h>
#include <psx/inline_c.h>
#include "libgte_extra.h"

/* v1 = v0 * v0 per component (GTE sqr, sf=0) */
VECTOR *Square0(VECTOR *v0, VECTOR *v1)
{
    gte_ldlvl(v0);
    gte_sqr0();
    gte_stlvnl(v1);
    return v1;
}

/* r = (v0 x v1) >> 12 */
void OuterProduct12(VECTOR *v0, VECTOR *v1, VECTOR *v2)
{
    int64_t x = (int64_t)v0->vy * v1->vz - (int64_t)v0->vz * v1->vy;
    int64_t y = (int64_t)v0->vz * v1->vx - (int64_t)v0->vx * v1->vz;
    int64_t z = (int64_t)v0->vx * v1->vy - (int64_t)v0->vy * v1->vx;
    v2->vx = (int)(x >> 12);
    v2->vy = (int)(y >> 12);
    v2->vz = (int)(z >> 12);
}

/* Normalise to length 4096 (1.0 in 4.12); returns the squared length. */
long VectorNormal(VECTOR *v0, VECTOR *v1)
{
    int64_t sq = (int64_t)v0->vx * v0->vx + (int64_t)v0->vy * v0->vy + (int64_t)v0->vz * v0->vz;
    if (sq == 0)
    {
        v1->vx = v1->vy = v1->vz = 0;
        return 0;
    }
    double inv = 4096.0 / sqrt((double)sq);
    v1->vx = (int)(v0->vx * inv);
    v1->vy = (int)(v0->vy * inv);
    v1->vz = (int)(v0->vz * inv);
    return (long)sq;
}

long VectorNormalSS(SVECTOR *v0, SVECTOR *v1)
{
    int64_t sq = (int64_t)v0->vx * v0->vx + (int64_t)v0->vy * v0->vy + (int64_t)v0->vz * v0->vz;
    if (sq == 0)
    {
        v1->vx = v1->vy = v1->vz = 0;
        return 0;
    }
    double inv = 4096.0 / sqrt((double)sq);
    v1->vx = (short)(v0->vx * inv);
    v1->vy = (short)(v0->vy * inv);
    v1->vz = (short)(v0->vz * inv);
    return (long)sq;
}

MATRIX *RotMatrixYXZ_gte(SVECTOR *r, MATRIX *m)
{
    return RotMatrixYXZ(r, m);
}

/* Rz*Ry*Rx, as the retail libgte (0x80093F08) computes it. */
MATRIX *RotMatrixZYX(SVECTOR *r, MATRIX *m)
{
    return RotMatrixZYX_gte(r, m);
}

MATRIX *RotMatrix_gte(SVECTOR *r, MATRIX *m)
{
    return RotMatrix(r, m);
}

void ReadRotMatrix(MATRIX *m)
{
    gte_ReadRotMatrix(m);
}

/* m1 = (current GTE rotation matrix) * m0, as three rtir passes over the
   columns of m0 (same as libdg's DG_MulRotMatrix0). */
MATRIX *MulRotMatrix0(MATRIX *m0, MATRIX *m1)
{
    MATRIX r;
    short  out[3][3];
    int    i, j;

    gte_ReadRotMatrix(&r);
    for (j = 0; j < 3; j++)
    {
        for (i = 0; i < 3; i++)
        {
            int v = (r.m[i][0] * m0->m[0][j] + r.m[i][1] * m0->m[1][j] + r.m[i][2] * m0->m[2][j]) >> 12;
            if (v > 32767) v = 32767;
            if (v < -32768) v = -32768;
            out[i][j] = (short)v;
        }
    }
    for (i = 0; i < 3; i++)
    {
        for (j = 0; j < 3; j++)
        {
            m1->m[i][j] = out[i][j];
        }
    }
    return m1;
}

/* r = v0 x v1 (no shift) */
void OuterProduct0(VECTOR *v0, VECTOR *v1, VECTOR *v2)
{
    int64_t x = (int64_t)v0->vy * v1->vz - (int64_t)v0->vz * v1->vy;
    int64_t y = (int64_t)v0->vz * v1->vx - (int64_t)v0->vx * v1->vz;
    int64_t z = (int64_t)v0->vx * v1->vy - (int64_t)v0->vy * v1->vx;
    v2->vx = (int)x;
    v2->vy = (int)y;
    v2->vz = (int)z;
}

/* VectorNormal with a short vector result. */
long VectorNormalS(VECTOR *v0, SVECTOR *v1)
{
    int64_t sq = (int64_t)v0->vx * v0->vx + (int64_t)v0->vy * v0->vy + (int64_t)v0->vz * v0->vz;
    if (sq == 0)
    {
        v1->vx = v1->vy = v1->vz = 0;
        return 0;
    }
    double inv = 4096.0 / sqrt((double)sq);
    v1->vx = (short)(v0->vx * inv);
    v1->vy = (short)(v0->vy * inv);
    v1->vz = (short)(v0->vz * inv);
    return (long)sq;
}
