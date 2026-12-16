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
extern SVECTOR s17a_800C530C;
extern SVECTOR s17a_800C5314;
extern SVECTOR s17a_800C531C[3];
extern SVECTOR s17a_800C5334[3];
extern VECTOR  s17a_800C534C;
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


int s17a_800DFF74(MGRexWork *work)
{
    SVECTOR mov;
    SVECTOR rot;
    SVECTOR from;
    SVECTOR to;
    MATRIX  mat;
    int     n;
    int     angle;
    int     speed;
    int     dx;
    int     dz;

    if (work->field_1A64 == 0)
    {
        work->field_06FC = 2;
        work->field_075C = work->field_05F4;
        return -1;
    }

    if (work->field_1950 != 6 || (n = work->field_1960) != 1)
    {
        if (work->field_1A60 == 0)
        {
            return 0;
        }
        work->field_06FC = 2;
        work->field_075C = work->field_05F4;
        return -1;
    }

    if (work->field_1A60 == 0)
    {
        rot = DG_ZeroVector;
        rot.vy = (u_short)work->field_1A38 + (u_short)work->field_1A3C;
        DG_SetPos2(&work->field_0020, &rot);
        mov = DG_ZeroVector;
        mov.vz = work->field_1A34 - 0x1388;
        DG_PutVector(&mov, &work->field_1A68, 1);
        work->field_1A70 = (linkvarbuf[1] <= 0) ? 0xC8 : 0x190;
        work->field_1A74 = rot.vy;
        *(u_short *)&work->field_1A68.vy = *(u_short *)&work->field_1A2C.vy;
        work->field_1A60 = n;
        work->field_0604 = work->field_0C0E;
    }

    if (work->field_1A60 == 1)
    {
        DG_SetPos(&work->body[0].objs->objs[2].world);
        if (work->field_1A64 & 1)
        {
            DG_PutVector(&work->field_06B8, &from, 1);
            to = DG_ZeroVector;
            to.vx = linkvarbuf[1] > 0 ? 0 : 0x320;
        }
        else
        {
            DG_PutVector(&work->field_06C0, &from, 1);
            to = DG_ZeroVector;
            to.vx = linkvarbuf[1] > 0 ? 0 : -0x320;
        }
        DG_SetPos2(&work->field_1A68, &work->field_0028);
        DG_PutVector(&to, &to, 1);
        s17a_800E085C(&from, &to, &mat);
        RotMatrixY(work->field_0C0E - work->field_0604, &mat);
        GM_SeSetMode(&from, 0xC4, 1);
        NewBulletEx(0x520, &mat, 2, 1, 0,
                    work->field_0614, work->field_0618,
                    work->field_061C, work->field_0620);

        work->field_1A64--;

        if (work->field_1A60 == 1)
        {
        angle = work->field_1A74;
        speed = work->field_1A70;
        work->field_1A68.vx += (rsin(angle) * speed) / 4096;
        work->field_1A68.vz += (rcos(angle) * speed) / 4096;
        dx = GM_PlayerPosition.vx - work->field_1A68.vx;
        dz = GM_PlayerPosition.vz - work->field_1A68.vz;
        if (abs(dx) < 0x1388 && abs(dz) < 0x1388)
        {
            s17a_800E5E30 = 0x2D;
        }
        }
    }

    work->field_1A60++;
    if (work->field_1A60 >= (work->field_05F8 + 1) / 2)
    {
        work->field_1A60 = 1;
    }
    return 0;
}

