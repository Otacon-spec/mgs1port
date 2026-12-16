#include "game/game.h"

#define EXEC_LEVEL GV_ACTOR_AFTER

typedef struct _Work
{
    GV_ACT         actor;
    void          *field_20;
    int            field_24;
    CONTROL        control;
    TARGET        *target;
    OBJECT         field_A8;
    OBJECT         field_18C;
    MATRIX         field_270[2];
    TARGET         target2;
    OBJECT_NO_ROTS field_2F8;
    OBJECT_NO_ROTS field_31C;
    MATRIX         field_340[2];
    VECTOR         field_380;
    VECTOR         field_390;
    SVECTOR        field_3A0;
    SVECTOR        field_3A8;
    SVECTOR        field_3B0;
    SVECTOR        field_3B8;
    SVECTOR        field_3C0;
    short          field_3C8;
    short          field_3CA;
    int            field_3CC;
    int            field_3D0;
    int            field_3D4;
    int            field_3D8;
    int            field_3DC;
    int            field_3E0;
    int            field_3E4;
    int            field_3E8;
    int            field_3EC;
    char           pad_3F0[0x8];
    void         (*field_3F8)(struct _Work *);
} Work;

typedef struct _JEEP_SYSTEM
{
    char     pad1[0x4];
    CONTROL *control;
    SVECTOR *field_08;
    char     pad2[0xC];
    SVECTOR  pos;
    SVECTOR  field_20;
    VECTOR   field_28;
    char     pad3[0x10];
    int      field_48;
    int      field_4C;
    int      field_50;
    char     pad4[0x18];
    OBJECT  *field_6C;
} JEEP_SYSTEM;

extern JEEP_SYSTEM Takabe_JeepSystem;
extern Work       *s19b_dword_800DE64C;

extern void  s19b_jeep_mrl_800D2E78(Work *work);
extern void  s19b_jeep_mrl_800D3928(Work *work);
extern void *s19b_jeep_mrl_800D40D4(CONTROL *control, MATRIX *root_mat, int arg2);
extern void *NewJeepSnake(CONTROL *root_ctrl, MATRIX *root_mat);
extern void *NewJeepLamp2(MATRIX *root);

extern int            s19b_dword_800C3990;
extern int            s19b_dword_800C3994;
extern const VECTOR   s19b_dword_800DDD7C;

extern int  s19b_spark2_m_800D9C90(CONTROL *ctl, int *count, int unused_arg, SVECTOR *out);
extern int  s19b_spark2_m_800D9EC0(SVECTOR *pos, SVECTOR *rot, SVECTOR *cur, SVECTOR *prev);
extern void s19b_spark2_m_800DA0B4(POLY_FT4 *poly, int arg1, SVECTOR *from, SVECTOR *to);


extern SVECTOR s19b_dword_800C39BC;
extern SVECTOR s19b_dword_800C39C4;

void s19b_jeep_800D2170(SVECTOR *arg0, SVECTOR *arg1, SVECTOR *arg2, short *arg3)
{
    arg3[0] = arg0->vx;
    arg3[1] = arg1->vx;
    arg3[2] = arg2->vx;
    arg3[3] = arg0->vy;
    arg3[4] = arg1->vy;
    arg3[5] = arg2->vy;
    arg3[6] = arg0->vz;
    arg3[7] = arg1->vz;
    arg3[8] = arg2->vz;
}

void s19b_jeep_800D21DC(int ang, MATRIX *mat, SVECTOR *out)
{
    SVECTOR vec;
    VECTOR  sqr;
    int     y;

    sqr.vx = 4096 - ang;
    sqr.vz = ang;

    gte_ldlvl(&sqr);
    gte_sqr12();
    y = ang * (4096 - ang);
    y >>= 11;
    gte_stlvnl(&sqr);

    vec.vy = y;
    vec.vx = sqr.vx;
    vec.vz = sqr.vz;
    ApplyMatrixSV(mat, &vec, out);
}

void s19b_jeep_800D2258(Work *work)
{
    CONTROL     *control;
    TARGET      *target;
    int          flag;
    SVECTOR      vec;
    VECTOR       scale;
    VECTOR       scale2;
    int          i;

    GM_CurrentMap = work->field_24;
    Takabe_JeepSystem.field_20 = DG_ZeroVector;
    work->control.mov.vx = work->field_380.vx - Takabe_JeepSystem.field_28.vx;
    control = &work->control;
    control->mov.vz = work->field_380.vz - Takabe_JeepSystem.field_28.vz;
    target = work->target;
    flag = 0;

    if (target->damaged & 8)
    {
        control->mov.vx += target->offset.vx;
        control->mov.vz += target->offset.vz;
        work->field_380.vx += target->offset.vx;
        work->field_380.vy += target->offset.vy;
        Takabe_JeepSystem.field_20.vx -= target->offset.vx;
        Takabe_JeepSystem.field_20.vz -= target->offset.vz;

        if (work->field_3F8 != s19b_jeep_mrl_800D3928)
        {
            work->field_3D0 += work->field_3D0 / 16;
            work->field_3D4 -= work->field_3D4 / 4;
            work->field_3E0 = 5;
            NewPadVibration((unsigned char *)&s19b_dword_800C3990, 1);
            NewPadVibration((unsigned char *)&s19b_dword_800C3994, 0);
        }
        else
        {
            work->field_3D4 -= work->field_3D4 / 128;
            work->field_3CA -= 0x14;
            if (work->field_3CA < -0x3B6)
            {
                work->field_3CA = -0x3B6;
            }
            if (work->field_3E4 == 0)
            {
                Takabe_JeepSystem.field_50 |= 0x20200;
            }
            work->field_3E4 = 5;
        }
        flag |= 2;
    }

    target->damaged &= ~8;
    flag |= s19b_spark2_m_800D9C90(control, (int *)&work->field_380,
                                   (int)&work->field_3D0, &Takabe_JeepSystem.field_20);

    if (flag & 1)
    {
        GM_PadVibration = 1;
    }
    if (flag == 2)
    {
        work->field_3C8 += target->offset.vx;
    }

    Takabe_JeepSystem.field_20.vy =
        -s19b_spark2_m_800D9EC0(&control->mov, &work->field_3B8,
                               &work->field_3A0, &work->field_3B0);
    s19b_spark2_m_800DA0B4((POLY_FT4 *)work->field_18C.rots, work->field_3E8,
                           &work->field_3B8, &work->field_3C0);
    work->field_18C.objs->rots[3].vy = -work->field_3EC;
    work->field_18C.objs->rots[4].vy = -work->field_3EC;
    control->turn = work->field_3B8;
    control->turn.vx = 0;

    vec = control->mov;
    vec.vy += 0xFA;
    DG_GetLightMatrix(&vec, work->field_270);
    GM_ActControl(control);
    GM_ActObject2(&work->field_A8);
    RotMatrixX(work->field_3B8.vx, (MATRIX *)work->field_A8.objs);
    scale = s19b_dword_800DDD7C;
    ScaleMatrix((MATRIX *)work->field_A8.objs, &scale);
    ((SVECTOR *)&scale)->vx = control->rot.vx;
    ((SVECTOR *)&scale)->vy = control->rot.vy;
    ((SVECTOR *)&scale)->vz = 0;
    DG_SetPos2(&control->mov, (SVECTOR *)&scale);
    GM_ActObject2(&work->field_18C);
    RotMatrixX(work->field_3B8.vx, (MATRIX *)work->field_18C.objs);
    scale2 = s19b_dword_800DDD7C;
    ScaleMatrix((MATRIX *)work->field_18C.objs, &scale2);
    GM_ActObject2((OBJECT *)&work->field_2F8);
    GM_ActObject2((OBJECT *)&work->field_31C);

    work->field_3E8 = work->field_3D0;
    work->field_3F8(work);
    work->field_390.vx = work->field_380.vx;
    work->field_380.vx += work->field_3A0.vx;
    Takabe_JeepSystem.field_20.vx -= work->field_380.vx - work->field_390.vx;
    Takabe_JeepSystem.field_28.vx = work->field_390.vx;

    i = work->field_380.vz + work->field_3A0.vz;
    if (i < work->field_390.vz)
    {
        if (work->field_380.vz < work->field_390.vz)
        {
            work->field_390.vz = work->field_380.vz;
        }
        work->field_380.vz = i;
        Takabe_JeepSystem.field_20.vz -= work->field_380.vz - work->field_390.vz;
        Takabe_JeepSystem.field_28.vz = work->field_390.vz;
    }
    else
    {
        work->field_380.vz = i;
    }

    GM_MoveTarget(work->target, &control->mov);
    GM_PushTarget(work->target);

    if (work->field_3E0 != 0)
    {
        work->field_3E0--;
        Takabe_JeepSystem.field_50 |= 2;
        Takabe_JeepSystem.field_4C |= 2;
    }
    if (work->field_3E4 != 0)
    {
        work->field_3E4--;
        if (work->field_3E4 == 0)
        {
            Takabe_JeepSystem.field_50 &= ~0x20200;
        }
    }
}

void s19b_jeep_800D2790(Work *work)
{
    GM_FreeControl(&work->control);
    GM_FreeObject(&work->field_A8);
    GM_FreeObject(&work->field_18C);
    GM_FreeObject((OBJECT *)&work->field_2F8);
    GM_FreeObject((OBJECT *)&work->field_31C);
    GM_FreeTarget(work->target);
    GV_DestroyActor(work->field_20);
    GM_SetSound(0xFF0000FE, 0);
}

void s19b_jeep_800D2800(Work *work)
{
    TARGET *trg;

    trg = work->target = GM_AllocTarget();
    GM_SetTarget(trg, TARGET_PUSH, PLAYER_SIDE, &s19b_dword_800C39BC);

    trg = &work->target2;
    GM_SetTarget(trg, TARGET_POWER, PLAYER_SIDE, &s19b_dword_800C39C4);
    GM_SetPowerTarget(trg, POWER_DECREASE | POWER_EXPLODE, 2, 8, 0, &DG_ZeroVector);
}

int s19b_jeep_800D2880(Work *work, int arg1, int arg2)
{
    JEEP_SYSTEM *sys;
    CONTROL     *control;
    OBJECT      *body;
    OBJECT      *meryl;
    OBJECT      *object;
    MATRIX      *light;

    control = &work->control;
    if (GM_InitControl(control, arg1, arg2) < 0)
    {
        return -1;
    }

    GM_ConfigControlHazard(control, -1, -2, -1);
    GM_ConfigControlInterp(control, 0);

    control->turn = DG_ZeroVector;
    control->rot = control->turn;
    control->mov = control->rot;
    control->step = DG_ZeroVector;
    control->rot.vy = 0x800;
    control->turn.vy = 0x800;

    body = &work->field_A8;
    meryl = &work->field_18C;
    GM_InitObject(body, 0x26C7, 0x2D, 0);
    GM_ConfigObjectJoint(body);
    GM_InitObject(meryl, 0x26D9, 0x2D, 0);
    GM_ConfigObjectJoint(meryl);
    GM_ConfigObjectLight(body, work->field_270);
    GM_ConfigObjectLight(meryl, work->field_270);

    object = (OBJECT *)&work->field_2F8;
    GM_InitObjectNoRots(&work->field_2F8, 0x3A07, 0x16D, 0);
    work->field_2F8.objs->root = (MATRIX *)body->objs;
    light = work->field_340;
    GM_ConfigObjectLight(object, light);

    object = (OBJECT *)&work->field_31C;
    GM_InitObjectNoRots(&work->field_31C, 0xDA10, 0x16D, 0);
    work->field_31C.objs->root = (MATRIX *)body->objs;
    GM_ConfigObjectLight(object, light);

    work->field_340[0].t[0] = 0x80;
    work->field_340[0].t[1] = 0x80;
    work->field_340[0].t[2] = 0x80;

    s19b_jeep_800D2800(work);

    work->field_24 = arg2;
    work->field_3B8 = control->rot;
    work->field_380.vx = 0;
    work->field_380.vy = 0;
    work->field_380.vz = 0;
    work->field_390 = work->field_380;

    sys = &Takabe_JeepSystem;
    sys->field_28 = work->field_390;

    work->field_3A8 = DG_ZeroVector;
    work->field_3A0 = work->field_3A8;
    work->field_3B0 = work->field_3A0;
    work->field_3A0.vz = -0x190;
    work->field_3B0.vz = -0x800;
    work->field_3C8 = 0;
    work->field_3CA = 0;
    sys->field_20.vx = -work->field_3A0.vx;
    sys->field_20.vy = -work->field_3A0.vy;
    sys->field_20.vz = -work->field_3A0.vz;
    sys->pos = sys->field_20;
    work->field_3D4 = 0x190;
    work->field_3D0 = 0x190;
    work->field_3E8 = 0x190;
    work->field_3CC = 0;
    work->field_3EC = 0;
    work->field_3F8 = s19b_jeep_mrl_800D2E78;
    work->field_3DC = 0;
    work->field_3E0 = 0;

    body = &work->field_A8;
    work->field_20 = s19b_jeep_mrl_800D40D4(control, (MATRIX *)body->objs, sys->field_48);
    s19b_dword_800DE64C = work;
    NewJeepSnake(control, (MATRIX *)body->objs);
    sys->control = control;
    sys->field_08 = &control->rot;
    sys->field_6C = body;
    sys->field_50 |= 0x10000;
    NewJeepLamp2((MATRIX *)body->objs);
    GM_SeSet(0, 0xC0);
    return 0;
}

extern const char s19b_aJeepc_800DDD8C[]; // = "jeep.c"

void *NewJeep(int arg0, int arg1)
{
    Work *work;

    work = GV_NewActor(EXEC_LEVEL, sizeof(Work));
    if (work != NULL)
    {
        GV_SetNamedActor(work, s19b_jeep_800D2258, s19b_jeep_800D2790, s19b_aJeepc_800DDD8C);

        if (s19b_jeep_800D2880(work, arg0, arg1) < 0)
        {
            GV_DestroyActor(work);
            return NULL;
        }
    }

    return work;
}

