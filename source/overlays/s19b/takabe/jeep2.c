#include "common.h"
#include "game/game.h"

typedef struct _JEEP_SYSTEM
{
    char      pad_00[0x4];
    CONTROL  *control;
    char      pad_08[0x4];
    int       field_0C;
    CONTROL  *field_10;
    SVECTOR  *field_14;
    char      pad_18[0x10];
    VECTOR    field_28;
    SVECTOR   field_38;
    int       field_40;
    char      pad_44[0x10];
    int       field_54;
    char      pad_58[0x18];
    OBJECT   *field_70;
    char      pad_74[0x8];
    int       field_7C;
    MATRIX    world;
    char      pad_9C[0xCC];
} JEEP_SYSTEM;

typedef struct _Jeep2Work Jeep2Work;
typedef void (*Jeep2Func)(Jeep2Work *);

struct _Jeep2Work
{
    /* +0x000 */ GV_ACT         actor;
    /* +0x020 */ void          *field_20;
    /* +0x024 */ CONTROL        control;
    /* +0x0A0 */ TARGET        *target;
    /* +0x0A4 */ OBJECT         jeep_b;
    /* +0x188 */ OBJECT         jeep_t;
    /* +0x26C */ OBJECT_NO_ROTS gun;
    /* +0x290 */ MATRIX         light[2];
    /* +0x2D0 */ OBJECT_NO_ROTS fhl;
    /* +0x2F4 */ OBJECT_NO_ROTS hl;
    /* +0x318 */ char           pad_318[0x40];
    /* +0x358 */ VECTOR         field_358;
    /* +0x368 */ VECTOR         field_368;
    /* +0x378 */ SVECTOR        field_378;
    /* +0x380 */ SVECTOR        field_380;
    /* +0x388 */ SVECTOR        field_388;
    /* +0x390 */ SVECTOR        field_390;
    /* +0x398 */ SVECTOR        field_398;
    /* +0x3A0 */ char           pad_3A0[0x8];
    /* +0x3A8 */ int            field_3A8;
    /* +0x3AC */ int            field_3AC;
    /* +0x3B0 */ int            field_3B0;
    /* +0x3B4 */ int            field_3B4;
    /* +0x3B8 */ int            field_3B8;
    /* +0x3BC */ int            field_3BC;
    /* +0x3C0 */ int            field_3C0;
    /* +0x3C4 */ int            field_3C4;
    /* +0x3C8 */ int            field_3C8;
    /* +0x3CC */ int            field_3CC;
    /* +0x3D0 */ Jeep2Func      field_3D0;
    /* +0x3D4 */ int            field_3D4;
    /* +0x3D8 */ int            field_3D8;
    /* +0x3DC */ Jeep2Func      field_3DC;
    /* +0x3E0 */ int            field_3E0;
    /* +0x3E4 */ int            field_3E4;
    /* +0x3E8 */ Jeep2Func      field_3E8;
    /* +0x3EC */ int            field_3EC;
    /* +0x3F0 */ int            field_3F0;
    /* +0x3F4 */ int            field_3F4;
    /* +0x3F8 */ Jeep2Func      field_3F8;
};

extern JEEP_SYSTEM Takabe_JeepSystem;
extern int         s19b_dword_800C3A7C;
extern int         s19b_dword_800C3A84;
extern void        s19b_jeep_liq_800D7D68(void);
extern int         s19b_jeep_gls_800CEDFC(int, int);
extern void        s19b_spark2_m_800D9C90(CONTROL *, VECTOR *, void *, SVECTOR *);
extern void        s19b_spark2_m_800D9EC0(CONTROL *, SVECTOR *, SVECTOR *, SVECTOR *);
extern void        s19b_spark2_m_800DA0B4(OBJECT *, int, SVECTOR *, SVECTOR *);
extern void        s19b_jeep_liq_800D76B0(Jeep2Work *);
extern void        s19b_jeep_liq_800D7ACC(Jeep2Work *);
extern void        s19b_jeep_liq_800D7BB0(Jeep2Work *);
extern void        s19b_jeep_liq_800D81A8(Jeep2Work *);
extern void       *s19b_spark2_m_800D8670(CONTROL *, DG_PRIM *, int *);
extern void       *NewJeepLamp2(MATRIX *);

void s19b_jeep2_800D667C(Jeep2Work *work)
{
    CONTROL *control;
    TARGET  *target;
    SVECTOR  sp10;
    SVECTOR  sp18;
    SVECTOR  sp20;
    int      temp;

    control = &work->control;

    work->field_368 = work->field_358;
    work->field_358.vx += work->field_378.vx;
    work->field_358.vz += work->field_378.vz;

    control->mov.vx = (unsigned short)work->field_358.vx - (unsigned short)Takabe_JeepSystem.field_28.vx;
    control->mov.vz = (unsigned short)work->field_358.vz - (unsigned short)Takabe_JeepSystem.field_28.vz;

    if (work->field_3C4 != 0)
    {
        if (work->field_3C0 == 0)
        {
            temp = work->field_3B0;
            work->field_3B0 = temp - (temp / 4);
        }

        work->field_3B4 |= 1;
        if (work->field_3B8 == 0)
        {
            work->field_3B8 = 20;
        }
    }
    else
    {
        work->field_3B4 &= -2;
    }

    work->field_3C4 = 0;
    if (work->field_3B8 != 0)
    {
        work->field_3B8 = work->field_3B8 - 1;
    }

    work->field_3D0(work);

    if (s19b_jeep_gls_800CEDFC(control->mov.vz, -8000) == 31)
    {
        GV_DestroyActor(work);
        return;
    }

    work->field_3B4 &= -13;
    target = work->target;

    if ((target->damaged & TARGET_PUSH) != 0)
    {
        control->mov.vx += target->offset.vx;
        control->mov.vz += target->offset.vz;
        work->field_358.vx += target->offset.vx;
        work->field_358.vy += target->offset.vy;

        if (work->field_3E8 != s19b_jeep_liq_800D7D68)
        {
            work->field_3B4 |= 8;
            if (work->field_3BC == 0)
            {
                work->field_3BC = 15;
                GM_SeSet(&control->mov, 176);
            }
        }
        else
        {
            work->field_3B4 |= 4;
            if (work->field_3C0 == 0)
            {
                work->field_390.vy = GV_NearExp2(work->field_390.vy, 2048);
            }

            if (work->field_3BC == 0 && target->offset.vx >= 41)
            {
                work->field_3BC = 15;
                GM_SeSet(&control->mov, 176);
            }
        }
    }

    target->damaged &= ~TARGET_PUSH;
    target->offset = DG_ZeroVector;

    if (work->field_3BC != 0)
    {
        work->field_3BC--;
    }

    s19b_spark2_m_800D9C90(control, &work->field_358, &work->field_3A8, &sp10);
    s19b_spark2_m_800D9EC0(control, &work->field_390, &work->field_378, &work->field_388);
    s19b_spark2_m_800DA0B4((OBJECT *)((char *)work + 0x1AC), work->field_3AC, &work->field_390, &work->field_398);

    control->turn = work->field_390;
    control->turn.vx = 0;

    sp18 = control->mov;
    sp18.vy += 250;
    DG_GetLightMatrix(&sp18, work->light);

    GM_ActControl(control);
    GM_ActObject2(&work->jeep_b);
    RotMatrixX(work->field_390.vx, (MATRIX *)work->jeep_b.objs);
    ScaleMatrix((MATRIX *)work->jeep_b.objs, (VECTOR *)&s19b_dword_800C3A84);

    sp20.vx = control->rot.vx;
    sp20.vy = control->rot.vy;
    sp20.vz = 0;
    DG_SetPos2(&control->mov, &sp20);

    GM_ActObject2(&work->jeep_t);
    RotMatrixX(work->field_390.vx, (MATRIX *)work->jeep_t.objs);
    ScaleMatrix((MATRIX *)work->jeep_t.objs, (VECTOR *)&s19b_dword_800C3A84);

    GM_ActObject2((OBJECT *)&work->fhl);
    GM_ActObject2((OBJECT *)&work->hl);

    DG_SetPos((MATRIX *)work->jeep_b.objs);
    DG_MovePos((SVECTOR *)&s19b_dword_800C3A7C);
    GM_ActObject2((OBJECT *)&work->gun);
    GM_MoveTarget(work->target, &control->mov);
}

void s19b_jeep2_800D6A70(Jeep2Work *work)
{
    GM_FreeControl(&work->control);
    GM_FreeObject(&work->jeep_b);
    GM_FreeObject(&work->jeep_t);
    GM_FreeObject((OBJECT *)&work->gun);
    GM_FreeObject((OBJECT *)&work->fhl);
    GM_FreeObject((OBJECT *)&work->hl);
    GM_FreeTarget(work->target);
    GV_DestroyActor(work->field_20);
}
extern int s19b_dword_800C3A94;

void s19b_jeep2_800D6AD8(Jeep2Work *work)
{
    TARGET *target = GM_AllocTarget();

    work->target = target;
    GM_SetTarget(target, TARGET_PUSH, NO_SIDE, (SVECTOR *)&s19b_dword_800C3A94);
}
extern void s19b_jeep_gls_800CEC24(int arg0, SVECTOR *arg1);

int s19b_jeep2_800D6B18(Jeep2Work *work, int arg0, int arg1)
{
    CONTROL *control;
    OBJECT  *jeep_t;
    SVECTOR  output;
    int      negative;

    control = &work->control;

    if (GM_InitControl(control, arg0, arg1) < 0)
    {
        return -1;
    }

    GM_ConfigControlHazard(control, -1, -2, -1);
    GM_ConfigControlInterp(control, 0);

    control->turn = DG_ZeroVector;
    control->rot = control->turn;
    jeep_t = &work->jeep_t;
    control->mov = control->rot;
    control->step = DG_ZeroVector;
    control->rot.vy = 0x800;
    control->turn.vy = 0x800;

    GM_InitObject(&work->jeep_b, 0x26C7, 0x2D, 0);
    GM_InitObject(jeep_t, 0x26D9, 0x2D, 0);
    GM_ConfigObjectJoint(&work->jeep_b);
    GM_ConfigObjectJoint(jeep_t);
    GM_ConfigObjectLight(&work->jeep_b, work->light);
    GM_ConfigObjectLight(jeep_t, work->light);

    GM_InitObjectNoRots(&work->gun, 0x3FA9, 0x6D, 0);
    GM_ConfigObjectLight((OBJECT *)&work->gun, work->light);

    {
        OBJECT *object;
        MATRIX *light;

        object = (OBJECT *)&work->fhl;
        GM_InitObjectNoRots((OBJECT_NO_ROTS *)object, 0x3A07, 0x16D, 0);
        work->fhl.objs->root = (MATRIX *)work->jeep_b.objs;
        light = (MATRIX *)&work->pad_318;
        GM_ConfigObjectLight(object, light);

        object = (OBJECT *)&work->hl;
        GM_InitObjectNoRots((OBJECT_NO_ROTS *)object, 0xDA10, 0x16D, 0);
        work->hl.objs->root = (MATRIX *)work->jeep_b.objs;
        GM_ConfigObjectLight(object, light);
    }

    *(int *)&work->pad_318[0x14] = 0x80;
    *(int *)&work->pad_318[0x18] = 0x80;
    *(int *)&work->pad_318[0x1C] = 0x80;
    s19b_jeep2_800D6AD8(work);

    work->field_390 = control->rot;
    work->field_358 = Takabe_JeepSystem.field_28;
    work->field_358.vz += 0x4E20;
    work->field_368 = work->field_358;
    work->field_368.vz += 0x190;

    negative = -0x190;
    work->field_380 = DG_ZeroVector;
    work->field_378 = work->field_380;
    work->field_388 = work->field_378;
    work->field_378.vz = negative;
    work->field_388.vz = -0x800;
    work->field_3B0 = 0x1A9;
    work->field_3A8 = 0x1A9;
    *(int *)&work->pad_3A0[0] = 0;
    *(int *)&work->pad_3A0[4] = 0;
    work->field_3B4 = 0;
    work->field_3B8 = 0;

    control->mov.vz = (unsigned short)work->field_358.vz -
                      (unsigned short)Takabe_JeepSystem.field_28.vz;
    s19b_jeep_gls_800CEC24(control->mov.vz, &output);
    control->mov.vx = output.vx;
    work->field_358.vx = output.vx + Takabe_JeepSystem.field_28.vx;
    control->mov.vy = output.vy;

    work->field_3D0 = s19b_jeep_liq_800D76B0;
    work->field_3DC = s19b_jeep_liq_800D7ACC;
    work->field_3E8 = s19b_jeep_liq_800D7BB0;
    work->field_3C8 = 0;
    work->field_3CC = 0;
    work->field_3D4 = 0;
    work->field_3D8 = 0;
    work->field_3E0 = 0;
    work->field_3E4 = 0;
    work->field_3EC = 0;
    work->field_3F0 = 0;
    work->field_3F4 = 0;
    work->field_3F8 = s19b_jeep_liq_800D81A8;

    work->field_20 = s19b_spark2_m_800D8670(control, (DG_PRIM *)work->jeep_b.objs,
                                            &work->field_3C4);
    NewJeepLamp2((MATRIX *)work->jeep_b.objs);

    Takabe_JeepSystem.field_0C = 1;
    Takabe_JeepSystem.field_10 = control;
    Takabe_JeepSystem.field_14 = &control->rot;
    Takabe_JeepSystem.field_54 = 0x10000;
    Takabe_JeepSystem.field_70 = &work->jeep_b;
    return 0;
}

extern void s19b_jeep2_800D667C(Jeep2Work *work);
extern int  s19b_jeep2_800D6B18(Jeep2Work *work, int arg0, int arg1);
extern const char s19b_aJeepc_800DDE44[];

void *s19b_jeep2_800D6F24(int arg0, int arg1)
{
    Jeep2Work *work = GV_NewActor(GV_ACTOR_USER, 0x3FC);

    if (work != NULL)
    {
        GV_SetNamedActor(work, s19b_jeep2_800D667C, s19b_jeep2_800D6A70,
                         s19b_aJeepc_800DDE44);
        if (s19b_jeep2_800D6B18(work, arg0, arg1) < 0)
        {
            GV_DestroyActor(work);
            return NULL;
        }
    }
    return work;
}
