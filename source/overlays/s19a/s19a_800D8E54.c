#include "linkvar.h"
#include "game/game.h"
#include "libgcl/libgcl.h"
#include "libhzd/libhzd.h"

#define EXEC_LEVEL GV_ACTOR_AFTER

typedef struct _Work
{
    GV_ACT         actor;          /* 0x000 */
    void          *field_20;       /* 0x020 */
    void          *field_24;       /* 0x024 */
    int            field_28;       /* 0x028 */
    int            field_2C;       /* 0x02C */
    CONTROL        control;        /* 0x030 */
    OBJECT         field_AC;       /* 0x0AC */
    OBJECT         field_190;      /* 0x190 */
    OBJECT_NO_ROTS field_274;      /* 0x274 */
    MATRIX         field_298[2];   /* 0x298 */
    TARGET         field_2D8;      /* 0x2D8 */
    OBJECT_NO_ROTS field_320;      /* 0x320 */
    OBJECT_NO_ROTS field_344;      /* 0x344 */
    MATRIX         field_368[2];   /* 0x368 */
    char           pad_3A8[0x570 - 0x3A8];
    int            field_570;      /* 0x570 */
    int            field_574;      /* 0x574 */
    int            field_578;      /* 0x578 */
    int            field_57C;      /* 0x57C */
    int            field_580;      /* 0x580 */
    int            field_584;      /* 0x584 */
    int            field_588;      /* 0x588 */
    int            field_58C;      /* 0x58C */
    int            field_590;      /* 0x590 */
    int            field_594;      /* 0x594 */
    int            field_598;      /* 0x598 */
    HZD_HDL       *field_59C;      /* 0x59C */
    HZD_SEG        field_5A0[8];   /* 0x5A0 */
} Work;

extern int     GM_GameOverTimer;

/* .bss shared with the jeep (0x800D9878, 0x800DAE40, 0x800DBA54) and the gate (0x800DC028) */
MATRIX *SECTION(".bss") s19a_dword_800E0E10;
int     SECTION(".bss") s19a_dword_800E0E14;   /* unreferenced */
int     SECTION(".bss") s19a_dword_800E0E18;
int     SECTION(".bss") s19a_dword_800E0E1C;
int     SECTION(".bss") s19a_dword_800E0E20;
int     SECTION(".bss") s19a_dword_800E0E24;   /* unreferenced */

/* .data of this object and of its 0x800D9878 / 0x800D9BBC neighbours */
unsigned short s19a_dword_800C381C[] = { 0xEA14, 0xDE32, 0xB4AC, 0x89CE };
unsigned char  s19a_800C3824[] = { 0xDE, 0x02, 0x49, 0x05, 0x25, 0x07, 0x00, 0x00 };
unsigned char  s19a_dword_800C382C[] = {
    0xFF, 0x01, 0xB7, 0x06, 0x90, 0x0B, 0x5C, 0x09,
    0x45, 0x04, 0x22, 0x04, 0x00, 0x00, 0x00, 0x00,
};
SVECTOR s19a_dword_800C383C = { 0, 1435, -925 };
SVECTOR s19a_dword_800C3844[] = { { 330, 890, 1436 }, { -330, 890, 1436 } };
SVECTOR s19a_dword_800C3854 = { 730, 880, 730 };
SVECTOR s19a_800C385C[ 4 ] = {
    {  750, 0,  1500 }, { -750, 0,  1500 },
    { -750, 0, -1500 }, {  750, 0, -1500 },
};
SVECTOR s19a_800C387C[ 2 ] = { { 0, 900, 600 }, { 0, 900, -600 } };
SVECTOR s19a_800C388C = { 0, 0, 0 };

extern int   s19a_800D87B4(int opt);
extern int   THING_Msg_CheckMessage(unsigned short name, int count, unsigned short *hashes);
extern void  THING_Msg_SendMessage(int arg0, int arg1);
extern void  s19a_800D9BBC(CONTROL *control, short *rot_y, int target_y, int speed);
extern void  s19a_800D9DBC(Work *work);
extern void  s19a_800D9E98(Work *work, int speed);
extern int   s19a_800D9FA8(void);
extern void *s19a_800DA684(CONTROL *root_ctrl, MATRIX *root_mat);
extern void *s19b_jeep_mrl_800D40D4(CONTROL *control, MATRIX *root_mat, int arg2);
extern void  Voicesys_800CE2D0(void);
extern void  Voicesys_800CE5F8(int arg0, int arg1);
extern void  Voicesys_800CE6AC(int arg0);
extern void  Voicesys_800CE734(void);

void s19a_800D8E54(int proc, int arg)
{
    GCL_ARGS args;
    long     data[1];

    data[0] = arg;
    if (proc != 0)
    {
        args.argc = 1;
        args.argv = data;
        GCL_ExecProc(proc, &args);
    }
}

void s19a_800D8E8C(Work *work)
{
    SVECTOR  vec;
    SVECTOR  rot;
    SVECTOR  light_pos[2];
    CONTROL *control;
    OBJECT  *object;
    int      ret;
    int      rot_val;

    GM_CurrentMap = work->field_28;
    control = &work->control;
    vec = control->mov;
    vec.vy += 500;
    DG_GetLightMatrix(&vec, work->field_298);

    if (work->field_574 < 3 && GM_GameOverTimer != 0 && GM_SnakeCurrentHealth <= 0)
    {
        Voicesys_800CE734();
    }

    ret = THING_Msg_CheckMessage((unsigned short)work->field_2C, 4, s19a_dword_800C381C);
    work->field_570++;

    switch (work->field_574)
    {
    case 0:
        if (s19a_800D9FA8() == 0)
        {
            work->field_574 = 1;
            work->field_570 = 0;
            s19a_dword_800E0E20 = 0x1000;
            work->field_20 = s19b_jeep_mrl_800D40D4(control, (MATRIX *)work->field_AC.objs, work->field_58C);
        }
        break;

    case 1:
        if (ret == 1)
        {
            s19a_dword_800E0E20 |= 0x10000;
        }
        if (s19a_dword_800E0E18 == 1)
        {
            work->field_574 = 2;
            work->field_570 = 0;
            Voicesys_800CE2D0();
            s19a_dword_800E0E1C = 255;
            work->field_344.objs->flag &= ~0x80;
            work->field_368[0].t[0] = 128;
            work->field_368[0].t[1] = 128;
            work->field_368[0].t[2] = 128;
            s19a_800D8E54(work->field_594, 0x1C8E);
        }
        else
        {
            int val = s19a_dword_800E0E1C / 2;
            work->field_368[0].t[0] = val;
            work->field_368[0].t[1] = val;
            work->field_368[0].t[2] = val;
            s19a_dword_800E0E1C = val;
        }
        break;

    case 2:
        s19a_dword_800E0E20 |= 0x2000;
        if (ret == 2)
        {
            work->field_574 = 3;
            work->field_570 = 0;
        }
        else if (++work->field_590 > 450)
        {
            work->field_590 = 0;
            switch (work->field_598++)
            {
            case 0:
                Voicesys_800CE5F8(7, 1);
                break;
            case 1:
                Voicesys_800CE5F8(8, 1);
                break;
            case 2:
                Voicesys_800CE5F8(9, 1);
                work->field_598 = 0;
                break;
            }
        }
        break;

    case 3:
        if (GM_PlayerStatus & PLAYER_ACT_ONLY)
        {
            work->field_570 = 0;
            break;
        }
        if (ret == 3)
        {
            work->field_588 = 1;
        }
        if (work->field_570 == 1)
        {
            work->field_578 = 0;
            THING_Msg_SendMessage(0x21CA, 0x3223);
            work->field_24 = s19a_800DA684(control, (MATRIX *)work->field_AC.objs);
        }
        else if (work->field_570 < 15)
        {
            work->field_578 = GV_NearSpeed(work->field_578, 400, 30);
            work->field_580 = GV_NearSpeed(work->field_580, 1536, 60);
            s19a_800D9BBC(control, &control->rot.vy, work->field_580, work->field_578);
            s19a_dword_800E0E20 |= 0x20;
            s19a_800D9E98(work, work->field_578);
            if (work->field_570 == 2)
            {
                GM_SeSet(&work->control.mov, 188);
                NewPadVibration(s19a_dword_800C382C, 2);
            }
        }
        else if (work->field_570 < 20)
        {
            work->field_580 = GV_NearExp4(work->field_580, 1536);
            s19a_800D9BBC(control, &control->rot.vy, work->field_580, work->field_578);
            s19a_800D9E98(work, work->field_578);
        }
        else if (work->field_570 < 90)
        {
            work->field_578 = GV_NearExp4(work->field_578, 0);
            work->field_580 = GV_NearExp4(work->field_580, 1536);
            s19a_800D9BBC(control, &control->rot.vy, work->field_580, work->field_578);
            s19a_800D9E98(work, work->field_578);
            if (work->field_570 == 89)
            {
                Voicesys_800CE5F8(11, 1);
            }
        }
        else if (work->field_588 != 0)
        {
            work->field_574 = 4;
            work->field_570 = 0;
        }
        GM_PlayerStatus &= ~0x00800000;
        break;

    case 4:
        if (work->field_570 == 4)
        {
            Voicesys_800CE6AC(1);
            Voicesys_800CE2D0();
        }
        if (work->field_570 < 30)
        {
            work->field_57C = 0;
            if (work->field_570 == 20)
            {
                s19a_dword_800E0E20 = 0x20200;
            }
        }
        else if (work->field_570 < 40)
        {
            work->field_580 = GV_NearExp4(work->field_580, control->rot.vy);
            work->field_578 = GV_NearSpeed(work->field_578, -300, work->field_57C);
            work->field_57C = GV_NearSpeed(work->field_57C, 30, 4);
            s19a_800D9BBC(control, &control->rot.vy, work->field_580, work->field_578);
            s19a_800D9E98(work, work->field_578);
            if (work->field_570 == 30)
            {
                GM_SeSet(&work->control.mov, 183);
                NewPadVibration(s19a_dword_800C382C, 2);
            }
        }
        else if (work->field_570 < 50)
        {
            work->field_580 = GV_NearExp4(work->field_580, control->rot.vy - 200);
            work->field_578 = GV_NearSpeed(work->field_578, -300, work->field_57C);
            work->field_57C = GV_NearSpeed(work->field_57C, 30, 4);
            s19a_800D9BBC(control, &control->rot.vy, work->field_580, work->field_578);
            if (work->field_570 == 49)
            {
                work->field_57C = 0;
            }
            s19a_800D9E98(work, work->field_578);
            s19a_dword_800E0E20 &= ~0x20200;
        }
        else if (work->field_570 < 60)
        {
            work->field_580 = GV_NearExp4(work->field_580, control->rot.vy);
            work->field_578 = GV_NearExp8(work->field_578, 0);
            s19a_800D9BBC(control, &control->rot.vy, work->field_580, work->field_578);
            if (work->field_578 == 0)
            {
                work->field_570 = 60;
            }
            s19a_800D9E98(work, work->field_578);
        }
        else if (work->field_570 < 80)
        {
            work->field_57C = 0;
            work->field_578 = 2;
            if (GM_GameOverTimer != 0)
            {
                work->field_570 = 70;
            }
            GM_PlayerStatus |= 0x00800000;
            if (work->field_570 == 70)
            {
                s19a_dword_800E0E20 = 0x20;
            }
        }
        else if (work->field_570 < 210)
        {
            work->field_580 = GV_NearSpeed(work->field_580, 2048, 40);
            work->field_578 = GV_NearSpeed(work->field_578, 700, work->field_57C);
            work->field_57C = GV_NearSpeed(work->field_57C, 30, 4);
            s19a_800D9BBC(control, &control->rot.vy, work->field_580, work->field_578);
            s19a_800D9E98(work, work->field_578);
            if (work->field_570 == 80)
            {
                GM_SeSet(&work->control.mov, 180);
                NewPadVibration(s19a_dword_800C382C, 2);
            }
            if (work->field_570 == 120)
            {
                s19a_dword_800E0E20 &= ~0x20200;
            }
        }
        else
        {
            work->field_574 = 5;
            work->field_570 = 0;
        }
        break;
    }

    if (control->mov.vz < -25000)
    {
        work->field_578 = 0;
        control->mov.vz = -25000;
    }

    control->turn = control->rot;
    GM_ActControl(control);
    GM_ActObject2(&work->field_AC);

    rot.vx = control->rot.vx;
    rot.vy = control->rot.vy;
    rot.vz = 0;

    rot_val = (work->field_578 * 4096) / 2199;
    object = &work->field_190;
    object->rots[1].vx += rot_val;
    object->rots[2].vx += rot_val;
    object->rots[3].vx += rot_val;
    object->rots[4].vx += rot_val;
    object->rots[3].vy = work->field_580 - control->rot.vy;
    object->rots[4].vy = work->field_580 - control->rot.vy;

    DG_SetPos2(&control->mov, &rot);
    GM_ActObject2(object);
    DG_MovePos(&s19a_dword_800C383C);
    GM_ActObject2((OBJECT *)&work->field_274);
    s19a_800D9DBC(work);

    if (s19a_dword_800E0E1C >= 65)
    {
        DG_SetPos((MATRIX *)work->field_AC.objs);
        DG_PutVector(s19a_dword_800C3844, light_pos, 2);
        DG_SetTmpLight(&light_pos[0], s19a_dword_800E0E1C * 4, s19a_dword_800E0E1C * 5);
        DG_SetTmpLight(&light_pos[1], s19a_dword_800E0E1C * 4, s19a_dword_800E0E1C * 5);
    }
}

void s19a_800D974C(Work *work)
{
    int i;

    GM_FreeControl(&work->control);
    GM_FreeObject(&work->field_AC);
    GM_FreeObject(&work->field_190);
    GM_FreeObject((OBJECT *)&work->field_274);
    GM_FreeObject((OBJECT *)&work->field_320);
    GM_FreeObject((OBJECT *)&work->field_344);

    if (work->field_20 != NULL)
    {
        GV_DestroyActor(work->field_20);
    }
    if (work->field_24 != NULL)
    {
        GV_DestroyActor(work->field_24);
    }

    GM_PlayerStatus &= ~0x00800000;

    for (i = 0; i < 8; i++)
    {
        HZD_DequeueDynamicSegment(work->field_59C, &work->field_5A0[i]);
    }
}

void s19a_800D981C(Work *work)
{
    TARGET *target;

    target = &work->field_2D8;
    GM_SetTarget(target, TARGET_POWER, PLAYER_SIDE, &s19a_dword_800C3854);
    GM_SetPowerTarget(target, 4, 2, 256, 0, &DG_ZeroVector);
}

