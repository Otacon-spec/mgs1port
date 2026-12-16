#include "game/game.h"
#include "takabe/thing.h"

typedef struct _Work
{
    GV_ACT   actor;
    char     pad_20[0x10];
    CONTROL  control;        /* 0x30 */
    MATRIX  *field_AC;       /* 0xAC */
    char     pad_B0[0x228];
    TARGET   target2;        /* 0x2D8 */
    char     pad_320[0x280];
    HZD_SEG  segs[8];        /* 0x5A0 */
} Work;

const SVECTOR       s19a_svec_800E0350 = { 0, 0, 2250, 0 };
extern SVECTOR       s19a_800C385C[4];   /* 0x800C385C */
extern SVECTOR       s19a_800C387C[2];   /* 0x800C387C */
extern SVECTOR       s19a_800C388C;      /* 0x800C388C */
extern unsigned char s19a_800C3824[];    /* 0x800C3824 */

extern CONTROL *GM_WhereList[96];
extern int      GM_N_WhereList;

extern void RotTransSV(SVECTOR *v0, SVECTOR *v1, long *flag);

void s19a_800D9BBC(SVECTOR *arg0, short *arg1, int arg2, int arg3)
{
    SVECTOR sp10;
    SVECTOR sp18;
    SVECTOR sp20;
    SVECTOR sp28;
    MATRIX  mat;
    long    flag;

    sp20 = s19a_svec_800E0350;
    sp28 = DG_ZeroVector;
    sp28.vz = arg3;

    mat = DG_ZeroMatrix;
    RotMatrixY(*arg1, &mat);
    SetRotMatrix(&mat);
    SetTransMatrix(&mat);

    RotTransSV(&sp20, &sp20, &flag);
    RotTransSV(&sp28, &sp18, &flag);
    GV_AddVec3(arg0, &sp18, arg0);

    mat = DG_ZeroMatrix;
    RotMatrixY(arg2, &mat);
    SetRotMatrix(&mat);

    RotTransSV(&sp28, &sp10, &flag);
    GV_AddVec3(&sp20, &sp10, &sp10);
    GV_SubVec3(&sp10, &sp18, &sp20);

    *arg1 = ratan2(sp20.vx, sp20.vz);
}

void s19a_800D9DBC(Work *work)
{
    HZD_SEG *seg;
    MATRIX  *mat;
    int      i;

    seg = work->segs;
    mat = work->field_AC;

    for (i = 0; i < 4; i++)
    {
        s19a_800C385C[i].vy = 0;
        s19a_800C385C[(i + 1) & 3].vy = 1000;
        THING_Hzd_800C45C4(seg++, mat, &s19a_800C385C[i], &s19a_800C385C[(i + 1) & 3]);
    }

    for (i = 0; i < 4; i++)
    {
        s19a_800C385C[i].vy = 1000;
        s19a_800C385C[(i + 1) & 3].vy = 2000;
        THING_Hzd_800C45C4(seg++, mat, &s19a_800C385C[i], &s19a_800C385C[(i + 1) & 3]);
    }
}

void s19a_800D9E98(Work *work, int arg1)
{
    TARGET  *trg;
    CONTROL *control;
    int      idx;
    int      ret;

    idx = 0;
    control = &work->control;
    if (arg1 <= 0)
    {
        idx = 1;
        arg1 = -arg1;
    }

    trg = &work->target2;
    GM_SetPowerTarget(trg, POWER_DECREASE, ATK_BLAST, 0x100, 0, &DG_ZeroVector);
    DG_SetPos2(&control->mov, &control->rot);
    DG_PutVector(&s19a_800C387C[idx], &trg->center, 1);

    s19a_800C388C.vz = arg1 / 2;
    DG_RotVector(&s19a_800C388C, &trg->force, 1);

    ret = GM_PowerTarget(trg);
    work->target2.vital = 0x100;
    work->target2.damaged &= ~TARGET_POWER;
    if (ret)
    {
        GM_SeSetMode(&trg->center, 0x25, 1);
        NewPadVibration(s19a_800C3824, 2);
    }
}

int s19a_800D9FA8(void)
{
    CONTROL **ctrl;
    int       count;
    int       ret;

    ret = 0;
    count = GM_N_WhereList;
    ctrl = GM_WhereList;
    for (; count > 0; count--, ctrl++)
    {
        if ((*ctrl)->name == 0x95F2)
        {
            ret = 1;
        }
        if ((*ctrl)->name == 0x3D2C)
        {
            ret = 1;
        }
    }

    return ret;
}
