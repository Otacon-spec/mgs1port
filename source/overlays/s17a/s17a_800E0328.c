#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "common.h"
#include "libgv/libgv.h"
#include "libdg/libdg.h"
#include "game/game.h"
#include "game/target.h"
#include "okajima/bullet.h"

typedef struct { MATRIX m; VECTOR v1, v2, v3; MATRIX m1; MATRIX m2; } SCRATCH;

typedef struct
{
    /* 0x0000 */ char     pad_0000[0x20];
    /* 0x0020 */ SVECTOR  field_0020;
    /* 0x0028 */ SVECTOR  field_0028;
    /* 0x0030 */ char     pad_0030[0x9C - 0x30];
    /* 0x009C */ OBJECT   body[3];
    /* 0x0348 */ MATRIX   light;
    /* 0x0368 */ char     pad_0368[0x39C - 0x368];
    /* 0x039C */ TARGET   field_039C;
    /* 0x03E4 */ TARGET   field_03E4;
    /* 0x042C */ char     pad_042C[0x5F4 - 0x42C];
    /* 0x05F4 */ int      field_05F4;
    /* 0x05F8 */ int      field_05F8;
    /* 0x05FC */ char     pad_05FC[0x604 - 0x5FC];
    /* 0x0604 */ int      field_0604;
    /* 0x0608 */ char     pad_0608[0x614 - 0x608];
    /* 0x0614 */ int      field_0614;
    /* 0x0618 */ int      field_0618;
    /* 0x061C */ int      field_061C;
    /* 0x0620 */ int      field_0620;
    /* 0x0624 */ char     pad_0624[0x628 - 0x624];
    /* 0x0628 */ int      field_0628;
    /* 0x062C */ char     pad_062C[0x644 - 0x62C];
    /* 0x0644 */ int      field_0644;
    /* 0x0648 */ char     pad_0648[0x6B8 - 0x648];
    /* 0x06B8 */ SVECTOR  field_06B8;
    /* 0x06C0 */ SVECTOR  field_06C0;
    /* 0x06C8 */ char     pad_06C8[0x6FC - 0x6C8];
    /* 0x06FC */ int      field_06FC;
    /* 0x0700 */ char     pad_0700[0x75C - 0x700];
    /* 0x075C */ int      field_075C;
    /* 0x0760 */ char     pad_0760[0x764 - 0x760];
    /* 0x0764 */ int      field_0764;
    /* 0x0768 */ int      field_0768;
    /* 0x076C */ char     pad_076C[0x794 - 0x76C];
    /* 0x0794 */ short    field_0794;
    /* 0x0796 */ short    field_0796;
    /* 0x0798 */ short    field_0798;
    /* 0x079A */ short    field_079A;
    /* 0x079C */ char     pad_079C[0xC0E - 0x79C];
    /* 0x0C0E */ short    field_0C0E;
    /* 0x0C10 */ char     pad_0C10[0x18C0 - 0xC10];
    /* 0x18C0 */ OBJECT_NO_ROTS field_18C0;
    /* 0x18E4 */ OBJECT_NO_ROTS field_18E4;
    /* 0x1908 */ char     pad_1908[0x1948 - 0x1908];
    /* 0x1948 */ short   *field_1948;
    /* 0x194C */ short   *field_194C;
    /* 0x1950 */ int      field_1950;
    /* 0x1954 */ char     pad_1954[0x1960 - 0x1954];
    /* 0x1960 */ int      field_1960;
    /* 0x1964 */ char     pad_1964[0x1970 - 0x1964];
    /* 0x1970 */ int      field_1970;
    /* 0x1974 */ int      field_1974;
    /* 0x1978 */ int      field_1978;
    /* 0x197C */ int      field_197C;
    /* 0x1980 */ char     pad_1980[0x1A2C - 0x1980];
    /* 0x1A2C */ SVECTOR  field_1A2C;
    /* 0x1A34 */ u_short  field_1A34;
    /* 0x1A36 */ u_short  field_1A36;
    /* 0x1A38 */ int      field_1A38;
    /* 0x1A3C */ int      field_1A3C;
    /* 0x1A40 */ char     pad_1A40[0x1A60 - 0x1A40];
    /* 0x1A60 */ int      field_1A60;
    /* 0x1A64 */ int      field_1A64;
    /* 0x1A68 */ SVECTOR  field_1A68;
    /* 0x1A70 */ int      field_1A70;
    /* 0x1A74 */ int      field_1A74;
    /* 0x1A78 */ int      field_1A78;
} MGRexWork;

extern VECTOR  s17a_800C52FC;
SVECTOR s17a_800C530C = { -512, 200, 0 };
SVECTOR s17a_800C5314 = { -512, -200, 0 };
SVECTOR s17a_800C531C[3] = {
    { 400, -434, 5098 }, { -400, -878, 5450 }, { 400, -1322, 5802 },
};
SVECTOR s17a_800C5334[3] = {
    { -400, -434, 5098 }, { 400, -878, 5450 }, { -400, -1322, 5802 },
};
VECTOR  s17a_800C534C = { 0, -4096, 0 };
extern int     s17a_800E5E30;
extern int     GM_GameOverTimer;

extern int   s17a_800DEBB4(MGRexWork *work, int action, int arg);
extern int   sna_ration_available_8004FB4C(void);
extern void *s17a_800E2EE4(MATRIX *mat);
extern void *s17a_800E1140(MATRIX *world, SVECTOR *target_pos, int side);
extern int   s17a_800E27F0(DG_OBJ *obj, int a1, int a2, int a3);

int  s17a_800DFAE8(MGRexWork *work);
int  s17a_800DFF74(MGRexWork *work);
int  s17a_800E0328(MGRexWork *work);
int  s17a_800E0710(MGRexWork *work);
void s17a_800E085C(SVECTOR *from, SVECTOR *to, MATRIX *mat);


int s17a_800E0328(MGRexWork *work)
{
    MATRIX    m;
    MATRIX    mat;
    SVECTOR   rot;
    SVECTOR  *rotp;
    SVECTOR  *off;
    MATRIX   *mtx;
    OBJECT_NO_ROTS *obj;

    if (work->field_1A64 == 0)
    {
        work->field_06FC = 2;
        work->field_0768 = 0x3C;
        return -1;
    }
    if (work->field_1950 != 4 || work->field_1960 != 1)
    {
        if (work->field_1A60 == 0)
        {
            return 0;
        }
        work->field_06FC = 2;
        work->field_0768 = 0x3C;
        return -1;
    }

    if (work->field_1A60 == 0)
    {
        *(SVECTOR *)&work->field_1A68 = *(SVECTOR *)&work->field_1A2C;
        if (work->field_1A38 > 0)
        {
            work->field_1A60 = 1;
            work->field_1978++;
            if (work->field_1978 >= 3)
            {
                work->field_1978 = 0;
            }
        }
        else
        {
            work->field_1A60 = 2;
            work->field_197C++;
            if (work->field_197C >= 3)
            {
                work->field_197C = 0;
            }
        }
    }

    if (work->field_1A64 == 0x6E || work->field_1A64 == 0x64 ||
        work->field_1A64 == 0x50 || work->field_1A64 == 0x3C)
    {
        if (work->field_1A60 == 1)
        {
            rotp = &s17a_800C530C;
            mtx = &work->body[1].objs->objs[1].world;
            off = s17a_800C531C + work->field_1978;
        }
        else
        {
            rotp = &s17a_800C5314;
            mtx = &work->body[2].objs->objs[1].world;
            off = s17a_800C5334 + work->field_197C;
        }

        if (work->field_1A64 == 0x6E)
        {
            if (work->field_1A60 == 1)
            {
                if (work->field_1970 < 3)
                {
                    obj = &work->field_18C0;
                    GM_FreeObject((OBJECT *)obj);
                    GM_InitObjectNoRots(obj,
                                        GV_StrCode("l_hatch2") + work->field_1970,
                                        0x15D, 0);
                    GM_ConfigObjectLight((OBJECT *)obj, &work->light);
                    GM_ConfigObjectRoot((OBJECT *)obj, &work->body[1], 1);
                    rot = *rotp;
                    if (work->field_1970 != 0)
                    {
                        rot.vy = 0x190;
                    }
                    else
                    {
                        rot.vy = -0x190;
                    }
                    RotMatrix_gte(&rot, &mat);
                    DG_SetPos(mtx);
                    DG_MovePos(off);
                    ReadRotMatrix(&m);
                    MulMatrix0(&m, &mat, &m);
                    s17a_800E2EE4(&m);
                    work->field_1970++;
                }
            }
            else
            {
                if (work->field_1974 < 3)
                {
                    obj = &work->field_18E4;
                    GM_FreeObject((OBJECT *)obj);
                    GM_InitObjectNoRots(obj,
                                        GV_StrCode("l_hatch2") + work->field_1974,
                                        0x15D, 0);
                    GM_ConfigObjectLight((OBJECT *)obj, &work->light);
                    GM_ConfigObjectRoot((OBJECT *)obj, &work->body[2], 1);
                    rot = *rotp;
                    if (work->field_1974 != 0)
                    {
                        rot.vy = -0x190;
                    }
                    else
                    {
                        rot.vy = 0x190;
                    }
                    RotMatrix_gte(&rot, &mat);
                    DG_SetPos(mtx);
                    DG_MovePos(off);
                    ReadRotMatrix(&m);
                    MulMatrix0(&m, &mat, &m);
                    s17a_800E2EE4(&m);
                    work->field_1974++;
                }
            }
        }
        else
        {
            RotMatrix_gte(rotp, &mat);
            DG_SetPos(mtx);
            DG_MovePos(off);
            ReadRotMatrix(&m);
            MulMatrix0(&m, &mat, &m);
            s17a_800E1140(&m, &work->field_1A2C, 2);
        }
    }

    work->field_1A64--;
    return 0;
}

int s17a_800E0710(MGRexWork *work)
{
    SVECTOR vec;
    DG_OBJ *obj;
    int     power;

    if (work->field_1950 == 0 && work->field_1960 == 1) {
        work->field_06FC = 2;
        *work->field_1948 = 8;
        *work->field_194C = 8;
        s17a_800DEBB4(work, 0, 0);
        return -1;
    }

    if (work->field_1A60 == 0) {
        work->field_1A60 = 1;
    }

    work->field_1A64--;

    obj = &work->body[1].objs->objs[8];
    vec.vx = obj->world.t[0];
    vec.vy = obj->world.t[1];
    vec.vz = obj->world.t[2];
    GM_MoveTarget(&work->field_039C, &vec);

    obj = &work->body[2].objs->objs[8];
    vec.vx = obj->world.t[0];
    vec.vy = obj->world.t[1];
    vec.vz = obj->world.t[2];
    GM_MoveTarget(&work->field_03E4, &vec);

    power = GM_PowerTarget(&work->field_039C);
    power += GM_PowerTarget(&work->field_03E4);

    if (power != 0) {
        if (GM_GameOverTimer != 0) {
            return 0;
        }
        if (sna_ration_available_8004FB4C() != 0) {
            return 0;
        }
        work->field_1A64 = -1;
    }
    return 0;
}

void s17a_800E085C(SVECTOR *from, SVECTOR *to, MATRIX *mat)
{
    VECTOR diff;
    VECTOR dir;
    VECTOR side;

    mat->t[0] = from->vx;
    mat->t[1] = from->vy;
    mat->t[2] = from->vz;

    diff.vx = to->vx - from->vx;
    diff.vy = to->vy - from->vy;
    diff.vz = to->vz - from->vz;

    OuterProduct12(&s17a_800C534C, &diff, &side);
    VectorNormal(&side, &side);
    VectorNormal(&diff, &diff);
    OuterProduct12(&diff, &side, &dir);

    mat->m[0][0] = side.vx;
    mat->m[0][1] = dir.vx;
    mat->m[0][2] = diff.vx;
    mat->m[1][0] = side.vy;
    mat->m[1][1] = dir.vy;
    mat->m[1][2] = diff.vy;
    mat->m[2][0] = side.vz;
    mat->m[2][1] = dir.vz;
    mat->m[2][2] = diff.vz;
}
