#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "common.h"
#include "libdg/libdg.h"
#include "game/game.h"

typedef struct
{
    /* 0x00 */ char  pad_00[4];
    /* 0x04 */ int   field_04;
    /* 0x08 */ char  pad_08[0x10];
    /* 0x18 */ short field_18;
} MGRexLimb;

typedef struct
{
    /* 0x0000 */ char    pad_0000[0x20];
    /* 0x0020 */ SVECTOR field_0020;
    /* 0x0028 */ short   pad_0028;
    /* 0x002A */ short   field_002A;
    /* 0x002C */ char    pad_002C[0x70];
    /* 0x009C */ OBJECT  body[3];
    /* 0x0348 */ char    pad_0348[0x3C4];
    /* 0x070C */ int     field_070C;
    /* 0x0710 */ char    pad_0710[0x1244];
    /* 0x1954 */ int     field_1954;
    /* 0x1958 */ int     field_1958;
    /* 0x195C */ int     pad_195C;
    /* 0x1960 */ int     field_1960;
} MGRexWork;

typedef struct
{
    SVECTOR vec[5];
    MATRIX  mtx;
} MGRexScratch;

extern MATRIX  DG_ZeroMatrix;
SVECTOR s17a_800C52BC[5] = {
    {     0, 0,  8000 }, {  5000, 0,     0 }, { -5000, 0,     0 },
    {  2000, 0, -5000 }, { -2000, 0, -5000 },
};

int s17a_800DE7B4(SVECTOR *pos, int angle, SVECTOR *mov, int rot)
{
    MGRexScratch *s;
    SVECTOR      *vec;
    int           i;
    int           result;

    s = (MGRexScratch *)0x1F800000;
    s->mtx = DG_ZeroMatrix;
    s->mtx.t[0] = pos->vx;
    s->mtx.t[2] = pos->vz;
    RotMatrixY(angle + rot, &s->mtx);
    DG_SetPos(&s->mtx);
    DG_MovePos(mov);
    DG_PutVector(s17a_800C52BC, s->vec, 5);

    result = 0;
    vec = s->vec;
    for (i = 5; i > 0; i--) {
        int vx;
        int vz;
        vx = vec->vx;
        vz = vec->vz;
        if (vx > 0x32C8) {
            result = -1;
        }
        if (vx < -0x32C8) {
            result = -1;
        }
        if (vz > 0x61A8) {
            result = -1;
        }
        if (vz < -0x61A8) {
            result = -1;
        }
        vec++;
    }
    return result;
}

int s17a_800DE8CC(MGRexWork *work, SVECTOR *mov, int rot)
{
    return s17a_800DE7B4(&work->field_0020, work->field_002A, mov, rot);
}

int s17a_800DE900(SVECTOR *base, VECTOR *vec, SVECTOR *out, int len)
{
    VECTOR v;
    VECTOR d;
    int    old;
    int    scale;
    int    flag;

    flag = 0;
    v = *vec;
    old = v.vx;
    if (old < -0x32C8) {
        scale = -0x32C8;
    } else if (old > 0x32C8) {
        scale = 0x32C8;
    } else {
        goto no_x;
    }
    v.vx = scale;
    scale = (v.vx - base->vx) >> 4;
    old = (old - base->vx) >> 4;
    v.vy = (v.vy - base->vy) * scale / old + base->vy;
    v.vz = (v.vz - base->vz) * scale / old + base->vz;
    flag = 1;
no_x:
    old = v.vz;
    if (old < -0x61A8) {
        scale = -0x61A8;
    } else if (old > 0x61A8) {
        scale = 0x61A8;
    } else {
        goto no_z;
    }
    v.vz = scale;
    scale = (v.vz - base->vz) >> 4;
    old = (old - base->vz) >> 4;
    v.vy = (v.vy - base->vy) * scale / old + base->vy;
    v.vx = (v.vx - base->vx) * scale / old + base->vx;
    flag = 1;
no_z:
    if (flag == 1 || len == -1) {
        d.vx = (v.vx - base->vx) >> 4;
        d.vy = (v.vy - base->vy) >> 4;
        d.vz = (v.vz - base->vz) >> 4;
        Square0(&d, &d);
        len = SquareRoot0(d.vx + d.vy + d.vz) << 4;
    }
    out->vx = v.vx;
    out->vy = v.vy;
    out->vz = v.vz;
    return len;
}

int s17a_800DEBB4(MGRexWork *work, int action, int arg)
{
    if (work->field_1960 == 1) {
        if (work->field_1954 != action) {
            work->field_1954 = action;
            work->field_1958 = arg;
            work->field_1960 = 0;
            return 1;
        }
    }
    return 0;
}

void s17a_800DEBEC(MGRexWork *work, int action, int arg)
{
    if (work->body[0].action == action) {
        return;
    }
    work->field_070C = action;
    GM_ConfigObjectAction(&work->body[0], action, 0, arg);
    GM_ConfigObjectAction(&work->body[1], action, 0, arg);
    GM_ConfigObjectAction(&work->body[2], action, 0, arg);
}

void s17a_800DEC6C(MGRexWork *work)
{
    MGRexLimb *limb;

    limb = (MGRexLimb *)work->body[0].m_ctrl;
    if (limb->field_18 != 1) {
        return;
    }
    limb->field_18 = 0;
    ((MGRexLimb *)work->body[1].m_ctrl)->field_18 = 0;
    ((MGRexLimb *)work->body[2].m_ctrl)->field_18 = 0;
}

void s17a_800DECA8(MGRexWork *work)
{
    MGRexLimb *limb;

    limb = (MGRexLimb *)work->body[0].m_ctrl;
    if (limb->field_04 == 1) {
        return;
    }
    limb->field_18 = 1;
    ((MGRexLimb *)work->body[1].m_ctrl)->field_18 = 1;
    ((MGRexLimb *)work->body[2].m_ctrl)->field_18 = 1;
}
